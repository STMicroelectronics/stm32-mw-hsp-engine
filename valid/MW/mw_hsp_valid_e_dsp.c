/**
  ******************************************************************************
  * @file    mw_hsp_valid_e_dsp.c
  * @author  GPM Application Team
  * @brief   This file contains the HSP Engine functional validation functions
  *          for the DSP APIs.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "mw_hsp_valid_e_dsp.h"
#include "mw_hsp_valid_hsp1.h"

#include "hsp_core.h"
#include "hsp_dsp.h"

/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_DSP_InitContext(hsp_engine_context_t *hmw);
static void MW_HSP_VALID_DSP_DeInitContext(hsp_engine_context_t *hmw);
static int MW_HSP_VALID_DSP_IsDwtWorking(void);

/* Exported functions --------------------------------------------------------*/
/**
  * @brief HSP Engine DSP APIs test.
  * @par Test Description
  *  Run one smoke call for each public API from hsp_dsp.h.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  All DSP APIs must execute successfully on nominal smoke inputs.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCESSING_02
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_DSP(void)
{
  hsp_engine_context_t hmw;
  uint32_t test_ret = VALIDATION_RETURN_TEST_DONE;

  stm32_hsp_rfft_fast_instance_f32 rfft;
  stm32_hsp_cfft_instance_f32 cfft;
  stm32_hsp_fir_instance_f32 fir;
  stm32_hsp_fir_decimate_instance_f32 fir_dec;
  stm32_hsp_biquad_casd_df1_inst_f32 biq_df1;
  stm32_hsp_biquad_cascade_df2T_instance_f32 biq_df2t;
  stm32_hsp_lms_instance_f32 lms;
  stm32_hsp_iir_lattice_instance_f32 iir;
  stm32_hsp_matrix_instance_f32 mat_a;
  stm32_hsp_matrix_instance_f32 mat_b;
  stm32_hsp_matrix_instance_f32 mat_c;

  float32_t vec_a[64] = {0.0f};
  float32_t vec_b[64] = {0.0f};
  float32_t vec_c[64] = {0.0f};
  float32_t vec_d[64] = {0.0f};
  float32_t vec_e[64] = {0.0f};
  int32_t q31_a[64] = {0};
  int32_t q31_b[64] = {0};
  uint32_t idx = 0U;
  float32_t scalar = 0.0f;

  float32_t fir_coeffs[4] = {1.0f, 0.0f, 0.0f, 0.0f};
  float32_t fir_state_id[1] = {0.0f};
  float32_t fir_dec_coeffs[4] = {1.0f, 0.0f, 0.0f, 0.0f};
  float32_t fir_dec_state_id[1] = {0.0f};
  float32_t biq_df1_coeffs[5] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
  float32_t biq_df1_state_id[1] = {0.0f};
  float32_t biq_df2t_coeffs[5] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
  float32_t biq_df2t_state_id[1] = {0.0f};
  float32_t lms_coeffs[4] = {0.0f};
  float32_t lms_state_id[1] = {0.0f};
  float32_t iir_k[3] = {0.0f, 0.0f, 0.0f};
  float32_t iir_v[4] = {1.0f, 0.0f, 0.0f, 0.0f};
  float32_t iir_state_id[1] = {0.0f};

  float32_t mat_a_data[4] = {1.0f, 0.0f, 0.0f, 1.0f};
  float32_t mat_b_data[4] = {2.0f, 1.0f, 1.0f, 2.0f};
  float32_t mat_c_data[4] = {0.0f};

  for (uint32_t i = 0U; i < 64U; i++)
  {
    vec_a[i] = (float32_t)(i + 1U);
    vec_b[i] = (float32_t)(i + 2U);
    q31_a[i] = (int32_t)(i << 20);
  }

  if (MW_HSP_VALID_DSP_IsDwtWorking() == 0)
  {
    return 1U;
  }

  if (MW_HSP_VALID_DSP_InitContext(&hmw) != 0U)
  {
    return 1U;
  }

  if (stm32_hsp_init(&hmw) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }

  if (stm32_hsp_rfft_fast_init_f32(&rfft, 64U) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  if (stm32_hsp_cfft_init_f32(&cfft, 32U) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }

  stm32_hsp_fir_init_f32(&fir, 4U, fir_coeffs, fir_state_id, 8U);
  if (stm32_hsp_fir_decimate_init_f32(&fir_dec, 4U, 2U, fir_dec_coeffs, fir_dec_state_id, 8U) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  stm32_hsp_biquad_cascade_df1_init_f32(&biq_df1, 1U, biq_df1_coeffs, biq_df1_state_id);
  stm32_hsp_biquad_cascade_df2T_init_f32(&biq_df2t, 1U, biq_df2t_coeffs, biq_df2t_state_id);
  stm32_hsp_lms_init_f32(&lms, 4U, lms_coeffs, lms_state_id, 0.01f, 8U);
  stm32_hsp_iir_lattice_init_f32(&iir, 3U, iir_k, iir_v, iir_state_id, 8U);
  stm32_hsp_mat_init_f32(&mat_a, 2U, 2U, mat_a_data);
  stm32_hsp_mat_init_f32(&mat_b, 2U, 2U, mat_b_data);
  stm32_hsp_mat_init_f32(&mat_c, 2U, 2U, mat_c_data);

  stm32_hsp_rfft_fast_f32(&rfft, vec_a, vec_b, 0U);
  stm32_hsp_cfft_f32(&cfft, vec_a, 0U, 1U);

  stm32_hsp_fir_f32(&fir, vec_a, vec_c, 8U);
  stm32_hsp_fir_decimate_f32(&fir_dec, vec_a, vec_c, 8U);
  stm32_hsp_biquad_cascade_df1_f32(&biq_df1, vec_a, vec_c, 8U);
  stm32_hsp_biquad_cascade_df2T_f32(&biq_df2t, vec_a, vec_c, 8U);
  stm32_hsp_conv_f32(vec_a, 8U, vec_b, 8U, vec_c);
  stm32_hsp_correlate_f32(vec_a, 8U, vec_b, 8U, vec_c);
  stm32_hsp_lms_f32(&lms, vec_a, vec_b, vec_c, vec_d, 8U);
  stm32_hsp_iir_lattice_f32(&iir, vec_a, vec_c, 8U);

  stm32_hsp_cmplx_conj_f32(vec_a, vec_c, 4U);
  stm32_hsp_cmplx_dot_prod_f32(vec_a, vec_b, 4U, &scalar, &vec_e[0]);
  stm32_hsp_cmplx_mag_f32(vec_a, vec_c, 4U);
  stm32_hsp_cmplx_mag_squared_f32(vec_a, vec_c, 4U);
  stm32_hsp_cmplx_mult_cmplx_f32(vec_a, vec_b, vec_c, 4U);
  stm32_hsp_cmplx_mult_real_f32(vec_a, vec_b, vec_c, 4U);

  stm32_hsp_abs_f32(vec_a, vec_c, 8U);
  stm32_hsp_add_f32(vec_a, vec_b, vec_c, 8U);
  stm32_hsp_mean_f32(vec_a, 8U, &scalar);
  stm32_hsp_copy_f32(vec_a, vec_c, 8U);
  stm32_hsp_dot_prod_f32(vec_a, vec_b, 8U, &scalar);
  stm32_hsp_absmax_f32(vec_a, 8U, &scalar, &idx);
  stm32_hsp_max_f32(vec_a, 8U, &scalar, &idx);
  stm32_hsp_min_f32(vec_a, 8U, &scalar, &idx);
  stm32_hsp_mult_f32(vec_a, vec_b, vec_c, 8U);
  stm32_hsp_offset_f32(vec_a, 1.0f, vec_c, 8U);
  stm32_hsp_rms_f32(vec_a, 8U, &scalar);
  stm32_hsp_scale_f32(vec_a, 0.5f, vec_c, 8U);
  stm32_hsp_fill_f32(3.0f, vec_c, 8U);
  stm32_hsp_sub_f32(vec_a, vec_b, vec_c, 8U);
  stm32_hsp_q31_to_float(q31_a, vec_c, 8U);
  stm32_hsp_float_to_q31(vec_a, q31_b, 8U);
  for (uint32_t i = 0U; i < 8U; i++)
  {
    vec_a[i] = 0.1f * ((float32_t)i + 1.0f);
  }
  stm32_hsp_vlog_f32(vec_a, vec_c, 8U);
  stm32_hsp_vexp_f32(vec_a, vec_c, 8U);
  stm32_hsp_power_f32(vec_a, 8U, &scalar);

  if (stm32_hsp_mat_add_f32(&mat_a, &mat_b, &mat_c) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  if (stm32_hsp_mat_sub_f32(&mat_b, &mat_a, &mat_c) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  if (stm32_hsp_mat_inverse_f32(&mat_a, &mat_c) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  if (stm32_hsp_mat_trans_f32(&mat_b, &mat_c) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  if (stm32_hsp_mat_mult_f32(&mat_a, &mat_b, &mat_c) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }
  if (stm32_hsp_mat_scale_f32(&mat_a, 2.0f, &mat_c) != STM32_HSP_MATH_SUCCESS)
  {
    test_ret = __LINE__;
    goto end;
  }

end:
  MW_HSP_VALID_DSP_DeInitContext(&hmw);
  return test_ret;
}

/* Private functions ---------------------------------------------------------*/
static uint32_t MW_HSP_VALID_DSP_InitContext(hsp_engine_context_t *hmw)
{
  hal_hsp_handle_t *hhsp;
  hsp_engine_hw_context_t hsp_engine_hw_ctx;

  hhsp = mw_hsp_valid_hsp1_hal_init();
  if (hhsp == NULL)
  {
    return 1U;
  }

  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  if (HSP_CORE_Init(hmw, &hsp_engine_hw_ctx) != HSP_CORE_OK)
  {
    mw_hsp_valid_hsp1_hal_deinit();
    return 1U;
  }

  return 0U;
}

static void MW_HSP_VALID_DSP_DeInitContext(hsp_engine_context_t *hmw)
{
  HSP_CORE_DeInit(hmw);
  mw_hsp_valid_hsp1_hal_deinit();
}

static int MW_HSP_VALID_DSP_IsDwtWorking(void)
{
  uint32_t start;
  uint32_t stop;

  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0U;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  __DSB();
  __ISB();

  start = DWT->CYCCNT;

  for (volatile uint32_t i = 0U; i < 100U; i++)
  {
    __NOP();
  }

  stop = DWT->CYCCNT;

  return (stop > start) ? 1 : 0;
}
