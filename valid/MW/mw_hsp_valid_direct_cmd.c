/**
  ******************************************************************************
  * @file    mw_hsp_valid_direct_cmd.c
  * @author  GPM Application Team
  * @brief   This file contains the HSP Engine functional validation functions
  *          for the Direct Command APIs.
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
#include <math.h>

#include "mw_hsp_valid.h"
#include "mw_hsp_valid_direct_cmd.h"
#include "mw_hsp_valid_hsp1.h"

#include "hsp_bram.h"
#include "hsp_bram_if.h"
#include "hsp_core.h"
#include "hsp_direct_command.h"

/* Private constants ---------------------------------------------------------*/
#define DIRECT_CMD_FLOAT_TOLERANCE         0.001f
#define DIRECT_CMD_SMALL_VECTOR_SIZE       4U
#define DIRECT_CMD_MEDIUM_VECTOR_SIZE      8U
#define DIRECT_CMD_TRANSFORM_BUFFER_SIZE   64U
#define DIRECT_CMD_COMPLEX_SAMPLE_COUNT    4U
#define DIRECT_CMD_MATRIX_ROWS             2U
#define DIRECT_CMD_MATRIX_COLS             2U
#define DIRECT_CMD_FIR_NB_TAPS             4U
#define DIRECT_CMD_FIR_NB_SAMPLES          8U
#define DIRECT_CMD_FIR_DECIM_FACTOR        2U
#define DIRECT_CMD_BIQUAD_NB_STAGES        1U
#define DIRECT_CMD_LMS_NB_TAPS             4U
#define DIRECT_CMD_IIR_LATTICE_NB_STAGES   3U
#define DIRECT_CMD_IIR_DF1_NB_STAGES       2U
#define DIRECT_CMD_FILTER_STATE_PROBE_SIZE 32U
#define DIRECT_CMD_OUTPUT_MAGIC_F32        123456.75f
#define DIRECT_CMD_OUTPUT_MAGIC_I32        ((int32_t)0x5A5A5A5AL)
#define DIRECT_CMD_OUTPUT_MAGIC_U32        (0xA5A5A5A5UL)
#define DIRECT_CMD_OUTPUT_MAGIC_U16        ((uint16_t)0xA5A5U)
#define DIRECT_CMD_OUTPUT_MAGIC_I16        ((int16_t)0x5A5AU)
#define DIRECT_CMD_OUTPUT_MAGIC_U8         ((uint8_t)0xA5U)
#define DIRECT_CMD_OUTPUT_MAGIC_I8         ((int8_t)0x5AU)

const float PI_F = 3.1415927f;

