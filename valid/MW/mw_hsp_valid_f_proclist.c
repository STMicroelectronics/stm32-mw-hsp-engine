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
#include "mw_hsp_valid_f_proclist.h"

#include "hsp_core.h"
#include "hsp_bram.h"
#include "hsp_proclist.h"
#include "hsp_monitoring.h"

/* Private constants ---------------------------------------------------------*/
#define VALID_HSP_TIMEOUT_MS  50U  /* timeout in millisecond */
#define HSP_SEQ_PL_ID_COUNTER  HSP_SEQ_EVENT_5
#define HSP_SEQ_PL_ID_PLNOTIF  HSP_SEQ_EVENT_1
#define HSP_SEQ_PL_ID_SYNC0    HSP_SEQ_EVENT_2
#define HSP_SEQ_PL_ID_SYNC1    16U

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static volatile uint32_t g_tcu_event_started = 0U;
static volatile uint32_t g_tcu_event_ended = 0U;
volatile uint32_t plnotif_it_occurred = 0U;
volatile uint32_t plnotif_it_id = 0U;

/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_Record_PL_Counter(hsp_engine_context_t *hmw, uint32_t *p_counter);
static uint32_t MW_HSP_VALID_Record_PL_ProclistsNotification(hsp_engine_context_t *hmw, uint32_t flag);
static uint32_t MW_HSP_VALID_Record_PL_Sync(hsp_engine_context_t *hmw, uint32_t pl_id, uint32_t *p_counter, uint32_t *p_buffer);

void proclist_tcu_started_cb(void *p_mw_ctx, uint32_t value);
void proclist_tcu_ended_cb(void *p_mw_ctx, uint32_t value);
void proclist_notif_cb(void *p_mw_ctx, uint32_t value);


