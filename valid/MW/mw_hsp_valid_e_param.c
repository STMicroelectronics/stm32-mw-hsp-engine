/**
  ******************************************************************************
  * @file    mw_hsp_valid_e_param.c
  * @author  GPM Application Team
  * @brief   This file contains the MW HSP exhaustive param validation function.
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
#include "mw_hsp_valid_e_param.h"
#include "mw_hsp_valid_assert.h"
//#include "mw_hsp_valid_util.h"

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Test scope: USE_HSP_CHECK_PARAM */

/**
  * @brief Test MW functions erroneous parameters
  * @par Test Description
  *  Test the MW driver functions erroneous parameters (example: pointer with value "NULL").
  *  Test done by passing wrong parameters values to functions and verifying function returned value.
  *  Note: Functions calls with correct parameters values are tested in other tests.
  * @par Expected Results
  *  Function returns HSP_CORE_INVALID_PARAM when invalid parameters are provided.
  * @par Required Preconditions
  *  REQ_HSP_ROBU_01
  * @par Configuration Reference
  *  CF1, CF2
  * @par SRS Requirement IDs
  *  None
  * @retval
  * Value "0" for test passed, otherwise test failed
  */
uint32_t MW_HSP_E_Test_CheckParam(void)
{
#if defined(USE_HSP_CHECK_PARAM)
  hsp_core_status_t status;
  hsp_engine_context_t hmw = {0};
  hsp_engine_hw_context_t hw_ctx = {0};

  ValidCheckRunning = VALID_CHECK_PARAM;

  /* HSP_CORE_Init: NULL MW context. */
  status = HSP_CORE_Init(NULL, &hw_ctx);
  if (status != HSP_CORE_INVALID_PARAM)
  {
    ValidCheckRunning = VALID_DEFAULT_CHECK;
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* HSP_CORE_Init: NULL HW context. */
  status = HSP_CORE_Init(&hmw, NULL);
  if (status != HSP_CORE_INVALID_PARAM)
  {
    ValidCheckRunning = VALID_DEFAULT_CHECK;
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* HSP_CORE_Init: NULL HAL handle inside HW context. */
  status = HSP_CORE_Init(&hmw, &hw_ctx);
  if (status != HSP_CORE_INVALID_PARAM)
  {
    ValidCheckRunning = VALID_DEFAULT_CHECK;
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ValidCheckRunning = VALID_DEFAULT_CHECK;
  return VALIDATION_RETURN_TEST_DONE;
#else
  /* Error: Test should not be run, to be skipped in "testlist.c" */
  VALIDATION_TEST_UNTESTABLE_RUNTIME("USE_HSP_CHECK_PARAM is Disabled");
  return VALIDATION_RETURN_TEST_SKIPPED;
#endif /* USE_HSP_CHECK_PARAM */  /* Test end */
}