/* Private typedef -----------------------------------------------------------*/
typedef struct
{
  float32_t f32_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  float32_t f32_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  float32_t f32_d[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  float32_t f32_results[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  float32_t f32_err_results[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  int32_t i32_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  int32_t i32_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint32_t u32_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint32_t u32_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint32_t u32_results[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint16_t u16_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint16_t u16_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  int16_t i16_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  int16_t i16_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint8_t u8_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  uint8_t u8_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  int8_t i8_a[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
  int8_t i8_b[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
} mw_hsp_valid_direct_cmd_buffers_t;

typedef struct
{
  hsp_filter_state_identifier_t fir_state;
  hsp_filter_state_identifier_t fir_decimate_state;
  hsp_filter_state_identifier_t biquad_df1_state;
  hsp_filter_state_identifier_t biquad_df2t_state;
  hsp_filter_state_identifier_t lms_state;
  hsp_filter_state_identifier_t iir_lattice_state;
  hsp_filter_state_identifier_t iir_df1_state;
  hsp_filter_state_identifier_t iir_3p3z_state;
  hsp_filter_state_identifier_t iir_2p2z_state;
} mw_hsp_valid_direct_cmd_states_t;

/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
#define DIRECT_CMD_CHECK(test)          \
  do                                    \
  {                                     \
    delay_cpu_cycles(30);               \
    if ((test) != 0U)                   \
    {                                   \
      VALIDATION_CHECK_FAIL(__LINE__);  \
    }                                   \
  } while (0)

/* Private variables ---------------------------------------------------------*/
static mw_hsp_valid_direct_cmd_buffers_t a_mw_hsp_valid_direct_cmd_buffers __attribute__((section("HSP_DATA_BRAM")));
static float32_t a_f32_expected[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
static uint32_t  a_u32_expected[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];
static int32_t   a_i32_expected[DIRECT_CMD_TRANSFORM_BUFFER_SIZE];

/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_DIRECT_CMD_InitContext(hsp_engine_context_t *hmw);
static void MW_HSP_VALID_DIRECT_CMD_DeInitContext(hsp_engine_context_t *hmw);
static uint32_t MW_HSP_VALID_DIRECT_CMD_ResetBram(hsp_engine_context_t *hmw);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestTransforms(hsp_engine_context_t *hmw,
                                                       mw_hsp_valid_direct_cmd_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestVectors(hsp_engine_context_t *hmw,
                                                    mw_hsp_valid_direct_cmd_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestComplex(hsp_engine_context_t *hmw,
                                                    mw_hsp_valid_direct_cmd_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestMatrices(hsp_engine_context_t *hmw,
                                                     mw_hsp_valid_direct_cmd_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestFilters(hsp_engine_context_t *hmw,
                                                    mw_hsp_valid_direct_cmd_buffers_t *p_buffers,
                                                    mw_hsp_valid_direct_cmd_states_t *p_states);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestStateBuffers(hsp_engine_context_t *hmw,
                                                         mw_hsp_valid_direct_cmd_buffers_t *p_buffers,
                                                         const mw_hsp_valid_direct_cmd_states_t *p_states);
static uint32_t MW_HSP_VALID_DIRECT_CMD_TestSystemApis(hsp_engine_context_t *hmw,
                                                       mw_hsp_valid_direct_cmd_buffers_t *p_buffers);
static uint32_t MW_HSP_VALID_DIRECT_CMD_InitStates(hsp_engine_context_t *hmw,
                                                   mw_hsp_valid_direct_cmd_states_t *p_states);
static void MW_HSP_VALID_DIRECT_CMD_FillF32(float32_t *p_buffer, uint32_t size, float32_t value);
static void MW_HSP_VALID_DIRECT_CMD_FillI32(int32_t *p_buffer, uint32_t size, int32_t value);
static void MW_HSP_VALID_DIRECT_CMD_FillU32(uint32_t *p_buffer, uint32_t size, uint32_t value);
static void MW_HSP_VALID_DIRECT_CMD_FillU16(uint16_t *p_buffer, uint32_t size, uint16_t value);
static void MW_HSP_VALID_DIRECT_CMD_FillI16(int16_t *p_buffer, uint32_t size, int16_t value);
static void MW_HSP_VALID_DIRECT_CMD_FillU8(uint8_t *p_buffer, uint32_t size, uint8_t value);
static void MW_HSP_VALID_DIRECT_CMD_FillI8(int8_t *p_buffer, uint32_t size, int8_t value);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckF32(const float32_t *p_buffer,
                                                 const float32_t *p_expected,
                                                 uint32_t size,
                                                 float32_t tolerance);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckF32Value(const float32_t *p_buffer,
                                                      uint32_t size,
                                                      float32_t value,
                                                      float32_t tolerance);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckI32(const int32_t *p_buffer,
                                                 const int32_t *p_expected,
                                                 uint32_t size);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckU32(const uint32_t *p_buffer,
                                                 const uint32_t *p_expected,
                                                 uint32_t size);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckU16(const uint16_t *p_buffer,
                                                 const uint16_t *p_expected,
                                                 uint32_t size);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckI16(const int16_t *p_buffer,
                                                 const int16_t *p_expected,
                                                 uint32_t size);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckU8(const uint8_t *p_buffer,
                                                const uint8_t *p_expected,
                                                uint32_t size);
static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckI8(const int8_t *p_buffer,
                                                const int8_t *p_expected,
                                                uint32_t size);
static void delay_cpu_cycles(uint32_t cycles);
int is_DWT_working(void);

/* Exported functions --------------------------------------------------------*/
/**
  * @brief Check the Direct Command public APIs
  * @par Test Description
  *  - Smoke test of the Direct Command public APIs on small nominal workloads
  *  - Check that each API can be called successfully in a lightweight validation context
  *  - Check simple and robust output properties when the API exposes an observable buffer
  *  - Use safe trivial patterns, typically zero-valued inputs, to validate basic execution paths
  *  - Exercise side-effect APIs with safe smoke scenarios when no direct output is observable
  *  - This test does not validate a full mathematical reference for each transform or algorithm
  * @par Required Preconditions
  * None
  * @par Expected Results
  *   All direct command APIs must execute successfully on the nominal smoke scenarios
  *   Observable outputs must satisfy the simple expected properties checked by the test
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_VALID_Test_DirectCmd(void)
{
  hsp_engine_context_t hmw;
  mw_hsp_valid_direct_cmd_states_t states = {0};
  mw_hsp_valid_direct_cmd_buffers_t *p_buffers = &a_mw_hsp_valid_direct_cmd_buffers;

  MW_HSP_VALID_DIRECT_CMD_FillU32((uint32_t *)p_buffers, (uint32_t)(sizeof(*p_buffers) / sizeof(uint32_t)), 0U);

  if (is_DWT_working() == 0U)
  {
    return 1U;
  }

  if (MW_HSP_VALID_DIRECT_CMD_InitContext(&hmw) != 0U)
  {
    return 1U;
  }

  if (MW_HSP_VALID_DIRECT_CMD_TestTransforms(&hmw, p_buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_DIRECT_CMD_TestVectors(&hmw, p_buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_DIRECT_CMD_ResetBram(&hmw) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_DIRECT_CMD_TestComplex(&hmw, p_buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_DIRECT_CMD_TestMatrices(&hmw, p_buffers) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_DIRECT_CMD_InitStates(&hmw, &states) != 0U)
  {
    goto end;
  }

  if (MW_HSP_VALID_DIRECT_CMD_TestFilters(&hmw, p_buffers, &states) != 0U)
  {
    goto end;
  }

#warning "Tests disabled : not verified"
//  if (MW_HSP_VALID_DIRECT_CMD_TestStateBuffers(&hmw, p_buffers, &states) != 0U)
//  {
//    goto end;
//  }

//  if (MW_HSP_VALID_DIRECT_CMD_TestSystemApis(&hmw, p_buffers) != 0U)
//  {
//    goto end;
//  }

end:
  MW_HSP_VALID_DIRECT_CMD_DeInitContext(&hmw);
  return VALIDATION_RETURN_TEST_DONE;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_InitContext(hsp_engine_context_t *hmw)
{
  hal_hsp_handle_t *hhsp;

  hhsp = mw_hsp_valid_hsp1_hal_init();
  if (hhsp == NULL)
  {
    return 1U;
  }

  if (HSP_CORE_Init(hmw, hhsp) != HSP_CORE_OK)
  {
    mw_hsp_valid_hsp1_hal_deinit();
    return 1U;
  }

  return 0U;
}

static void MW_HSP_VALID_DIRECT_CMD_DeInitContext(hsp_engine_context_t *hmw)
{
  HSP_CORE_DeInit(hmw);
  mw_hsp_valid_hsp1_hal_deinit();
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_ResetBram(hsp_engine_context_t *hmw)
{
  if (HSP_BRAM_IF_Init(&(hmw->hbram), hmw->hdriver) != HSP_IF_OK)
  {
    return 1U;
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestTransforms(hsp_engine_context_t *hmw,
                                                       mw_hsp_valid_direct_cmd_buffers_t *p_buffers)
{
  float32_t *p_fft_a;
  float32_t *p_fft_b;

  p_fft_a = p_buffers->f32_a;
  p_fft_b = p_buffers->f32_b;

  MW_HSP_VALID_DIRECT_CMD_FillF32(p_fft_a, DIRECT_CMD_TRANSFORM_BUFFER_SIZE, 0.0f);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_fft_b, DIRECT_CMD_TRANSFORM_BUFFER_SIZE, 0.0f);

  __DSB();
  HSP_ACC_Rfft_f32(hmw, p_fft_a, HSP_LOG2NBP_32, 0U, 0U, HSP_RFFT_TYPE_1);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_fft_a,
                                                         32U,
                                                         0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_Fft_f32(hmw, p_fft_b, HSP_LOG2NBP_32, 0U, 1U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_fft_b,
                                                         32U,
                                                         0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_Dct_f32(hmw, p_fft_a, HSP_LOG2NBP_32);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_fft_a,
                                                         32U,
                                                         0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_IDct_f32(hmw, p_fft_b, HSP_LOG2NBP_32);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_fft_b,
                                                         32U,
                                                         0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestVectors(hsp_engine_context_t *hmw,
                                                    mw_hsp_valid_direct_cmd_buffers_t *p_buffers)
{
  uint32_t is_sat = 0U;
  /* HSP_ACC_VectAbs_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 4.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 2.0f;
  a_f32_expected[2] = 3.0f;
  a_f32_expected[3] = 4.0f;
  __DSB();
  HSP_ACC_VectAbs_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectAdd_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 4.0f;
  p_buffers->f32_b[0] = 5.0f;
  p_buffers->f32_b[1] = 6.0f;
  p_buffers->f32_b[2] = 7.0f;
  p_buffers->f32_b[3] = 8.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 4.0f;
  a_f32_expected[1] = 8.0f;
  a_f32_expected[2] = 4.0f;
  a_f32_expected[3] = 12.0f;
  __DSB();
  HSP_ACC_VectAdd_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectOffset_f32 ------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 4.0f;
  p_buffers->f32_b[0] = 2.0f;
  p_buffers->f32_b[1] = 2.0f;
  p_buffers->f32_b[2] = 2.0f;
  p_buffers->f32_b[3] = 2.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 4.0f;
  a_f32_expected[2] = -1.0f;
  a_f32_expected[3] = 6.0f;
  __DSB();
  HSP_ACC_VectOffset_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectAvg_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 4.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.5f;
  __DSB();
  HSP_ACC_VectAvg_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, 1U, DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectCopy_f32 --------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 4.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = -1.0f;
  a_f32_expected[1] = 2.0f;
  a_f32_expected[2] = -3.0f;
  a_f32_expected[3] = 4.0f;
  __DSB();
  HSP_ACC_VectCopy_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectCopy_u32 --------------------------------------------------------------------------------------------*/
  p_buffers->u32_a[0] = 10U;
  p_buffers->u32_a[1] = 20U;
  p_buffers->u32_a[2] = 30U;
  p_buffers->u32_a[3] = 40U;
  MW_HSP_VALID_DIRECT_CMD_FillU32(p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U32);
  __DSB();
  HSP_ACC_VectCopy_u32(hmw, p_buffers->u32_a, p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU32(p_buffers->u32_results, p_buffers->u32_a, DIRECT_CMD_SMALL_VECTOR_SIZE));

  /* HSP_ACC_VectCos_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = PI_F/4.0f;
  p_buffers->f32_a[2] = PI_F/2.0f;
  p_buffers->f32_a[3] = PI_F;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = sqrtf(2.0f)/2.0f;
  a_f32_expected[2] = 0.0f;
  a_f32_expected[3] = -1.0f;
  __DSB();
  HSP_ACC_VectCos_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectDiv_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 2.0f;
  p_buffers->f32_a[1] = 4.0f;
  p_buffers->f32_a[2] = 6.0f;
  p_buffers->f32_a[3] = -8.0f;
  p_buffers->f32_b[0] = 2.0f;
  p_buffers->f32_b[1] = 8.0f;
  p_buffers->f32_b[2] = 3.0f;
  p_buffers->f32_b[3] = 0.25f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 0.5f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = -32.0f;
  __DSB();
  HSP_ACC_VectDiv_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectDotProd_f32 -----------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = 3.0f;
  p_buffers->f32_a[3] = 4.0f;
  p_buffers->f32_b[0] = 2.0f;
  p_buffers->f32_b[1] = 3.0f;
  p_buffers->f32_b[2] = 4.0f;
  p_buffers->f32_b[3] = 0.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 20.0f;
  __DSB();
  HSP_ACC_VectDotProd_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, 1U, DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectAbsMax_f32 ------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 0.5f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillU32(p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U32);
  a_f32_expected[0] = 3.0f;
  a_u32_expected[0] = 2U;
  __DSB();
  HSP_ACC_VectAbsMax_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, 1U, DIRECT_CMD_FLOAT_TOLERANCE));
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU32(p_buffers->u32_results, a_u32_expected, 1U));

  /* HSP_ACC_VectMax_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 0.5f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillU32(p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U32);
  a_f32_expected[0] = 2.0f;
  a_u32_expected[0] = 1U;
  __DSB();
  HSP_ACC_VectMax_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, 1U, DIRECT_CMD_FLOAT_TOLERANCE));
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU32(p_buffers->u32_results, a_u32_expected, 1U));

  /* HSP_ACC_VectMin_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 0.5f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillU32(p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U32);
  a_f32_expected[0] = -3.0f;
  a_u32_expected[0] = 2U;
  __DSB();
  HSP_ACC_VectMin_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, 1U, DIRECT_CMD_FLOAT_TOLERANCE));
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU32(p_buffers->u32_results, a_u32_expected, 1U));

  /* HSP_ACC_VectMul_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 0.5f;
  p_buffers->f32_b[0] = 5.0f;
  p_buffers->f32_b[1] = 6.0f;
  p_buffers->f32_b[2] = 7.0f;
  p_buffers->f32_b[3] = 8.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = -5.0f;
  a_f32_expected[1] = 12.0f;
  a_f32_expected[2] = -21.0f;
  a_f32_expected[3] = 4.0f;
  __DSB();
  HSP_ACC_VectMul_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectRms_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = -1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = -2.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.5811388f;
  __DSB();
  HSP_ACC_VectRms_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, 1U, DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectScale_f32 -------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = -2.0f;
  p_buffers->f32_a[2] = 0.5f;
  p_buffers->f32_a[3] = -1.5f;
  p_buffers->f32_b[0] = 2.0f; /* Scale Factor */
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 2.0f;
  a_f32_expected[1] = -4.0f;
  a_f32_expected[2] = 1.0f;
  a_f32_expected[3] = -3.0f;
  __DSB();
  HSP_ACC_VectScale_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectSet_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 3.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillF32(a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE, 3.0f);
  __DSB();
  HSP_ACC_VectSet_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectSqrt_f32 --------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 4.0f;
  p_buffers->f32_a[3] = 9.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectSqrt_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectSin_f32 ---------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = PI_F/6.0f;
  p_buffers->f32_a[2] = PI_F/4.0f;
  p_buffers->f32_a[3] = PI_F/2.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 0.5f;
  a_f32_expected[2] = sqrtf(2.0f)/2.0f;
  a_f32_expected[3] = 1.0f;
  __DSB();
  HSP_ACC_VectSin_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectSub_f32 ---------------------------------------------------------------------------------------------*/
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_a, DIRECT_CMD_SMALL_VECTOR_SIZE, 0.0f);
  p_buffers->f32_b[0] = 5.0f;
  p_buffers->f32_b[1] = 6.0f;
  p_buffers->f32_b[2] = 7.0f;
  p_buffers->f32_b[3] = 8.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = -5.0f;
  a_f32_expected[1] = -6.0f;
  a_f32_expected[2] = -7.0f;
  a_f32_expected[3] = -8.0f;
  __DSB();
  HSP_ACC_VectSub_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectSinCos_f32 ------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.5707964f;
  p_buffers->f32_a[2] = 3.1415927f;
  p_buffers->f32_a[3] = 4.7123890f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_MEDIUM_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 0.0f;
  a_f32_expected[2] = 0.0f;
  a_f32_expected[3] = 1.0f;
  a_f32_expected[4] = -1.0f;
  a_f32_expected[5] = 0.0f;
  a_f32_expected[6] = 0.0f;
  a_f32_expected[7] = -1.0f;
  __DSB();
  HSP_ACC_VectSinCos_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_MEDIUM_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = -3.0f;
  p_buffers->f32_a[3] = 4.0f;

  MW_HSP_VALID_DIRECT_CMD_FillI32(p_buffers->i32_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_I32);
  a_i32_expected[0] = -1;
  a_i32_expected[1] = 2;
  a_i32_expected[2] = -3;
  a_i32_expected[3] = 4;
  __DSB();
  HSP_ACC_VectF2I(hmw, p_buffers->f32_a, p_buffers->i32_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckI32(p_buffers->i32_a, a_i32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));

  /* HSP_ACC_VectI2F -------------------------------------------------------------------------------------------------*/
  p_buffers->i32_a[0] = -1;
  p_buffers->i32_a[1] = 2;
  p_buffers->i32_a[2] = -3;
  p_buffers->i32_a[3] = 4;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = -1.0f;
  a_f32_expected[1] = 2.0f;
  a_f32_expected[2] = -3.0f;
  a_f32_expected[3] = 4.0f;
  __DSB();
  HSP_ACC_VectI2F(hmw, p_buffers->i32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectF2U -------------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = 3.0f;
  MW_HSP_VALID_DIRECT_CMD_FillU32(p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U32);
  a_u32_expected[0] = 0U;
  a_u32_expected[1] = 1U;
  a_u32_expected[2] = 2U;
  a_u32_expected[3] = 3U;
  __DSB();
  HSP_ACC_VectF2U(hmw, p_buffers->f32_a, p_buffers->u32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU32(p_buffers->u32_results, a_u32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));

  /* HSP_ACC_VectU2F -------------------------------------------------------------------------------------------------*/
  p_buffers->u32_a[0] = 0U;
  p_buffers->u32_a[1] = 1U;
  p_buffers->u32_a[2] = 2U;
  p_buffers->u32_a[3] = 3U;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectU2F(hmw, p_buffers->u32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_Vect24S2F -----------------------------------------------------------------------------------------------*/
  MW_HSP_VALID_DIRECT_CMD_FillI32(p_buffers->i32_a, DIRECT_CMD_SMALL_VECTOR_SIZE, 0);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillF32(a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE, 0.0f);
  __DSB();
  HSP_ACC_Vect24S2F(hmw, p_buffers->i32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectF2U8 ------------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_F2U8)
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = 3.0f;
  MW_HSP_VALID_DIRECT_CMD_FillU8(p_buffers->u8_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U8);
  p_buffers->u8_expected[0] = 0U;
  p_buffers->u8_expected[1] = 1U;
  p_buffers->u8_expected[2] = 2U;
  p_buffers->u8_expected[3] = 3U;
  __DSB();
  HSP_ACC_VectF2U8(hmw, p_buffers->f32_a, p_buffers->u8_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU8(p_buffers->u8_a, p_buffers->u8_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));
#endif /* HSP_DIRECT_CMD_VEC_F2U8 */

  /* HSP_ACC_VectF2I8 ------------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_F2I8)
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = -1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = -3.0f;
  MW_HSP_VALID_DIRECT_CMD_FillI8(p_buffers->i8_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_I8);
  p_buffers->i8_expected[0] = 0;
  p_buffers->i8_expected[1] = -1;
  p_buffers->i8_expected[2] = 2;
  p_buffers->i8_expected[3] = -3;
  __DSB();
  HSP_ACC_VectF2I8(hmw, p_buffers->f32_a, p_buffers->i8_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckI8(p_buffers->i8_a, p_buffers->i8_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));
#endif /* HSP_DIRECT_CMD_VEC_F2I8 */

  /* HSP_ACC_VectF2U8Q -----------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_F2U8Q)
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = 3.0f;
  p_buffers->f32_b[0] = 1.0f; /* Scale factor for quantization */
  p_buffers->f32_b[1] = 0.0f; /* Offset for quantization */
  MW_HSP_VALID_DIRECT_CMD_FillU8(p_buffers->u8_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U8);
  p_buffers->u8_expected[0] = 0U;
  p_buffers->u8_expected[1] = 1U;
  p_buffers->u8_expected[2] = 2U;
  p_buffers->u8_expected[3] = 3U;
  __DSB();
  HSP_ACC_VectF2U8Q(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->u8_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU8(p_buffers->u8_a, p_buffers->u8_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));
#endif /* HSP_DIRECT_CMD_VEC_F2U8Q */

  /* HSP_ACC_VectF2I8Q -----------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_F2I8Q)
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = 3.0f;
  p_buffers->f32_b[0] = 1.0f; /* Scale factor for quantization */
  p_buffers->f32_b[1] = 0.0f; /* Offset for quantization */
  MW_HSP_VALID_DIRECT_CMD_FillI8(p_buffers->i8_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_I8);
  p_buffers->i8_expected[0] = 0;
  p_buffers->i8_expected[1] = 1;
  p_buffers->i8_expected[2] = 2;
  p_buffers->i8_expected[3] = 3;
  __DSB();
  HSP_ACC_VectF2I8Q(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->i8_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckI8(p_buffers->i8_a, p_buffers->i8_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));
#endif /* HSP_DIRECT_CMD_VEC_F2I8Q */

  /* HSP_ACC_VectU82F ------------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_U82F)
  p_buffers->u8_a[0] = 0U;
  p_buffers->u8_a[1] = 1U;
  p_buffers->u8_a[2] = 2U;
  p_buffers->u8_a[3] = 3U;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectU82F(hmw, p_buffers->u8_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));
#endif /* HSP_DIRECT_CMD_VEC_U82F */

  /* HSP_ACC_VectI82F ------------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_I82F)
  p_buffers->i8_a[0] = 0;
  p_buffers->i8_a[1] = 1;
  p_buffers->i8_a[2] = 2;
  p_buffers->i8_a[3] = 3;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectI82F(hmw, p_buffers->i8_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));
#endif /* HSP_DIRECT_CMD_VEC_I82F */

  /* HSP_ACC_VectF2U16 -----------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_F2U16)
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = 3.0f;
  MW_HSP_VALID_DIRECT_CMD_FillU16(p_buffers->u16_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_U16);
  p_buffers->u16_expected[0] = 0U;
  p_buffers->u16_expected[1] = 1U;
  p_buffers->u16_expected[2] = 2U;
  p_buffers->u16_expected[3] = 3U;
  __DSB();
  HSP_ACC_VectF2U16(hmw, p_buffers->f32_a, p_buffers->u16_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckU16(p_buffers->u16_a, p_buffers->u16_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));
#endif /* HSP_DIRECT_CMD_VEC_F2U16 */

  /* HSP_ACC_VectF2I16 -----------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_F2I16)
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = 3.0f;
  MW_HSP_VALID_DIRECT_CMD_FillI16(p_buffers->i16_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_I16);
  p_buffers->i16_expected[0] = 0;
  p_buffers->i16_expected[1] = 1;
  p_buffers->i16_expected[2] = 2;
  p_buffers->i16_expected[3] = 3;
  __DSB();
  HSP_ACC_VectF2I16(hmw, p_buffers->f32_a, p_buffers->i16_a, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckI16(p_buffers->i16_a, p_buffers->i16_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));
#endif /* HSP_DIRECT_CMD_VEC_F2I16 */

  /* HSP_ACC_VectU162F -----------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_U162F)
  p_buffers->u16_a[0] = 0U;
  p_buffers->u16_a[1] = 1U;
  p_buffers->u16_a[2] = 2U;
  p_buffers->u16_a[3] = 3U;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectU162F(hmw, p_buffers->u16_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));
#endif /* HSP_DIRECT_CMD_VEC_U162F */

  /* HSP_ACC_VectI162F -----------------------------------------------------------------------------------------------*/
#if defined(HSP_DIRECT_CMD_VEC_I162F)
  p_buffers->i16_a[0] = 0;
  p_buffers->i16_a[1] = 1;
  p_buffers->i16_a[2] = 2;
  p_buffers->i16_a[3] = 3;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectI162F(hmw, p_buffers->i16_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));
#endif /* HSP_DIRECT_CMD_VEC_I162F */

  /* HSP_ACC_VectDecim_f32 -------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 2.0f;
  p_buffers->f32_a[2] = 3.0f;
  p_buffers->f32_a[3] = 4.0f;
  p_buffers->f32_a[4] = 5.0f;
  p_buffers->f32_a[5] = 6.0f;
  p_buffers->f32_a[6] = 7.0f;
  p_buffers->f32_a[7] = 8.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 3.0f;
  a_f32_expected[2] = 5.0f;
  a_f32_expected[3] = 7.0f;
  __DSB();
  HSP_ACC_VectDecim_f32(hmw, p_buffers->f32_a, 2U, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectZins_f32 --------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 3.0f;
  p_buffers->f32_a[2] = 5.0f;
  p_buffers->f32_a[3] = 7.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_MEDIUM_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 0.0f;
  a_f32_expected[2] = 3.0f;
  a_f32_expected[3] = 0.0f;
  a_f32_expected[4] = 5.0f;
  a_f32_expected[5] = 0.0f;
  a_f32_expected[6] = 7.0f;
  a_f32_expected[7] = 0.0f;
  __DSB();
  HSP_ACC_VectZins_f32(hmw, p_buffers->f32_a, 1U, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_MEDIUM_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectAtan2_f32 -------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 0.0f;
  p_buffers->f32_a[2] = -1.0f;
  p_buffers->f32_a[3] = 0.0f;
  p_buffers->f32_b[0] = 0.0f;
  p_buffers->f32_b[1] = 1.0f;
  p_buffers->f32_b[2] = 0.0f;
  p_buffers->f32_b[3] = -1.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.5707964f;
  a_f32_expected[2] = 3.1415927f;
  a_f32_expected[3] = -1.5707964f;
  __DSB();
  HSP_ACC_VectAtan2_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectLn_f32 ----------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 2.7182817f;
  p_buffers->f32_a[2] = 7.3890562f;
  p_buffers->f32_a[3] = 20.085537f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectLn_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectLog10_f32 -------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 10.0f;
  p_buffers->f32_a[2] = 100.0f;
  p_buffers->f32_a[3] = 1000.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;
  a_f32_expected[1] = 1.0f;
  a_f32_expected[2] = 2.0f;
  a_f32_expected[3] = 3.0f;
  __DSB();
  HSP_ACC_VectLog10_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = -1.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 2.7182817f;
  a_f32_expected[2] = 7.3890562f;
  a_f32_expected[3] = 0.36787945f;
  __DSB();
  HSP_ACC_VectExp_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectExp10_f32 -------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = 2.0f;
  p_buffers->f32_a[3] = -1.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 1.0f;
  a_f32_expected[1] = 10.0f;
  a_f32_expected[2] = 100.0f;
  a_f32_expected[3] = 0.1f;
  __DSB();
  HSP_ACC_VectExp10_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectMulCos_f32 -------------------------------------------------------------------------------------------*/
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_a, DIRECT_CMD_SMALL_VECTOR_SIZE, 0.0f);
  p_buffers->f32_b[0] = 1.0f;
  p_buffers->f32_b[1] = 1.5707964f;
  p_buffers->f32_b[2] = 3.1415927f;
  p_buffers->f32_b[3] = 4.7123890f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillF32(a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE, 0.0f);
  __DSB();
  HSP_ACC_VectMulCos_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, 1U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectMulSin_f32 ------------------------------------------------------------------------------------------*/
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_a, DIRECT_CMD_SMALL_VECTOR_SIZE, 0.0f);
  p_buffers->f32_b[0] = 1.0f;
  p_buffers->f32_b[1] = 1.5707964f;
  p_buffers->f32_b[2] = 3.1415927f;
  p_buffers->f32_b[3] = 4.7123890f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  MW_HSP_VALID_DIRECT_CMD_FillF32(a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE, 0.0f);
  __DSB();
  HSP_ACC_VectMulSin_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, 1U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectIOffset_f32 -----------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = -2.0f;
  p_buffers->f32_a[3] = 2.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.5f;
  a_f32_expected[1] = 2.5f;
  a_f32_expected[2] = -0.5f;
  a_f32_expected[3] = 3.5f;
  __DSB();
  HSP_ACC_VectIOffset_f32(hmw, p_buffers->f32_a, 1.5f, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectIScale_f32 ------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = -1.0f;
  p_buffers->f32_a[1] = 1.0f;
  p_buffers->f32_a[2] = -2.0f;
  p_buffers->f32_a[3] = 2.0f;
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = -0.5f;
  a_f32_expected[1] = 0.5f;
  a_f32_expected[2] = -1.0f;
  a_f32_expected[3] = 1.0f;
  __DSB();
  HSP_ACC_VectIScale_f32(hmw, p_buffers->f32_a, 0.5f, p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectQ312F -----------------------------------------------------------------------------------------------*/
  p_buffers->i32_a[0] = 0x00000000; /* 0.0f in Q31.1 format */
  p_buffers->i32_a[1] = 0x40000000; /* 0.5f in Q31.1 format */
  p_buffers->i32_a[2] = 0x7FFFFFFF; /* 1.0f in Q31.1 format */
  p_buffers->i32_a[3] = 0x20000000; /* 0.25f in Q31.1 format */
  p_buffers->i32_a[4] = 0x60000000; /* 0.75f in Q31.1 format */
  p_buffers->i32_a[5] = 0x10000000; /* 0.125f in Q31.1 format */
  p_buffers->i32_a[6] = 0x30000000; /* 0.375f in Q31.1 format */
  p_buffers->i32_a[7] = 0x70000000; /* 0.875f in Q31.1 format */
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_MEDIUM_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;   /* Q31.1 value 0x00000000 in float format */
  a_f32_expected[1] = 0.5f;   /* Q31.1 value 0x40000000 in float format */
  a_f32_expected[2] = 1.0f;   /* Q31.1 value 0x7FFFFFFF in float format */
  a_f32_expected[3] = 0.25f;  /* Q31.1 value 0x20000000 in float format */
  a_f32_expected[4] = 0.75f;  /* Q31.1 value 0x60000000 in float format */
  a_f32_expected[5] = 0.125f; /* Q31.1 value 0x10000000 in float format */
  a_f32_expected[6] = 0.375f; /* Q31.1 value 0x30000000 in float format */
  a_f32_expected[7] = 0.875f; /* Q31.1 value 0x70000000 in float format */
  __DSB();
  HSP_ACC_VectQ312F(hmw, p_buffers->i32_a, p_buffers->f32_results, DIRECT_CMD_MEDIUM_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_MEDIUM_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectF2Q31 -----------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;   /* Q31.1 value 0x00000000 in float format */
  p_buffers->f32_a[1] = 0.5f;   /* Q31.1 value 0x40000000 in float format */
  p_buffers->f32_a[2] = 1.0f;   /* Q31.1 value 0x7FFFFFFF in float format */
  p_buffers->f32_a[3] = 0.25f;  /* Q31.1 value 0x20000000 in float format */
  p_buffers->f32_a[4] = 0.75f;  /* Q31.1 value 0x60000000 in float format */
  p_buffers->f32_a[5] = 0.125f; /* Q31.1 value 0x10000000 in float format */
  p_buffers->f32_a[6] = 0.375f; /* Q31.1 value 0x30000000 in float format */
  p_buffers->f32_a[7] = 0.875f; /* Q31.1 value 0x70000000 in float format */
  MW_HSP_VALID_DIRECT_CMD_FillI32(p_buffers->i32_a, DIRECT_CMD_MEDIUM_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_I32);
  a_i32_expected[0] = 0x00000000; /* 0.0f in Q31.1 format */
  a_i32_expected[1] = 0x40000000; /* 0.5f in Q31.1 format */
  a_i32_expected[2] = 0x7FFFFFFF; /* 1.0f in Q31.1 format */
  a_i32_expected[3] = 0x20000000; /* 0.25f in Q31.1 format */
  a_i32_expected[4] = 0x60000000; /* 0.75f in Q31.1 format */
  a_i32_expected[5] = 0x10000000; /* 0.125f in Q31.1 format */
  a_i32_expected[6] = 0x30000000; /* 0.375f in Q31.1 format */
  a_i32_expected[7] = 0x70000000; /* 0.875f in Q31.1 format */
  __DSB();
  HSP_ACC_VectF2Q31(hmw, p_buffers->f32_a, p_buffers->i32_a, DIRECT_CMD_MEDIUM_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckI32(p_buffers->i32_a, a_i32_expected, DIRECT_CMD_MEDIUM_VECTOR_SIZE));

  /* HSP_ACC_VectQ152F -----------------------------------------------------------------------------------------------*/
  /* i32_A store 2 Q15.1 (16-bit) values in one 32-bit: i32_a[i] = (Q15(1), Q15(0)) */
  /* then the 16 lower bit are for the 1st value */
  p_buffers->i32_a[0] = 0x80000000; /* 0.0f and -1.0f in Q15.1 format */
  p_buffers->i32_a[1] = 0xC0004000; /* 0.5f and -0.5f in Q15.1 format */
  p_buffers->i32_a[2] = 0xE0002000; /* 0.25f and -0.25f in Q15.1 format */
  p_buffers->i32_a[3] = 0xA0006000; /* 0.75f and -0.75f in Q15.1 format */
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_MEDIUM_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
  a_f32_expected[0] = 0.0f;   /* Q15.1 value 0x00000000 in float format */
  a_f32_expected[1] = -1.0f;   /* Q15.1 value 0x00008000 in float format */
  a_f32_expected[2] = 0.5f;   /* Q15.1 value 0x00004000 in float format */
  a_f32_expected[3] = -0.5f;   /* Q15.1 value 0x0000C000 in float format */
  a_f32_expected[4] = 0.25f;  /* Q15.1 value 0xFFFF8000 in float format */
  a_f32_expected[5] = -0.25f;  /* Q15.1 value 0xFFFFC000 in float format */
  a_f32_expected[6] = 0.75f;   /* Q15.1 value 0x00010000 in float format */
  a_f32_expected[7] = -0.75f;  /* Q15.1 value 0xFFFF0000 in float format */ 
  __DSB();
  HSP_ACC_VectQ152F(hmw, p_buffers->i32_a, p_buffers->f32_results, DIRECT_CMD_MEDIUM_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_MEDIUM_VECTOR_SIZE,
                                                    DIRECT_CMD_FLOAT_TOLERANCE));

  /* HSP_ACC_VectF2Q15 -----------------------------------------------------------------------------------------------*/
  p_buffers->f32_a[0] = 0.0f;   /* Q15.1 value 0x00000000 in float format */
  p_buffers->f32_a[1] = 1.0f;   /* Q15.1 value 0x00008000 in float format */
  p_buffers->f32_a[2] = 0.25f;   /* Q15.1 value 0x00004000 in float format */
  p_buffers->f32_a[3] = -0.25f;   /* Q15.1 value 0x0000C000 in float format */
  p_buffers->f32_a[4] = 0.5f;  /* Q15.1 value 0xFFFF8000 in float format */
  p_buffers->f32_a[5] = -0.5f;  /* Q15.1 value 0xFFFFC000 in float format */
  p_buffers->f32_a[6] = 0.75f;   /* Q15.1 value 0x00010000 in float format */
  p_buffers->f32_a[7] = -0.75f;  /* Q15.1 value 0xFFFF0000 in float format */
  MW_HSP_VALID_DIRECT_CMD_FillI32(p_buffers->i32_a, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_I32);
  a_i32_expected[0] = 0x80000000; /* 0.0f in Q15.1 format */
  a_i32_expected[1] = 0xE0002000; /* 1.0f in Q15.1 format */
  a_i32_expected[2] = 0xC0004000; /* 0.5f in Q15.1 format */
  a_i32_expected[3] = 0xA0006000;  /* 1.5f in Q15.1 format */
  __DSB();
  HSP_ACC_VectF2Q15(hmw, p_buffers->f32_a, p_buffers->i32_a, DIRECT_CMD_MEDIUM_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckI32(p_buffers->i32_a, a_i32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE));

  /* HSP_ACC_VectSat_f32 ---------------------------------------------------------------------------------------------*/
//  p_buffers->f32_a[0] = -2.0f;
//  p_buffers->f32_a[1] = 0.0f;
//  p_buffers->f32_a[2] = 2.0f;
//  p_buffers->f32_a[3] = 0.5f;
//  p_buffers->f32_b[0] = -1.0f;
//  p_buffers->f32_b[1] = 1.0f;
//  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_OUTPUT_MAGIC_F32);
//  a_f32_expected[0] = -1.0f;
//  a_f32_expected[1] = 0.0f;
//  a_f32_expected[2] = 1.0f;
//  a_f32_expected[3] = 0.5f;
//  is_sat = DIRECT_CMD_OUTPUT_MAGIC_U32;
//  __DSB();
//  HSP_ACC_VectSat_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results,
//                      DIRECT_CMD_SMALL_VECTOR_SIZE, &is_sat);
//  __DSB();
//  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, a_f32_expected, DIRECT_CMD_SMALL_VECTOR_SIZE,
//                                                    DIRECT_CMD_FLOAT_TOLERANCE));
//  DIRECT_CMD_CHECK((is_sat == 1U) ? 0U : 1U);

/* Test disable since not possibility to control the result */
//  __DSB();
//  HSP_ACC_VectMemB2A(hmw, p_buffers->u32_a, p_buffers->u32_b, 0U);
//  __DSB();

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestComplex(hsp_engine_context_t *hmw,
                                                    mw_hsp_valid_direct_cmd_buffers_t *p_buffers)
{
  const float32_t zero_complex[DIRECT_CMD_COMPLEX_SAMPLE_COUNT * 2U] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_a, DIRECT_CMD_COMPLEX_SAMPLE_COUNT * 2U, 0.0f);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_b, DIRECT_CMD_COMPLEX_SAMPLE_COUNT * 2U, 0.0f);

  __DSB();
  HSP_ACC_CmplxConj_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, zero_complex, 8U, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxDotProd_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, 2U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxMag_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxFastMag_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxMagSquared_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxMul_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, zero_complex, 8U, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxRMul_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, zero_complex, 8U, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_CmplxMulExp_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_COMPLEX_SAMPLE_COUNT, 1U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, zero_complex, 8U, DIRECT_CMD_FLOAT_TOLERANCE));

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestMatrices(hsp_engine_context_t *hmw,
                                                     mw_hsp_valid_direct_cmd_buffers_t *p_buffers)
{
  mw_hsp_valid_direct_cmd_buffers_t *p_bram_buffers;
  const float32_t mat_a[4] = {1.0f, -2.0f, 3.0f, -4.0f};
  const float32_t mat_b[4] = {5.0f, 6.0f, 7.0f, 8.0f};
  const float32_t mat_abs_expected[4] = {1.0f, 2.0f, 3.0f, 4.0f};
  const float32_t mat_add_expected[4] = {6.0f, 4.0f, 10.0f, 4.0f};
  const float32_t mat_sub_expected[4] = {-4.0f, -8.0f, -4.0f, -12.0f};
  const float32_t mat_scale_expected[4] = {2.0f, -4.0f, 6.0f, -8.0f};
  const float32_t mat_offset_expected[4] = {3.0f, 0.0f, 5.0f, -2.0f};
  const float32_t mat_identity[4] = {1.0f, 0.0f, 0.0f, 1.0f};
  const float32_t mat_trans_expected[4] = {1.0f, 3.0f, -2.0f, -4.0f};

  p_bram_buffers = (mw_hsp_valid_direct_cmd_buffers_t *)HSP_BRAM_Malloc(
    hmw,
    (uint32_t)((sizeof(*p_bram_buffers) + sizeof(uint32_t) - 1U) / sizeof(uint32_t)),
    HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bram_buffers == NULL)
  {
    return 1U;
  }

  p_buffers = p_bram_buffers;

  p_buffers->f32_a[0] = mat_a[0];
  p_buffers->f32_a[1] = mat_a[1];
  p_buffers->f32_a[2] = mat_a[2];
  p_buffers->f32_a[3] = mat_a[3];
  p_buffers->f32_b[0] = mat_b[0];
  p_buffers->f32_b[1] = mat_b[1];
  p_buffers->f32_b[2] = mat_b[2];
  p_buffers->f32_b[3] = mat_b[3];

  __DSB();
  HSP_ACC_MatAbs_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_abs_expected, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_MatAdd_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_add_expected, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_b[0] = 2.0f;
  p_buffers->f32_b[1] = 2.0f;
  p_buffers->f32_b[2] = 2.0f;
  p_buffers->f32_b[3] = 2.0f;
  __DSB();
  HSP_ACC_MatOffset_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_offset_expected, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_b[0] = 2.0f;
  p_buffers->f32_b[1] = 2.0f;
  p_buffers->f32_b[2] = 2.0f;
  p_buffers->f32_b[3] = 2.0f;
  __DSB();
  HSP_ACC_MatScale_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_scale_expected, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_b[0] = mat_b[0];
  p_buffers->f32_b[1] = mat_b[1];
  p_buffers->f32_b[2] = mat_b[2];
  p_buffers->f32_b[3] = mat_b[3];
  __DSB();
  HSP_ACC_MatSub_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_sub_expected, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_a[0] = 1.0f;
  p_buffers->f32_a[1] = 0.0f;
  p_buffers->f32_a[2] = 0.0f;
  p_buffers->f32_a[3] = 1.0f;
  __DSB();
  HSP_ACC_MatInv_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_identity, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  p_buffers->f32_a[0] = mat_a[0];
  p_buffers->f32_a[1] = mat_a[1];
  p_buffers->f32_a[2] = mat_a[2];
  p_buffers->f32_a[3] = mat_a[3];
  p_buffers->f32_b[0] = 1.0f;
  p_buffers->f32_b[1] = 0.0f;
  p_buffers->f32_b[2] = 0.0f;
  p_buffers->f32_b[3] = 1.0f;
  __DSB();
  HSP_ACC_MatMult_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results,
                      DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS,
                      DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_a, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_MatTrans_f32(hmw, p_buffers->f32_a, p_buffers->f32_results, DIRECT_CMD_MATRIX_ROWS, DIRECT_CMD_MATRIX_COLS);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32(p_buffers->f32_results, mat_trans_expected, 4U, DIRECT_CMD_FLOAT_TOLERANCE));

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestFilters(hsp_engine_context_t *hmw,
                                                    mw_hsp_valid_direct_cmd_buffers_t *p_buffers,
                                                    mw_hsp_valid_direct_cmd_states_t *p_states)
{
  mw_hsp_valid_direct_cmd_buffers_t *p_bram_buffers;
  uint32_t index;

  p_bram_buffers = (mw_hsp_valid_direct_cmd_buffers_t *)HSP_BRAM_Malloc(
    hmw,
    (uint32_t)((sizeof(*p_bram_buffers) + sizeof(uint32_t) - 1U) / sizeof(uint32_t)),
    HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bram_buffers == NULL)
  {
    return 1U;
  }

  p_buffers = p_bram_buffers;

  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_a, DIRECT_CMD_MEDIUM_VECTOR_SIZE, 0.0f);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_b, DIRECT_CMD_TRANSFORM_BUFFER_SIZE, 0.0f);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_results, DIRECT_CMD_TRANSFORM_BUFFER_SIZE, 0.0f);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_d, DIRECT_CMD_TRANSFORM_BUFFER_SIZE, 0.0f);
  p_buffers->u32_a[0] = 0U;
  p_buffers->u32_a[1] = 2U;
  p_buffers->u32_b[0] = 2U;
  p_buffers->u32_b[1] = 2U;

  __DSB();
  HSP_ACC_Fir_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_states->fir_state, p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_FirDecimate_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_states->fir_decimate_state,
                          p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, DIRECT_CMD_FIR_DECIM_FACTOR);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results,
                                                         DIRECT_CMD_FIR_NB_SAMPLES / DIRECT_CMD_FIR_DECIM_FACTOR,
                                                         0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_BiquadCascadeDf1_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_states->biquad_df1_state,
                               p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_BiquadCascadeDf2T_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_states->biquad_df2t_state,
                                p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_Conv_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results,
                   DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, 7U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_Correlate_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results,
                        DIRECT_CMD_SMALL_VECTOR_SIZE, DIRECT_CMD_SMALL_VECTOR_SIZE);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, 7U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  for (index = 0U; index < 4U; index++)
  {
    p_buffers->f32_a[index] = 0.0f;
    p_buffers->f32_b[index] = 0.0f;
  }
  __DSB();
  HSP_ACC_FltBank_f32(hmw, p_buffers->f32_a, p_buffers->u32_a, p_buffers->u32_b,
                      p_buffers->f32_b, p_buffers->f32_results, 2U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, 2U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

#if defined(__HSP_DMA__)
  __DSB();
  HSP_ACC_FltBankExtC_f32(hmw, p_buffers->f32_a, p_buffers->u32_a, p_buffers->u32_b, p_buffers->f32_b,
                          p_buffers->f32_results, 2U, p_buffers->f32_d, 16U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, 2U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));
#endif /* __HSP_DMA__ */

  __DSB();
  HSP_ACC_Lms_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_states->lms_state,
                  p_buffers->f32_results, p_buffers->f32_d, p_buffers->f32_err_results,
                  DIRECT_CMD_FIR_NB_SAMPLES, 0.1f);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_err_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_IirLattice_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_d,
                         p_states->iir_lattice_state, p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_IirDf1_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_states->iir_df1_state,
                     p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results, DIRECT_CMD_FIR_NB_SAMPLES, 0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_WinSym_f32(hmw, p_buffers->f32_a, p_buffers->f32_b, p_buffers->f32_results,
                     DIRECT_CMD_SMALL_VECTOR_SIZE, 2U);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_results,
                                                         DIRECT_CMD_SMALL_VECTOR_SIZE + 2U,
                                                         0.0f,
                                                         DIRECT_CMD_FLOAT_TOLERANCE));

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestStateBuffers(hsp_engine_context_t *hmw,
                                                         mw_hsp_valid_direct_cmd_buffers_t *p_buffers,
                                                         const mw_hsp_valid_direct_cmd_states_t *p_states)
{
  mw_hsp_valid_direct_cmd_buffers_t *p_bram_buffers;

  p_bram_buffers = (mw_hsp_valid_direct_cmd_buffers_t *)HSP_BRAM_Malloc(
    hmw,
    (uint32_t)((sizeof(*p_bram_buffers) + sizeof(uint32_t) - 1U) / sizeof(uint32_t)),
    HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bram_buffers == NULL)
  {
    return 1U;
  }

  p_buffers = p_bram_buffers;

  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_a, DIRECT_CMD_FILTER_STATE_PROBE_SIZE, 1.25f);
  MW_HSP_VALID_DIRECT_CMD_FillF32(p_buffers->f32_b, DIRECT_CMD_FILTER_STATE_PROBE_SIZE, -3.0f);

  __DSB();
  HSP_ACC_FirSetStateBuffer(hmw, p_states->fir_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_FirGetStateBuffer(hmw, p_states->fir_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_FirResetStateBuffer(hmw, p_states->fir_state);
  __DSB();
  HSP_ACC_FirGetStateBuffer(hmw, p_states->fir_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_FirDecimateSetStateBuffer(hmw, p_states->fir_decimate_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_FirDecimateGetStateBuffer(hmw, p_states->fir_decimate_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_FirDecimateResetStateBuffer(hmw, p_states->fir_decimate_state);
  __DSB();
  HSP_ACC_FirDecimateGetStateBuffer(hmw, p_states->fir_decimate_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_BiquadCascadeDf1SetStateBuffer(hmw, p_states->biquad_df1_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_BiquadCascadeDf1GetStateBuffer(hmw, p_states->biquad_df1_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_BiquadCascadeDf1ResetStateBuffer(hmw, p_states->biquad_df1_state);
  __DSB();
  HSP_ACC_BiquadCascadeDf1GetStateBuffer(hmw, p_states->biquad_df1_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_BiquadCascadeDf2TSetStateBuffer(hmw, p_states->biquad_df2t_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_BiquadCascadeDf2TGetStateBuffer(hmw, p_states->biquad_df2t_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_BiquadCascadeDf2TResetStateBuffer(hmw, p_states->biquad_df2t_state);
  __DSB();
  HSP_ACC_BiquadCascadeDf2TGetStateBuffer(hmw, p_states->biquad_df2t_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_LmsSetStateBuffer(hmw, p_states->lms_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_LmsGetStateBuffer(hmw, p_states->lms_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_LmsResetStateBuffer(hmw, p_states->lms_state);
  __DSB();
  HSP_ACC_LmsGetStateBuffer(hmw, p_states->lms_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_IirLatticeSetStateBuffer(hmw, p_states->iir_lattice_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_IirLatticeGetStateBuffer(hmw, p_states->iir_lattice_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_IirLatticeResetStateBuffer(hmw, p_states->iir_lattice_state);
  __DSB();
  HSP_ACC_IirLatticeGetStateBuffer(hmw, p_states->iir_lattice_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_IirDf1SetStateBuffer(hmw, p_states->iir_df1_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_IirDf1GetStateBuffer(hmw, p_states->iir_df1_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_IirDf1ResetStateBuffer(hmw, p_states->iir_df1_state);
  __DSB();
  HSP_ACC_IirDf1GetStateBuffer(hmw, p_states->iir_df1_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_Iir3P3ZSetStateBuffer(hmw, p_states->iir_3p3z_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_Iir3P3ZGetStateBuffer(hmw, p_states->iir_3p3z_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_Iir3P3ZResetStateBuffer(hmw, p_states->iir_3p3z_state);
  __DSB();
  HSP_ACC_Iir3P3ZGetStateBuffer(hmw, p_states->iir_3p3z_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  __DSB();
  HSP_ACC_Iir2P2ZSetStateBuffer(hmw, p_states->iir_2p2z_state, p_buffers->f32_a);
  __DSB();
  HSP_ACC_Iir2P2ZGetStateBuffer(hmw, p_states->iir_2p2z_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 1.25f, DIRECT_CMD_FLOAT_TOLERANCE));
  __DSB();
  HSP_ACC_Iir2P2ZResetStateBuffer(hmw, p_states->iir_2p2z_state);
  __DSB();
  HSP_ACC_Iir2P2ZGetStateBuffer(hmw, p_states->iir_2p2z_state, p_buffers->f32_b);
  __DSB();
  DIRECT_CMD_CHECK(MW_HSP_VALID_DIRECT_CMD_CheckF32Value(p_buffers->f32_b, 1U, 0.0f, DIRECT_CMD_FLOAT_TOLERANCE));

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_TestSystemApis(hsp_engine_context_t *hmw,
                                                       mw_hsp_valid_direct_cmd_buffers_t *p_buffers)
{
  uint32_t clear_fwerr_status;

#if defined(__HSP_DMA__)
  uint32_t crc_state[2] = {0U, 0U};
  uint32_t crc_result = 0U;

  __DSB();
  HSP_ACC_Crc32(hmw, crc_state, &crc_result, 0U, 0U, 0U, HSP_CRC_CROM);
  __DSB();

  __DSB();
  HSP_ACC_BackgroundExt2Int(hmw, p_buffers->f32_a, p_buffers->f32_b, 0U,
                            HSP_DMA_ELT_FMT_32B, 0U, 0U, 0U, 0U, 0U);
  __DSB();
  HSP_ACC_BackgroundInt2Ext(hmw, p_buffers->f32_a, p_buffers->f32_b, 0U,
                            HSP_DMA_ELT_FMT_32B, 0U, 0U, 0U, 0U, 0U);
  __DSB();
  HSP_ACC_BackgroundSuspendResumeExt2Int(hmw, 0U, 0U);
  __DSB();
  HSP_ACC_BackgroundSuspendResumeExt2Int(hmw, 0U, 1U);
  __DSB();
#endif /* __HSP_DMA__ */

  __DSB();
  HSP_ACC_CounterSet(hmw, 0U, 3U);
  __DSB();
  HSP_ACC_CounterAdd(hmw, 0U, 2U);
  __DSB();

  __DSB();
  clear_fwerr_status = HSP_ACC_ClearFWERR(hmw);
  __DSB();
  DIRECT_CMD_CHECK((clear_fwerr_status == 0U) ? 0U : 1U);

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_InitStates(hsp_engine_context_t *hmw,
                                                   mw_hsp_valid_direct_cmd_states_t *p_states)
{
  p_states->fir_state = HSP_BRAM_MallocStateBuffer_Fir(hmw,
                                                       DIRECT_CMD_FIR_NB_TAPS,
                                                       DIRECT_CMD_FIR_NB_SAMPLES,
                                                       HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->fir_decimate_state = HSP_BRAM_MallocStateBuffer_FirDecimate(hmw,
                                                                         DIRECT_CMD_FIR_NB_TAPS,
                                                                         DIRECT_CMD_FIR_NB_SAMPLES,
                                                                         DIRECT_CMD_FIR_DECIM_FACTOR,
                                                                         HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->biquad_df1_state = HSP_BRAM_MallocStateBuffer_BiquadCascadeDf1(hmw,
                                                                            DIRECT_CMD_BIQUAD_NB_STAGES,
                                                                            HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->biquad_df2t_state = HSP_BRAM_MallocStateBuffer_BiquadCascadeDf2t(hmw,
                                                                              DIRECT_CMD_BIQUAD_NB_STAGES,
                                                                              HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->lms_state = HSP_BRAM_MallocStateBuffer_Lms(hmw,
                                                       DIRECT_CMD_LMS_NB_TAPS,
                                                       HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->iir_lattice_state = HSP_BRAM_MallocStateBuffer_IirLattice(hmw,
                                                                       DIRECT_CMD_IIR_LATTICE_NB_STAGES,
                                                                       HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->iir_df1_state = HSP_BRAM_MallocStateBuffer_IirDf1(hmw,
                                                              DIRECT_CMD_IIR_DF1_NB_STAGES,
                                                              HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->iir_3p3z_state = HSP_BRAM_MallocStateBuffer_Iir3p3z(hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  p_states->iir_2p2z_state = HSP_BRAM_MallocStateBuffer_Iir2p2z(hmw, HSP_BRAM_ALLOCATION_DEFAULT);

  if ((p_states->fir_state == 0U)
      || (p_states->fir_decimate_state == 0U)
      || (p_states->biquad_df1_state == 0U)
      || (p_states->biquad_df2t_state == 0U)
      || (p_states->lms_state == 0U)
      || (p_states->iir_lattice_state == 0U)
      || (p_states->iir_df1_state == 0U)
      || (p_states->iir_3p3z_state == 0U)
      || (p_states->iir_2p2z_state == 0U))
  {
    return 1U;
  }

  return 0U;
}

static void MW_HSP_VALID_DIRECT_CMD_FillF32(float32_t *p_buffer, uint32_t size, float32_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static void MW_HSP_VALID_DIRECT_CMD_FillI32(int32_t *p_buffer, uint32_t size, int32_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static void MW_HSP_VALID_DIRECT_CMD_FillU32(uint32_t *p_buffer, uint32_t size, uint32_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static void MW_HSP_VALID_DIRECT_CMD_FillU16(uint16_t *p_buffer, uint32_t size, uint16_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static void MW_HSP_VALID_DIRECT_CMD_FillI16(int16_t *p_buffer, uint32_t size, int16_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static void MW_HSP_VALID_DIRECT_CMD_FillU8(uint8_t *p_buffer, uint32_t size, uint8_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static void MW_HSP_VALID_DIRECT_CMD_FillI8(int8_t *p_buffer, uint32_t size, int8_t value)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    p_buffer[index] = value;
  }
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckF32(const float32_t *p_buffer,
                                                 const float32_t *p_expected,
                                                 uint32_t size,
                                                 float32_t tolerance)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    float diff = fabsf(p_buffer[index] - p_expected[index]);
    if (diff > tolerance)
    {
      printf("CheckF32 mismatch idx=%lu got=%f expected=%f diff=%f\n",
             (unsigned long)index,
             (double)p_buffer[index],
             (double)p_expected[index],
             (double)diff);
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckF32Value(const float32_t *p_buffer,
                                                      uint32_t size,
                                                      float32_t value,
                                                      float32_t tolerance)
{
  uint32_t index;

  __DSB();
  for (index = 0U; index < size; index++)
  {
    float diff = fabsf(p_buffer[index] - value);
    if (diff > tolerance)
    {
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckI32(const int32_t *p_buffer,
                                                 const int32_t *p_expected,
                                                 uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_buffer[index] != p_expected[index])
    {
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckU32(const uint32_t *p_buffer,
                                                 const uint32_t *p_expected,
                                                 uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_buffer[index] != p_expected[index])
    {
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckU16(const uint16_t *p_buffer,
                                                 const uint16_t *p_expected,
                                                 uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_buffer[index] != p_expected[index])
    {
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckI16(const int16_t *p_buffer,
                                                 const int16_t *p_expected,
                                                 uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_buffer[index] != p_expected[index])
    {
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckU8(const uint8_t *p_buffer,
                                                const uint8_t *p_expected,
                                                uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_buffer[index] != p_expected[index])
    {
      return 1U;
    }
  }

  return 0U;
}

static uint32_t MW_HSP_VALID_DIRECT_CMD_CheckI8(const int8_t *p_buffer,
                                                const int8_t *p_expected,
                                                uint32_t size)
{
  uint32_t index;

  for (index = 0U; index < size; index++)
  {
    if (p_buffer[index] != p_expected[index])
    {
      return 1U;
    }
  }

  return 0U;
}

static void delay_cpu_cycles(uint32_t cycles)
{
  uint32_t start;

   /* Remet le compteur � 0 */
  DWT->CYCCNT = 0;

  start = DWT->CYCCNT;

  __DSB();
  while ((DWT->CYCCNT - start) < cycles)
  {
    __NOP();
  };
}

int is_DWT_working(void)
{
    /* Active le bloc trace */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    /* Remet le compteur � 0 */
    DWT->CYCCNT = 0;

    /* Active le compteur de cycles */
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    /* Petite barri�re */
    __DSB();
    __ISB();

    /* Lit une premi�re fois */
    uint32_t start = DWT->CYCCNT;

    /* Fait passer quelques cycles */
    for (volatile uint32_t i = 0; i < 100; i++) {
        __NOP();
    }

    /* Relit */
    uint32_t stop = DWT->CYCCNT;

    return (stop > start);
}