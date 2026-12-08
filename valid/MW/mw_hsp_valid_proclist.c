/**
  ******************************************************************************
  * @file    mw_hsp_valid_proclist.c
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
#include <stdlib.h>

#include "mw_hsp_valid.h"
#include "mw_hsp_valid_hsp1.h"
#include "mw_hsp_valid_proclist.h"

#include "hsp_core.h"
#include "hsp_bram.h"
#include "hsp_proclist.h"

/* Private constants ---------------------------------------------------------*/
#define VALID_HSP_TIMEOUT_MS  50U  /* timeout in millisecond */
#define HSP_SEQ_PL_ID_PLNOTIF  HSP_SEQ_EVENT_1

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
volatile uint32_t plnotif_it_occurred = 0U;
volatile uint32_t plnotif_it_id = 0U;

/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_Record_PL_ProclistsNotification(hsp_engine_context_t *hmw, uint32_t flag);

void proclist_notif_cb(void *p_mw_ctx, uint32_t value);


/* Exported functions --------------------------------------------------------*/
/**
  * @brief Check the enable/disable of STREAM Buffer Integer 2 Float conversion
  * @par Test Description
  *   - Check the MW enable/disable as expected the Int2Float feature of HSP STREAM
  * @par Required Preconditions
  * None
  * @par Expected Results
  *   HSP_SEQ_STREAM_EnableIntToFloat must enable the feature as expected
  *   HSP_SEQ_STREAM_DisableIntToFloat must disable the feature as expected
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_VALID_Test_ProclistNotification(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  ret_mw = HSP_CORE_Init(&hhspmw, hhsp);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Test IT of each Processing Function event -------------------------------*/
  /* Register the Processing List Notification Callback */
  if (HSP_SEQ_RegisterProcListEventsCallback(&hhspmw, proclist_notif_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable all the Processing List Notification Interrupts */
  if (HSP_SEQ_EnableProclistNotificationIT(&hhspmw, HSP_SEQ_PROCLIST_NOTIF_ALL) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Trigger each Processing List event */
  plnotif_it_occurred = 0U;
  plnotif_it_id = 0U;
  for (uint32_t idx = 0; idx < 32U; idx++)
  {
    /* Record the Processing List to trig each "Processing List" event */
    if (MW_HSP_VALID_Record_PL_ProclistsNotification(&hhspmw, idx) != 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_PLNOTIF, VALID_HSP_TIMEOUT_MS) != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (HSP_SEQ_ResetPL(&hhspmw) != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    while (plnotif_it_id != (1UL << idx));
  }

  if (plnotif_it_occurred != 32U)
  {
    return 1;
  }

  /* Disble all the Processing List Notification Interrupts */
  if (HSP_SEQ_DisableProclistNotificationIT(&hhspmw, HSP_SEQ_PROCLIST_NOTIF_ALL) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Test Flags of each Processing Function event ----------------------------*/
   for (uint32_t idx = 0; idx < 32U; idx++)
  {
    /* Record the Processing List to trig each "Processing List" event */
    if (MW_HSP_VALID_Record_PL_ProclistsNotification(&hhspmw, idx) != 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_PLNOTIF, VALID_HSP_TIMEOUT_MS) != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (HSP_SEQ_PollForProclistNotification(&hhspmw, (1UL << idx), VALID_HSP_TIMEOUT_MS) != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (HSP_SEQ_ResetPL(&hhspmw) != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
 * @brief Record FIR Processing list
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_ProclistsNotification(hsp_engine_context_t *hmw, uint32_t flag)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, HSP_SEQ_PL_ID_PLNOTIF);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_SetFlag(hmw, flag);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

void proclist_notif_cb(void *p_mw_ctx, uint32_t value)
{
  plnotif_it_id = value;
  plnotif_it_occurred++;
}
