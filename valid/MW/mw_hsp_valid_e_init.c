/**
  ******************************************************************************
  * @file    mw_hsp_valid_e_init.c
  * @author  GPM Application Team
  * @brief   This file contains the HAL HSP functional validation functions.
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
#include "mw_hsp_valid_e_init.h"
#include "mw_hsp_valid_hsp1.h"
#include "hsp_bram.h"
#include "hsp_core.h"
#include "hsp_proclist.h"

/* Private constants ---------------------------------------------------------*/
#define VALID_HSP_TIMEOUT_MS  500U  /* timeout in millisecond */
#define hal_status_t HAL_StatusTypeDef

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static uint32_t g_hsp_bram_allocate_hook_calls;
static uint32_t g_hsp_seq_record_pl_hook_calls;

/* Private function prototypes -----------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
  * @brief HSP Engine initialization test without plugin.
  * @par Test Description
  *  The main objective of this test is to check that the middleware initialization and
  *  deinitialization sequence completes successfully without loading any plugin.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The middleware initialization must return HSP_CORE_OK and the deinitialization sequence
  *  must complete successfully. The BRAM allocation hook and the processing list recording
  *  hook must both be called during HSP_CORE_Init.
  * @par SRS Requirement IDs
  *  REQ_HSP_GEN_04, REQ_HSP_INIT_01, REQ_HSP_INIT_02, REQ_HSP_ROBU_03
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  *  mw_hsp_valid_hsp1_hal_init, HSP_CORE_Init, HSP_BRAM_AllocateHook, HSP_SEQ_RecordPLHook,
  *  HSP_CORE_DeInit, mw_hsp_valid_hsp1_hal_deinit
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_Init(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp;
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  hhsp = mw_hsp_valid_hsp1_hal_init();

  g_hsp_bram_allocate_hook_calls = 0U;
  g_hsp_seq_record_pl_hook_calls = 0U;

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if ((g_hsp_bram_allocate_hook_calls != 1U) || (g_hsp_seq_record_pl_hook_calls != 1U))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief HSP Engine initialization test with plugin.
  * @par Test Description
  *  The main objective of this test is to check that the middleware initialization and
  *  deinitialization sequence completes successfully with  loading any plugin.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The middleware initialization must return HSP_CORE_OK and the deinitialization sequence
  *  must complete successfully. The BRAM allocation hook and the processing list recording
  *  hook must both be called during HSP_CORE_Init.
  * @par SRS Requirement IDs
  *  REQ_HSP_GEN_04, REQ_HSP_INIT_01, REQ_HSP_INIT_02, REQ_HSP_INIT_03, REQ_HSP_ROBU_03
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  *  mw_hsp_valid_hsp1_hal_init, HSP_CORE_Init, HSP_BRAM_AllocateHook, HSP_SEQ_RecordPLHook,
  *  HSP_CORE_DeInit, mw_hsp_valid_hsp1_hal_deinit
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_Init_With_Plugin(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp;
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  hhsp = mw_hsp_valid_hsp1_hal_init();

  g_hsp_bram_allocate_hook_calls = 0U;
  g_hsp_seq_record_pl_hook_calls = 0U;

#warning "Plugin loading is not implemented in this test. Prepare the Plugin array before calling HSP_CORE_Init.."
  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if ((g_hsp_bram_allocate_hook_calls != 1U) || (g_hsp_seq_record_pl_hook_calls != 1U))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

#warning "Plugin loading is not implemented in this test. Please implement plugin loading and unloading in the test to validate the plugin functionality."

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

uint32_t HSP_BRAM_AllocateHook(hsp_engine_context_t *hmw)
{
  UNUSED(hmw);

  g_hsp_bram_allocate_hook_calls++;

  return 0U;
}

uint32_t HSP_SEQ_RecordPLHook(hsp_engine_context_t *hmw)
{
  UNUSED(hmw);

  g_hsp_seq_record_pl_hook_calls++;

  return 0U;
}