/* Exported functions --------------------------------------------------------*/
/**
  * @brief HSP Engine processing list triggered by Software test.
  * @par Test Description
  *  The main objective of this test is to check that processing list can be triggered
  *  by Software either with CDEG interface or CSEG interface.
  *  The Processing List is monitored with an HSP Task Comparator Unit to retrieve the event Start and End allowing to
  *  confirm the expected processing list is triggered.
  *  The Processing List will record the increment of a counter to proof the processing list well proceed
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The processing list must be triggered successfully by Software either with CDEG interface or CSEG interface.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_01, REQ_HSP_PROCLIST_02, REQ_HSP_PROCLIST_03, REQ_HSP_PROCLIST_04
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ProclistTriggerBySoftware(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Allocate BRAM memory for the pl_counter */
  uint32_t *p_bramab_counter = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_counter == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramab_counter = 0U;

  /* Record the Processing List */
  if (MW_HSP_VALID_Record_PL_Counter(&hhspmw, p_bramab_counter) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the Task Comparator Unit to monitor the processing list execution */
  ret_mw = HSP_MONITOR_RegisterTCU_TaskStartedCallback(&hhspmw, proclist_tcu_started_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_RegisterTCU_TaskEndedCallback(&hhspmw, proclist_tcu_ended_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0, HSP_SEQ_PL_ID_COUNTER);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Trigger the Processing List with lower priority */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;
  ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_COUNTER, 0U);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tcu_event_started == 0U);
  
  while (g_tcu_event_ended == 0U);

  /* Wait for the PL execution to be completed */
  if (*p_bramab_counter != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Trigger the Processing List with CSEG interface */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;

  /* Attach the Processing to the CSEG Trigger and enable the HSP Triggers */
  ret_mw = HSP_SEQ_EVENT_SetConfig_CSEG(&hhspmw, HSP_SEQ_PL_ID_COUNTER, HSP_SEQ_EVENT_SYNC_TCU_DISABLED);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  uint32_t hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_COUNTER);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_EVENT_Trig_CSEG(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tcu_event_started == 0U);
  
  while (g_tcu_event_ended == 0U);

  if (*p_bramab_counter != 2U)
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
  * @brief HSP Engine processing list triggered by a DMA Transfer Complete event test.
  * @par Test Description
  *  The main objective of this test is to check that a processing list can be
  *  triggered on a DMA Transfer Complete event through the HSP Trigger interface.
  *  The Processing List is monitored with an HSP Task Comparator Unit to retrieve the event Start and End allowing to
  *  confirm the expected processing list is triggered.
  *  The Processing List will record the increment of a counter to proof the processing list well proceed.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The Task Comparator used to montor the Processing List execution must trigger the Started and Ended events.
  *  The increment of a counter, done only by the processing list, must proof its real execution.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_01, REQ_HSP_PROCLIST_02
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ProclistTriggerOnDMATransferComplete(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Allocate BRAM memory for the pl_counter */
  uint32_t *p_bramab_counter = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_counter == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramab_counter = 0U;

  uint32_t *p_bramab_dma_value = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_dma_value == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramab_dma_value = 0U;

  /* Record the Processing List */
  if (MW_HSP_VALID_Record_PL_Counter(&hhspmw, p_bramab_counter) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the Task Comparator Unit to monitor the processing list execution */
  ret_mw = HSP_MONITOR_RegisterTCU_TaskStartedCallback(&hhspmw, proclist_tcu_started_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_RegisterTCU_TaskEndedCallback(&hhspmw, proclist_tcu_ended_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0, HSP_SEQ_PL_ID_COUNTER);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Trigger the Processing List with CSEG interface */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;

  /* Attach the Processing to a DMA Trigger and enable the HSP Triggers */
  hsp_seq_event_trigger_config_t pl_trigger_config;
  pl_trigger_config.source = HSP_TRGIN_DMA_TC_0;
  pl_trigger_config.polarity = HSP_SEQ_TRGIN_POLARITY_RISING;
  pl_trigger_config.evt_sync = HSP_SEQ_EVENT_SYNC_TCU_DISABLED;
  ret_mw = HSP_SEQ_EVENT_SetConfig_Trigger(&hhspmw, HSP_SEQ_PL_ID_COUNTER, &pl_trigger_config);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  uint32_t hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_COUNTER);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure and Start a DMA Transfer */
  if (hsp_proclist_trgin_dma_init() == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (hsp_proclist_trgin_dma_start(0x20000000, (uint32_t)p_bramab_dma_value, 4U) != HAL_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tcu_event_started == 0U);

  while (g_tcu_event_ended == 0U);

  if (*p_bramab_counter != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* DeInit the DMA */
  hsp_proclist_trgin_dma_deinit();

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

// Rework the Expected results paragraph of the test below

/**
  * @brief HSP Engine processing list triggering a DMA Transfer test.
  * @par Test Description
  *  The main objective of this test is to check that a processing list can
  *  trigger a DMA Transfer through the HSP Trigger Output event.
  *  The processing list must record in its sequence the call of HSP_SEQ_SetTrgo API.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The processing list must trigger the DMA Transfer successfully through the HSP Trigger Output event.
  *  The DMA Transfer must be initiated and completed as expected.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_01, REQ_HSP_PROCLIST_05, 
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ProclistTriggeringDMATransfer(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

#warning "Implement the code to trig the DMA"

#warning "Implement to check the DMA is started"
  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief HSP Engine processing list notification test.
  * @par Test Description
  *  The main objective of this test is to check that processing list notifications can be
  *  enabled, received through the registered callback and polled successfully for the expected
  *  processing events.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The processing list notification mechanism must be configured successfully and the expected
  *  notifications must be reported by both the callback and the polling API.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_01, REQ_HSP_NOTIF_01, REQ_HSP_NOTIF_03, REQ_HSP_NOTIF_06, REQ_HSP_PROCLIST_09
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  *  mw_hsp_valid_hsp1_hal_gethandle, mw_hsp_valid_hsp1_hal_init, HSP_CORE_Init,
  *  HSP_SEQ_RegisterProcListEventsCallback, HSP_SEQ_EnableProclistNotificationIT,
  *  MW_HSP_VALID_Record_PL_ProclistsNotification, HSP_SEQ_RunTask, HSP_SEQ_ResetPL,
  *  HSP_SEQ_DisableProclistNotificationIT, HSP_SEQ_PollForProclistNotification,
  *  HSP_CORE_DeInit, mw_hsp_valid_hsp1_hal_deinit
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ProclistNotification(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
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
  * @brief HSP Engine synchronize processing list execution test.
  * @par Test Description
  *  The main objective of this test is to check that the HSP schedules well the start of a processing list to the end
  *  of another processing list execution.
  *  The first Processing List is triggered on by Software through the HSP CSEG interface and it is
  *  configured to be synchronized on the end of another processing list execution.
  *  The execution of the first processing list is monitored through a Task Comparator Unit.
  *  The second Processing List is triggered by software with a lower priority than the first one to ensure
  *  the synchronization mechanism is effective.
  *  The second Processing List is monitored with a second HSP Task Comparator Unit to retrieve the event Start and End
  *  allowing to confirm the expected processing list is triggered.
  *  Each processing list stores its ID in a 2-element buffer within its sequence and increments the shared index.
  *  This buffer ensures the correct execution of the task scheduling.
  *  The test starts the execution of the first processing list and check its Task Comparator Unit Start event.
  *  Then, it starts the execution of the second processing list and check the status of its Task Comparator Unit
  *  Start/End events. Next the test checks that the Task Comparator Unit Start event of the first processing list
  *  and the contents of the 2-element buffer to evaluate this synchronization mechanism.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The first processing list must start its execution only at the end of the second processing list execution and the
  *  expected Task Comparator Unit events must be triggered in the correct order.
  * @par SRS Requirement IDs
  *  REQ_HSP_MONITORING_01, REQ_HSP_MONITORING_02, REQ_HSP_PROCLIST_01, REQ_HSP_PROCLIST_03,
  *  REQ_HSP_PROCLIST_10, REQ_HSP_PROCLIST_04
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ProclistSyncPLExecution(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configuration part ----------------------------------------------------------------------------------------------*/
  /* Register the Task Comparator Unit callbacks */
  ret_mw = HSP_MONITOR_RegisterTCU_TaskStartedCallback(&hhspmw, proclist_tcu_started_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_RegisterTCU_TaskEndedCallback(&hhspmw, proclist_tcu_ended_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Allocate BRAM memory for the p_bramab_counter */
  uint32_t *p_bramab_buffer = HSP_BRAM_Malloc(&hhspmw, 2U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_buffer == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  p_bramab_buffer[0] = 0U;
  p_bramab_buffer[1] = 0U;

  uint32_t *p_bramb_pop_buffer = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_buffer == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramb_pop_buffer = (uint32_t)p_bramab_buffer;

  /* Record and configure the first Processing List */
  if (MW_HSP_VALID_Record_PL_Sync(&hhspmw, HSP_SEQ_PL_ID_SYNC0, p_bramb_pop_buffer, p_bramab_buffer) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Attach the Processing List to the CSEG Interface */
  ret_mw = HSP_SEQ_EVENT_SetConfig_CSEG(&hhspmw, HSP_SEQ_PL_ID_SYNC0, HSP_SEQ_EVENT_SYNC_TCU_1);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Record and configure the second Processing List */
  if (MW_HSP_VALID_Record_PL_Sync(&hhspmw, HSP_SEQ_PL_ID_SYNC1, p_bramb_pop_buffer, p_bramab_buffer) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Process part ----------------------------------------------------------------------------------------------------*/
  /* Start each Task Comparator Unit */
  /* Start the Task Comparator Unit 1 to the Processing List Sync0 */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;
  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_1, HSP_SEQ_PL_ID_SYNC1);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Task Comparator Unit 0 to the Processing List Sync1 */
  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0, HSP_SEQ_PL_ID_SYNC0);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the HSP Event Trigger */
  uint32_t hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_SYNC0);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  if ((g_tcu_event_started != 0U) || (g_tcu_event_ended != 0U))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the PL Sync0 */
  ret_mw = HSP_SEQ_EVENT_Trig_CSEG(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  if ((g_tcu_event_started != 0U) || (g_tcu_event_ended != 0U))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the PL Sync1 */
  ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_SYNC1, 0U);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while ((g_tcu_event_started == 0U) && (g_tcu_event_ended == 0U));

  uint32_t tcu_start_evt = HSP_MONITOR_TCU_TASK_EVT_STARTED_MASK(HSP_MONITOR_TASK_COMPARATOR_0) | HSP_MONITOR_TCU_TASK_EVT_STARTED_MASK(HSP_MONITOR_TASK_COMPARATOR_1);
  uint32_t tcu_end_evt = HSP_MONITOR_TCU_TASK_EVT_ENDED_MASK(HSP_MONITOR_TASK_COMPARATOR_0) | HSP_MONITOR_TCU_TASK_EVT_ENDED_MASK(HSP_MONITOR_TASK_COMPARATOR_1);
  if ((g_tcu_event_started != tcu_start_evt)
       || (g_tcu_event_ended != tcu_end_evt))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (p_bramab_buffer[0] != HSP_SEQ_PL_ID_SYNC1)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (p_bramab_buffer[1] != HSP_SEQ_PL_ID_SYNC0)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Deinit part -----------------------------------------------------------------------------------------------------*/
  ret_mw = HSP_SEQ_EVENT_Disable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_StopTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_1);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_StopTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0);
  if (ret_mw != HSP_CORE_OK)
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
 * @brief Record Counter Processing list
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_Counter(hsp_engine_context_t *hmw, uint32_t *p_counter)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, HSP_SEQ_PL_ID_COUNTER);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_counter, p_counter, 0U);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

/**
 * @brief Record Notification Processing list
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

/**
 * @brief Record Sync Processing list
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_Sync(hsp_engine_context_t *hmw, uint32_t pl_id, uint32_t *p_pop_buffer, uint32_t *p_buffer)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, pl_id);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaISet_u32(hmw, pl_id, p_pop_buffer, HSP_SEQ_IOTYPE_POP_1);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaIModAdd_u32(hmw, p_pop_buffer, 1U, (uint32_t) p_buffer, 16U, HSP_SEQ_IOTYPE_DEFAULT);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

void proclist_tcu_started_cb(void *p_mw_ctx, uint32_t value)
{
  g_tcu_event_started = value;
}

void proclist_tcu_ended_cb(void *p_mw_ctx, uint32_t value)
{
  g_tcu_event_ended = value;
}

void proclist_notif_cb(void *p_mw_ctx, uint32_t value)
{
  plnotif_it_id = value;
  plnotif_it_occurred++;
}
