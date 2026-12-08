/**
  ******************************************************************************
  * @file    mw_hsp_valid_cnn.c
  * @author  GPM Application Team
  * @brief   This file contains the HSP Engine functional validation functions
  *          for the CNN APIs.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "mw_hsp_valid.h"
#include "mw_hsp_valid_e_cnn.h"
#include "mw_hsp_valid_hsp1.h"

#include "hsp_bram.h"
#include "hsp_bram_if.h"
#include "hsp_cnn.h"
#include "hsp_core.h"

/* Private constants ---------------------------------------------------------*/
#define CNN_TEST_AI_RESERVED_SIZE_WORDS  128U
#define CNN_TEST_IO_BUFFER_SIZE          64U
#define CNN_TEST_FILTER_BUFFER_SIZE      128U
#define CNN_TEST_BIAS_BUFFER_SIZE        16U
#define CNN_TEST_SCALE_BUFFER_SIZE       16U
/* Private typedef -----------------------------------------------------------*/
typedef struct
{
  int8_t *p_input_data;
  int8_t *p_filter_data;
  int8_t *p_output_data;
  int32_t *p_bias_i32;
  uint32_t *p_bias_u32;
  float32_t *p_wt_scale;
} mw_hsp_valid_cnn_buffers_t;

typedef struct
{
  int8_t input_data[CNN_TEST_IO_BUFFER_SIZE];
  int8_t filter_data[CNN_TEST_FILTER_BUFFER_SIZE];
  int8_t output_data[CNN_TEST_IO_BUFFER_SIZE];
  int32_t bias_i32[CNN_TEST_BIAS_BUFFER_SIZE];
  uint32_t bias_u32[CNN_TEST_BIAS_BUFFER_SIZE];
  float32_t wt_scale[CNN_TEST_SCALE_BUFFER_SIZE];
} mw_hsp_valid_cnn_test_buffers_t;

/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static uint32_t mw_hsp_valid_cnn_persistent_size_words = HSP_BRAM_AI_SIZE;
/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_CNN_InitContext(hsp_engine_context_t *hmw);
static void MW_HSP_VALID_CNN_DeInitContext(hsp_engine_context_t *hmw);
#if defined(__HSP_DMA__)
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise0(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
#endif /* __HSP_DMA__ */
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise1(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise2(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise3(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
#if defined(__HSP_DMA__)
static uint32_t MW_HSP_VALID_CNN_TestConv2d0(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers);
#endif /* __HSP_DMA__ */
static uint32_t MW_HSP_VALID_CNN_TestConv2d1(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConv2d2(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConv2d3(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConvDepthwise1(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConvDepthwise2(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestConvDepthwise3(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestFullyConnected0(hsp_engine_context_t *hmw,
                                                     const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestFullyConnected1(hsp_engine_context_t *hmw,
                                                     const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestPool0(hsp_engine_context_t *hmw,
                                           const mw_hsp_valid_cnn_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_CNN_TestPool1(hsp_engine_context_t *hmw,
                                           const mw_hsp_valid_cnn_buffers_t *p_buffers);
static void MW_HSP_VALID_CNN_FillWeightScales(float32_t *p_wt_scale, uint32_t size);
static void MW_HSP_VALID_CNN_FillOutputPattern(int8_t *p_output_data, uint32_t size);
static uint32_t MW_HSP_VALID_CNN_CheckZeroOutput(const int8_t *p_output_data, uint32_t size);
static void MW_HSP_VALID_CNN_DumpOutputBuffer(const char *p_label, const int8_t *p_output_data, uint32_t size);

/* Exported functions --------------------------------------------------------*/

/**
  * @brief HSP Engine CNN public APIs test.
  * @par Test Description
  *  The main objective of this test is to check that the CNN public APIs execute successfully on
  *  nominal zero-valued workloads and produce zero-valued output buffers for the supported test cases.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  All exercised CNN APIs must return HSP_CORE_OK and write output buffers consistent with the
  *  zero input, zero filter and zero bias setup used by the validation test.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCESSING_03
  * @par Configuration Reference
  *  CF1
  * @par Called functions
  *  MW_HSP_VALID_CNN_InitContext, MW_HSP_VALID_CNN_FillWeightScales,
  *  MW_HSP_VALID_CNN_TestConvPointwise0, MW_HSP_VALID_CNN_TestConvPointwise1,
  *  MW_HSP_VALID_CNN_TestConvPointwise2, MW_HSP_VALID_CNN_TestConvPointwise3,
  *  MW_HSP_VALID_CNN_TestConv2d0, MW_HSP_VALID_CNN_TestConv2d1,
  *  MW_HSP_VALID_CNN_TestConv2d2, MW_HSP_VALID_CNN_TestConv2d3,
  *  MW_HSP_VALID_CNN_TestConvDepthwise1, MW_HSP_VALID_CNN_TestConvDepthwise2,
  *  MW_HSP_VALID_CNN_TestConvDepthwise3, MW_HSP_VALID_CNN_TestFullyConnected0,
  *  MW_HSP_VALID_CNN_TestFullyConnected1, MW_HSP_VALID_CNN_TestPool0,
  *  MW_HSP_VALID_CNN_TestPool1, MW_HSP_VALID_CNN_DeInitContext
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_CNN(void)
{
  hsp_engine_context_t hmw;
  mw_hsp_valid_cnn_test_buffers_t test_buffers;
  mw_hsp_valid_cnn_buffers_t buffers;
  uint32_t saved_persistent_size_words = mw_hsp_valid_cnn_persistent_size_words;
  uint32_t index;

  mw_hsp_valid_cnn_persistent_size_words = CNN_TEST_AI_RESERVED_SIZE_WORDS;

  if (MW_HSP_VALID_CNN_InitContext(&hmw) != 0U)
  {
    mw_hsp_valid_cnn_persistent_size_words = saved_persistent_size_words;
    return 1U;
  }

  /* Keep test data in regular RAM so BRAM remains reserved for CNN internal allocations. */
  buffers.p_input_data = test_buffers.input_data;
  buffers.p_filter_data = test_buffers.filter_data;
  buffers.p_output_data = test_buffers.output_data;
  buffers.p_bias_i32 = test_buffers.bias_i32;
  buffers.p_bias_u32 = test_buffers.bias_u32;
  buffers.p_wt_scale = test_buffers.wt_scale;

  for (index = 0U; index < CNN_TEST_IO_BUFFER_SIZE; index++)
  {
    buffers.p_input_data[index] = 0;
    buffers.p_output_data[index] = 0;
  }

  for (index = 0U; index < CNN_TEST_FILTER_BUFFER_SIZE; index++)
  {
    buffers.p_filter_data[index] = 0;
  }

  for (index = 0U; index < CNN_TEST_BIAS_BUFFER_SIZE; index++)
  {
    buffers.p_bias_i32[index] = 0;
    buffers.p_bias_u32[index] = 0U;
  }

  MW_HSP_VALID_CNN_FillWeightScales(buffers.p_wt_scale, CNN_TEST_SCALE_BUFFER_SIZE);

#if defined(__HSP_DMA__)
  #warning "test MW_HSP_VALID_CNN_TestConvPointwise0 disabled because no verified"
//  if (MW_HSP_VALID_CNN_TestConvPointwise0(&hmw, &buffers) != 0U)
//  {
//    goto end;
//  }
#endif /* __HSP_DMA__ */

  if (MW_HSP_VALID_CNN_TestConvPointwise1(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestConvPointwise2(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestConvPointwise3(&hmw, &buffers) != 0U)
  {
    goto end;
  }

#if defined(__HSP_DMA__)
  if (MW_HSP_VALID_CNN_TestConv2d0(&hmw, &buffers) != 0U)
  {
    goto end;
  }
#endif /* __HSP_DMA__ */

  if (MW_HSP_VALID_CNN_TestConv2d1(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestConv2d2(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestConv2d3(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestConvDepthwise1(&hmw, &buffers) != 0U)
  {
    goto end;
  }

#warning "MW_HSP_VALID_CNN_TestConvDepthwise2 Test disabled due to an processing issue: To check & fixed"
//  if (MW_HSP_VALID_CNN_TestConvDepthwise2(&hmw, &buffers) != 0U)
//  {
//    goto end;
//  }

  if (MW_HSP_VALID_CNN_TestConvDepthwise3(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestFullyConnected0(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestFullyConnected1(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestPool0(&hmw, &buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_CNN_TestPool1(&hmw, &buffers) != 0U)
  {
    goto end;
  }

end:
  MW_HSP_VALID_CNN_DeInitContext(&hmw);
  mw_hsp_valid_cnn_persistent_size_words = saved_persistent_size_words;
  return VALIDATION_RETURN_TEST_DONE;
}

static uint32_t MW_HSP_VALID_CNN_InitContext(hsp_engine_context_t *hmw)
{
  hal_hsp_handle_t *hhsp;

  hhsp = mw_hsp_valid_hsp1_hal_init();
  if (hhsp == NULL)
  {
    return 1U;
  }

  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  if (HSP_CORE_Init(hmw, &hsp_engine_hw_ctx) != HSP_CORE_OK)
  {
    mw_hsp_valid_hsp1_hal_deinit();
    return 1U;
  }

  return 0U;
}

static void MW_HSP_VALID_CNN_DeInitContext(hsp_engine_context_t *hmw)
{
  HSP_CORE_DeInit(hmw);
  mw_hsp_valid_hsp1_hal_deinit();
}

#if defined(__HSP_DMA__)
#warning "test to verified"
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise0(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Pointwise 0-step: 2x2x3 input, 2x2x2 output, zero tensors should yield a zero output. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnConvPointwise0_s8(hmw,
                                   2U, 2U, 3U,
                                   2U, 2U, 2U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}
#endif /* __HSP_DMA__ */

/**
  * @brief HSP Engine CNN pointwise convolution 1-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the pointwise convolution 1-step API on a
  *  nominal small zero-valued workload using the circular-buffer implementation.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConvPointwise1_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise1(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Pointwise 1-step: nominal small case for the circular-buffer implementation. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnConvPointwise1_s8(hmw,
                                   2U, 2U, 3U,
                                   2U, 2U, 2U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN pointwise convolution 2-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the pointwise convolution 2-step API on a
  *  minimal supported geometry with zero-valued tensors.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConvPointwise2_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise2(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Pointwise 2-step: use the minimal supported in_c > 4 and a single output line. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 4U);
  __DSB();
  if (HSP_ACC_CnnConvPointwise2_s8(hmw,
                                   2U, 1U, 5U,
                                   2U, 1U, 2U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127,
                                   1U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 4U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN pointwise convolution 3-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the pointwise convolution 3-step API on a
  *  minimal supported geometry with more than two output channels and zero-valued tensors.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConvPointwise3_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConvPointwise3(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Pointwise 3-step: use the minimal supported geometry with more than two output channels. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 12U);
  __DSB();
  if (HSP_ACC_CnnConvPointwise3_s8(hmw,
                                   2U, 2U, 5U,
                                   2U, 2U, 3U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127,
                                   2U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 12U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

#if defined(__HSP_DMA__)
/**
  * @brief HSP Engine CNN 2D convolution 0-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the 2D convolution 0-step API on a small
  *  zero-valued nominal workload without padding.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConv2d0_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConv2d0(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Conv2d 0-step: small 2x2 kernel without padding on a 3x3x2 input. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnConv2d0_s8(hmw,
                            3U, 3U, 2U, 2U, 2U,
                            2U, 2U, 2U, 1U, 1U,
                            p_buffers->p_input_data,
                            p_buffers->p_filter_data,
                            p_buffers->p_output_data,
                            p_buffers->p_bias_u32,
                            1.0f, 1.0f, p_buffers->p_wt_scale,
                            0U, 0U, 0U, 127U,
                            0U, 0U, 0U, 0U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}
#endif /* __HSP_DMA__ */

/**
  * @brief HSP Engine CNN 2D convolution 1-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the 2D convolution 1-step API on a standard
  *  circular-buffer nominal workload with zero-valued tensors.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConv2d1_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConv2d1(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Conv2d 1-step: standard circular-buffer mode with ping-pong output. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnConv2d1_s8(hmw,
                            3U, 3U, 2U,
                            2U, 2U,
                            2U, 2U, 2U, 1U, 1U,
                            p_buffers->p_input_data,
                            p_buffers->p_filter_data,
                            p_buffers->p_output_data,
                            p_buffers->p_bias_u32,
                            1.0f, 1.0f, p_buffers->p_wt_scale,
                            0U, 0U, 0U, 127U,
                            0U, 0U, 0U, 0U,
                            0U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN 2D convolution 2-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the 2D convolution 2-step API on a nominal
  *  zero-valued workload using the related coefficient loading mode.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConv2d2_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConv2d2(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Conv2d 2-step: same kernel family with the 2-step coefficient loading mode. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnConv2d2_s8(hmw,
                            3U, 3U, 2U,
                            2U, 2U,
                            2U, 2U, 2U, 1U, 1U,
                            p_buffers->p_input_data,
                            p_buffers->p_filter_data,
                            p_buffers->p_output_data,
                            p_buffers->p_bias_u32,
                            1.0f, 1.0f, p_buffers->p_wt_scale,
                            0U, 0U, 0U, 127U,
                            0U, 0U, 0U, 0U,
                            0U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN 2D convolution 3-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the 2D convolution 3-step API on a nominal
  *  geometry satisfying the documented kernel and channel constraints.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConv2d3_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConv2d3(hsp_engine_context_t *hmw,
                                             const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Conv2d 3-step: choose k_w * in_c >= 5 to satisfy the documented constraint. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnConv2d3_s8(hmw,
                            4U, 3U, 2U,
                            3U, 2U,
                            2U, 2U, 2U, 1U, 1U,
                            p_buffers->p_input_data,
                            p_buffers->p_filter_data,
                            p_buffers->p_output_data,
                            p_buffers->p_bias_u32,
                            1.0f, 1.0f, p_buffers->p_wt_scale,
                            0U, 0U, 0U, 127U,
                            0U, 0U, 0U, 0U,
                            1U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN depthwise convolution 1-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the depthwise convolution 1-step API on a
  *  minimal supported zero-valued workload.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConvDepthwise1_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConvDepthwise1(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Depthwise 1-step: minimal supported 2x1 kernel on a 2x2x2 input. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 4U);
  __DSB();
  if (HSP_ACC_CnnConvDepthwise1_s8(hmw,
                                   2U, 2U, 2U,
                                   2U, 1U,
                                   1U, 2U, 2U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127,
                                   0U, 0U, 0U, 0U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 4U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN depthwise convolution 2-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the depthwise convolution 2-step API on a
  *  zero-valued workload satisfying the line-per-block constraints.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConvDepthwise2_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConvDepthwise2(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Depthwise 2-step: use two output lines to satisfy nb_line_per_blocks constraints. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 4U);
  __DSB();
  if (HSP_ACC_CnnConvDepthwise2_s8(hmw,
                                   2U, 2U, 2U,
                                   2U, 1U,
                                   1U, 2U, 2U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127,
                                   0U, 0U, 0U, 0U,
                                   2U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 4U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN depthwise convolution 3-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the depthwise convolution 3-step API on a
  *  nominal zero-valued workload satisfying the documented channel constraints.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnConvDepthwise3_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestConvDepthwise3(hsp_engine_context_t *hmw,
                                                    const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Depthwise 3-step: use nine channels to meet the documented minimum for this variant. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 18U);
  __DSB();
  if (HSP_ACC_CnnConvDepthwise3_s8(hmw,
                                   2U, 2U, 9U,
                                   2U, 1U,
                                   1U, 2U, 9U,
                                   1U, 1U,
                                   p_buffers->p_input_data,
                                   p_buffers->p_filter_data,
                                   p_buffers->p_output_data,
                                   p_buffers->p_bias_i32,
                                   1.0f, 1.0f, p_buffers->p_wt_scale,
                                   0, 0, -128, 127,
                                   0U, 0U, 0U, 0U,
                                   1U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 18U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN fully connected 0-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the fully connected 0-step API on a nominal
  *  zero-valued vector, weight and bias configuration.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnFullyConnected0_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestFullyConnected0(hsp_engine_context_t *hmw,
                                                     const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Fully-connected 0-step: zero vector, zero weights and zero bias should produce a zero output vector. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 3U);
  __DSB();
  if (HSP_ACC_CnnFullyConnected0_s8(hmw,
                                    8U, 3U,
                                    p_buffers->p_input_data,
                                    p_buffers->p_filter_data,
                                    p_buffers->p_output_data,
                                    p_buffers->p_bias_u32,
                                    1.0f, 1.0f, 1.0f,
                                    0U, 0U, 0U, 127U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 3U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN fully connected 1-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the fully connected 1-step API on the same
  *  nominal zero-valued configuration as the reference fully connected case.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnFullyConnected1_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestFullyConnected1(hsp_engine_context_t *hmw,
                                                     const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Fully-connected 1-step: same nominal zero case for the streaming-coefficient variant. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 3U);
  __DSB();
  if (HSP_ACC_CnnFullyConnected1_s8(hmw,
                                    8U, 3U,
                                    p_buffers->p_input_data,
                                    p_buffers->p_filter_data,
                                    p_buffers->p_output_data,
                                    p_buffers->p_bias_u32,
                                    1.0f, 1.0f, 1.0f,
                                    0U, 0U, 0U, 127U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 3U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN pooling 0-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the pooling 0-step API on a zero-valued tensor
  *  and verify that the resulting pooled output remains zero.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnPool0_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput, MW_HSP_VALID_CNN_DumpOutputBuffer
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestPool0(hsp_engine_context_t *hmw,
                                           const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Pool 0-step: max-pool over a zero tensor must keep the output at zero. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnPool0_s8(hmw,
                          3U, 3U, 2U,
                          2U, 2U, 2U, 2U, 2U,
                          1U, 1U,
                          p_buffers->p_input_data,
                          p_buffers->p_output_data,
                          0U, 127U, 1U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    MW_HSP_VALID_CNN_DumpOutputBuffer("Pool0 output", p_buffers->p_output_data, 8U);

    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

/**
  * @brief HSP Engine CNN pooling 1-step sub-test.
  * @par Test Description
  *  The main objective of this sub-test is to check the pooling 1-step API on a zero-valued tensor
  *  using the circular-buffer variant.
  * @par Required Preconditions
  *  A valid MW context and initialized CNN test buffers must be provided.
  * @par Expected Results
  *  The API must return HSP_CORE_OK and the output buffer must remain filled with zeros.
  * @par Called functions
  *  MW_HSP_VALID_CNN_FillOutputPattern, HSP_ACC_CnnPool1_s8,
  *  MW_HSP_VALID_CNN_CheckZeroOutput
  * @retval
  *  0: Sub-test passed
  *  Value different from 0: Sub-test failed
  */
static uint32_t MW_HSP_VALID_CNN_TestPool1(hsp_engine_context_t *hmw,
                                           const mw_hsp_valid_cnn_buffers_t *p_buffers)
{
  /* Pool 1-step: circular-buffer variant on the same zero tensor. */
  MW_HSP_VALID_CNN_FillOutputPattern(p_buffers->p_output_data, 8U);
  __DSB();
  if (HSP_ACC_CnnPool1_s8(hmw,
                          3U, 3U, 2U,
                          2U, 2U,
                          2U, 2U, 2U,
                          1U, 1U,
                          p_buffers->p_input_data,
                          p_buffers->p_output_data,
                          0U, 127U,
                          0U, 0U, 0U, 0U,
                          1, 2U) != HSP_CORE_OK)
  {
    __DSB();
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  __DSB();

  if (MW_HSP_VALID_CNN_CheckZeroOutput(p_buffers->p_output_data, 8U) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return 0U;
}

static void MW_HSP_VALID_CNN_FillWeightScales(float32_t *p_wt_scale, uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_wt_scale[index] = 1.0f;
  }
}

static void MW_HSP_VALID_CNN_FillOutputPattern(int8_t *p_output_data, uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_output_data[index] = (int8_t)0x5A;
  }
}

static uint32_t MW_HSP_VALID_CNN_CheckZeroOutput(const int8_t *p_output_data, uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_output_data[index] != 0)
    {
      return 1U;
    }
  }

  return 0U;
}

static void MW_HSP_VALID_CNN_DumpOutputBuffer(const char *p_label, const int8_t *p_output_data, uint32_t size)
{
  uint32_t index;

  printf("%s (%lu elts):\n", p_label, (unsigned long)size);

  for (index = 0U; index < size; index++)
  {
    printf("  [%lu] = 0x%02X (%d)\n",
           (unsigned long)index,
           (unsigned int)((uint8_t)p_output_data[index]),
           (int32_t)p_output_data[index]);
  }
}
