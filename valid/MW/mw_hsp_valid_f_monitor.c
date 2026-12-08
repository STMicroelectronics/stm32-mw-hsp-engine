/**
  ******************************************************************************
  * @file    mw_hsp_valid_monitor.c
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
#include "mw_hsp_valid_f_monitor.h"

#include "hsp_core.h"
#include "hsp_bram.h"
#include "hsp_proclist.h"
#include "hsp_monitoring.h"
#include "hsp_proclist_conditional.h"

/* Private constants ---------------------------------------------------------*/
#define TIMESTAMP_MAX  25U
#define VALID_HSP_TIMEOUT_MS  50U  /* timeout in millisecond */
#define HSP_SEQ_PL_ID_COUNTER  HSP_SEQ_EVENT_5
#define HSP_SEQ_PL_ID_PFCT_LOOP  (22U)

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static volatile uint32_t g_tcu_event_started = 0U;
static volatile uint32_t g_tcu_event_ended = 0U;
static volatile uint32_t g_error_fault_count = 0U;
static volatile uint32_t g_error_minor_count = 0U;
static volatile uint32_t g_tsc_complete = 0U;
static volatile uint32_t g_tsc_error = 0U;

/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_Record_PL_Counter(hsp_engine_context_t *hmw, uint32_t pl_id, uint32_t *p_counter);
static uint32_t MW_HSP_VALID_Record_PL_PFCTLoop(hsp_engine_context_t *hmw, uint32_t *p_counter,
                                                float32_t *p_counter_f32);
static uint32_t MW_HSP_VALID_Record_PL_BuggyCounter(hsp_engine_context_t *hmw, uint32_t pl_id, uint32_t *p_counter);
static uint32_t MW_HSP_VALID_Record_PL_PFCT28(hsp_engine_context_t *hmw, uint32_t pl_id);

#if defined(USE_HAL_HSP_CUBE1_LEGACY)
static void monitor_error_cb(void *p_mw_ctx, uint32_t err_code, uint32_t err_inf);
#else
static void monitor_error_cb(void *p_mw_ctx, uint32_t err_status, uint32_t err_code, uint32_t err_inf);
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
static void tcu_task_started_cb(void *p_mw_ctx, uint32_t value);
static void tcu_task_ended_cb(void *p_mw_ctx, uint32_t value);
static void mw_hsp_valid_monitor_tsc_complete_cb(void *p_mw_ctx);
static void mw_hsp_valid_monitor_tsc_error_cb(void *p_mw_ctx);
static void proclist_notif_cb(void *p_mw_ctx, uint32_t value);

/* Exported functions --------------------------------------------------------*/
/**
  * @brief HSP Engine task start/end monitoring test.
  * @par Test Description
  *  The main objective of this test is to verify that the HSP monitoring service can report the start and end of a
  *  processing list execution through the Task Comparator Unit callbacks.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  For each configured Task Comparator Unit, the processing list execution must generate one task-started callback
  *  followed by one task-ended callback. After each completed execution, the BRAM counter updated by the processing
  *  list must contain the expected value, confirming that the task monitoring notifications and the processing list
  *  execution are consistent.
  * @par SRS Requirement IDs
  *  REQ_HSP_MONITORING_05, REQ_HSP_ROBU_05
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_MonitorTaskExecution(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;
  #define TCU_ID_MAX 4U
  uint32_t a_tcu_ids[TCU_ID_MAX] = {HSP_MONITOR_TASK_COMPARATOR_0, HSP_MONITOR_TASK_COMPARATOR_1, HSP_MONITOR_TASK_COMPARATOR_2, HSP_MONITOR_TASK_COMPARATOR_3};
  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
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
  if (MW_HSP_VALID_Record_PL_Counter(&hhspmw, HSP_SEQ_PL_ID_COUNTER, p_bramab_counter) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the Task Comparator Unit to monitor the processing list execution */
  ret_mw = HSP_MONITOR_RegisterTCU_TaskStartedCallback(&hhspmw, tcu_task_started_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_RegisterTCU_TaskEndedCallback(&hhspmw, tcu_task_ended_cb);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  for (uint32_t tcu_idx = 0U; tcu_idx < TCU_ID_MAX; tcu_idx++)
  {
    g_tcu_event_started = 0U;
    g_tcu_event_ended = 0U;

    ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, a_tcu_ids[tcu_idx], HSP_SEQ_PL_ID_COUNTER);
    if (ret_mw != HSP_CORE_OK)
    {
        VALIDATION_CHECK_FAIL(__LINE__);
    }

    /* Trigger the Processing List */
    ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_COUNTER, 0U);
    if (ret_mw != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    while (g_tcu_event_started == 0U);

    while (g_tcu_event_ended == 0U);

    if (*p_bramab_counter != (tcu_idx + 1U))
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

   ret_mw = HSP_MONITOR_StopTaskComparator(&hhspmw, a_tcu_ids[tcu_idx]);
   if (ret_mw != HSP_CORE_OK)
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
  * @brief HSP Engine Timestamp capture in PFCT mode.
  * @par Test Description
  *  The main objective of this test is to verify that the HSP monitoring service can capture timestamp data
  *  at each Processing function execution change.
  *  The TimeStamp data are captured in a buffer through a DMA transfer triggered by the HSP Trigger Output event
  *  configured on the Timestamp Capture event. This DMA configuration allows to have the best performance to 
  *  capture all timestamp data with minimal CPU intervention and reducing the Timestamp Overrun issue.
  *  The test verify two configurations:
  *    1 - Timestamp capture without using the prescaler (i.e. without the free-running counter)
  *        This configuration allows to get a Processing Function counter which is incremented each time a different processing function is executed
  *    2 - Timestamp capture with the prescaler configured to have a timestamp counter.
  *        This configuration allows to get the timestamp of each processing function execution change and
  *        then to monitor the time spent by each processing function.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  For each TSC configuration:
  *    1- the timestamp data must be stored in a buffer.
  *       + For the first configuration, the PFCTCNT counter must be incremented as expected by 1
  *         at each processing function change.
  *       + For the second configuration, the timestamp value must be incremented as expected by n HSP clock cycles 
  *         at each processing function change.
  *    2- the counter pointed by "p_bramab_counter" must be updated correctly
  *    3- the HSP should not report any errors
  * @par SRS Requirement IDs
  *  REQ_HSP_MONITORING_01, REQ_HSP_MONITORING_02, REQ_HSP_MONITORING_07, REQ_HSP_NOTIF_02, REQ_HSP_ROBU_05
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_MonitorTimestamp_PFCTMode_DMA(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;
  #define CAPTURED_TIMESTAMP_MAX  20U
  uint32_t a_timestamp[TIMESTAMP_MAX] = {0U};
  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_CORE_RegisterErrorCallback(&hhspmw, monitor_error_cb);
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

  float32_t *p_bramab_counter_f32 = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_counter_f32 == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramab_counter_f32 = 0.0f;

  /* Record the Processing list implementing a loop of 10 iterations calling 2 differents processing functions */
  if (MW_HSP_VALID_Record_PL_PFCTLoop(&hhspmw, p_bramab_counter, p_bramab_counter_f32) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the GPDMA1_CH0 to store timestamp data into the buffer */
  /* This DMA is configured to make single transfer at each TRGO0 pulse */
  hal_dma_handle_t *hdma = hsp_tsc_init_dma();
  if (hdma == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Usecase with FreeCounter Running disabled -----------------------------------------------------------------------*/
  /* Configure the Timestamp capture */
  hsp_monitor_tsc_config_t tsc_config;
  tsc_config.prescaler = HSP_MONITOR_TSC_PRESCALER_DISABLE; //HSP_TSC_PRESCALER_BYPASSED;  /*! Prescaler for the Timestamp counter */
  tsc_config.task_filter = HSP_MONITOR_TSC_TASK_FILTER_NONE;  /*! Task filter for the Timestamp capture */
  ret_mw = HSP_MONITOR_SetConfigTimestampCapture(&hhspmw, &tsc_config);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Applicative TSC callback before to start the TimeStamp Capture */
  if (HSP_MONITOR_RegisterTSC_CompleteCallback(&hhspmw, mw_hsp_valid_monitor_tsc_complete_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (HSP_MONITOR_RegisterTSC_ErrorCallback(&hhspmw, mw_hsp_valid_monitor_tsc_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Timestamp capture */
  g_tsc_complete = 0U;
  g_tsc_error = 0U;
  ret_mw = HSP_MONITOR_StartTimestampCapture(&hhspmw, HSP_MONITOR_TSC_PFCT_CHANGE, (void *)a_timestamp, CAPTURED_TIMESTAMP_MAX * sizeof(uint32_t));
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the processing list */
  volatile uint32_t *p_gpdma1_xfer_cplt = hsp_tsc_get_dma_tc_counter_address();
  *p_gpdma1_xfer_cplt = 0U;
  g_error_fault_count = 0U;
  g_error_minor_count = 0U;
  ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_PFCT_LOOP, 2000U);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_fault_count != 0U)
  {
    mw_hsp_valid_hsp1_hal_deinit();

    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_minor_count != 0U)
  {
    mw_hsp_valid_hsp1_hal_deinit();

    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (*p_bramab_counter != 10U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_tsc_complete != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_tsc_error != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* For each timestamp, the PFCTNB counter must be incremented by 1 */
  for (uint32_t idx = 1U; idx <= CAPTURED_TIMESTAMP_MAX; idx++)
  {
    hsp_monitor_tsc_timestamp_t timestamp;

    /* Extract the PFCTNB counter and check its value */
    timestamp.raw = a_timestamp[idx - 1U];

    if (timestamp.no_free_counter.task_number != HSP_SEQ_PL_ID_PFCT_LOOP)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (timestamp.no_free_counter.pfct_number != idx)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Usecase with FreeCounter Running enabled ------------------------------------------------------------------------*/
  /* Reset the timestamp array */
  memset(a_timestamp, 0U, TIMESTAMP_MAX * sizeof(uint32_t));

  /* Configure the TimeStamp */
  tsc_config.prescaler = HSP_TSC_PRESCALER_BYPASSED;  /*! Prescaler for the Timestamp counter */
  tsc_config.task_filter = HSP_MONITOR_TSC_TASK_FILTER_NONE;  /*! Task filter for the Timestamp capture */
  ret_mw = HSP_MONITOR_SetConfigTimestampCapture(&hhspmw, &tsc_config);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Applicative TSC callback before to start the TimeStamp Capture */
  if (HSP_MONITOR_RegisterTSC_CompleteCallback(&hhspmw, mw_hsp_valid_monitor_tsc_complete_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (HSP_MONITOR_RegisterTSC_ErrorCallback(&hhspmw, mw_hsp_valid_monitor_tsc_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Timestamp capture */
  ret_mw = HSP_MONITOR_StartTimestampCapture(&hhspmw, HSP_MONITOR_TSC_PFCT_CHANGE,
                                             (void *)a_timestamp, CAPTURED_TIMESTAMP_MAX * sizeof(uint32_t));
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the processing list */
  *p_gpdma1_xfer_cplt = 0U;
  *p_bramab_counter = 0U;
  g_error_fault_count = 0U;
  g_error_minor_count = 0U;
  ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_PFCT_LOOP, 2000U);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_fault_count != 0U)
  {
    mw_hsp_valid_hsp1_hal_deinit();

    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_minor_count != 0U)
  {
    mw_hsp_valid_hsp1_hal_deinit();

    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (*p_bramab_counter != 10U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_tsc_complete != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_tsc_error != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* For each timestamp, the PFCTNB counter must be incremented by 1 */
#warning "Ask why first element is 0"
  for (uint32_t idx = 1U; idx < CAPTURED_TIMESTAMP_MAX; idx++)
  {
    hsp_monitor_tsc_timestamp_t timestamp;

    /* Extract the PFCTNB counter and check its value */
    timestamp.raw = a_timestamp[idx];

    if (timestamp.free_counter.task_number != HSP_SEQ_PL_ID_PFCT_LOOP)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (timestamp.free_counter.timestamp == 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* DeInit the GPDMA1_CH0 */
  hsp_tsc_deinit_dma();

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief HSP Engine Timestamp capture in Task mode.
  * @par Test Description
  *  The main objective of this test is to verify that the HSP monitoring service can capture timestamp data
  *  at each Task execution change.
  *  The TimeStamp data are captured in a buffer through a DMA transfer triggered by the HSP Trigger Output event
  *  configured on the Timestamp Capture event. This DMA configuration allows to have the best performance to 
  *  capture all timestamp data with minimal CPU intervention and reducing the Timestamp Overrun issue.
  *  The test verify two configurations:
  *    1 - Timestamp capture without using the prescaler (i.e. without the free-running counter)
  *        This configuration allows to get a Task counter which is incremented each time a different task is executed
  *    2 - Timestamp capture with the prescaler configured to have a timestamp counter.
  *        This configuration allows to get the timestamp of each task execution change and
  *        then to monitor the time spent by each task.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  For each TSC configuration:
  *    1- the timestamp data must be stored in a buffer.
  *       + For the first configuration, the TASKCNT counter must be incremented as expected by 1
  *         at each task change.
  *       + For the second configuration, the timestamp value must be incremented as expected by n HSP clock cycles 
  *         at each task change.
  *    2- the counter pointed by "p_bramab_counter" must be updated correctly
  *    3- the HSP should not report any errors
  * @par SRS Requirement IDs
  *  REQ_HSP_MONITORING_01, REQ_HSP_MONITORING_02, REQ_HSP_MONITORING_07, REQ_HSP_NOTIF_02, REQ_HSP_ROBU_05
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  *  None
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_MonitorTimestamp_TaskMode_DMA(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;
  #define HSP_PRC_EVENT_MAX  (22U)
  uint32_t a_timestamp[TIMESTAMP_MAX] = {0xDEU};
  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;
  uint32_t hsp_event_mask = 0U;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_CORE_RegisterErrorCallback(&hhspmw, monitor_error_cb);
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

  /* Record the same Processing list (implementing to increment a counter) on the 22 HSP Events */
  for (uint32_t event_id = 1U; event_id <= HSP_PRC_EVENT_MAX; event_id++)
  {
    if (MW_HSP_VALID_Record_PL_Counter(&hhspmw, event_id, p_bramab_counter) != 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    /* Attach the Processing List to the CSEG Interface */
    ret_mw = HSP_SEQ_EVENT_SetConfig_CSEG(&hhspmw, (hsp_seq_event_t)event_id, HSP_SEQ_EVENT_SYNC_TCU_DISABLED);
    if (ret_mw != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    hsp_event_mask |= HSP_SEQ_EVENT_ID_TO_BITMASK(event_id);
  }

  /* Usecase with FreeCounter Running disabled -----------------------------------------------------------------------*/
  /* Init the DMA used for TimeStamp Capture */
  if (hsp_tsc_init_dma() == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the Timestamp capture */
  hsp_monitor_tsc_config_t tsc_config;
  tsc_config.prescaler = HSP_MONITOR_TSC_PRESCALER_DISABLE; //HSP_TSC_PRESCALER_BYPASSED;  /*! Prescaler for the Timestamp counter */
  tsc_config.task_filter = HSP_MONITOR_TSC_TASK_FILTER_NONE;  /*! Task filter for the Timestamp capture */
  ret_mw = HSP_MONITOR_SetConfigTimestampCapture(&hhspmw, &tsc_config);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Applicative TSC callback before to start the TimeStamp Capture */
  if (HSP_MONITOR_RegisterTSC_CompleteCallback(&hhspmw, mw_hsp_valid_monitor_tsc_complete_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (HSP_MONITOR_RegisterTSC_ErrorCallback(&hhspmw, mw_hsp_valid_monitor_tsc_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Timestamp capture */
  g_tsc_complete = 0U;
  g_tsc_error = 0U;
  memset(a_timestamp, 0xDE, TIMESTAMP_MAX * sizeof(uint32_t));
  ret_mw = HSP_MONITOR_StartTimestampCapture(&hhspmw, HSP_MONITOR_TSC_TASK_CHANGE,
                                             (void *)a_timestamp, HSP_PRC_EVENT_MAX * sizeof(uint32_t));
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable all HSP Event attached to a Processing List */
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the processing list */
  g_error_fault_count = 0U;
  g_error_minor_count = 0U;
  ret_mw = HSP_SEQ_EVENT_Trig_CSEG(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tsc_complete == 0U);

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_fault_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_minor_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (*p_bramab_counter != HSP_PRC_EVENT_MAX)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Check the timestamp values. The timestamp should be ordered from task 1 to task 22. */
  /* This will proof also that the HSP Scheduler respect the priority event order        */
  for (uint32_t idx = 1U; idx <= HSP_PRC_EVENT_MAX; idx++)
  {
    hsp_monitor_tsc_timestamp_t timestamp;

    /* Extract the PFCTNB counter and check its value */
    timestamp.raw = a_timestamp[idx - 1U];

    if (timestamp.no_free_counter.task_number != idx)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (timestamp.no_free_counter.pfct_number != 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

#warning "Add control on the number of timestamp data captured and on the PFCTNB increment"
  /* Usecase with FreeCounter Running enabled ------------------------------------------------------------------------*/

  /* Configure the Timestamp capture */
  tsc_config.prescaler = HSP_TSC_PRESCALER_BYPASSED;
  tsc_config.task_filter = HSP_MONITOR_TSC_TASK_FILTER_NONE;  /*! Task filter for the Timestamp capture */
  ret_mw = HSP_MONITOR_SetConfigTimestampCapture(&hhspmw, &tsc_config);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Timestamp capture */
  g_tsc_complete = 0U;
  g_tsc_error = 0U;
  ret_mw = HSP_MONITOR_StartTimestampCapture(&hhspmw, HSP_MONITOR_TSC_TASK_CHANGE,
                                             (void *)a_timestamp, HSP_PRC_EVENT_MAX * sizeof(uint32_t));
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Restart the processing lists */
  memset(a_timestamp, 0xFD, TIMESTAMP_MAX * sizeof(uint32_t));
  *p_bramab_counter = 0U;
  g_error_fault_count = 0U;
  g_error_minor_count = 0U;

  ret_mw = HSP_SEQ_EVENT_Trig_CSEG(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tsc_complete == 0U);

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_fault_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_minor_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (*p_bramab_counter != HSP_PRC_EVENT_MAX)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Check the timestamp values. The timestamp should be ordered from task 1 to task 22. */
  /* This will proof also that the HSP Scheduler respect the priority event order        */
  for (uint32_t idx = 1U; idx < HSP_PRC_EVENT_MAX; idx++)
  {
    hsp_monitor_tsc_timestamp_t timestamp;

    /* Extract the PFCTNB counter and check its value */
    timestamp.raw = a_timestamp[idx];

    if (timestamp.free_counter.task_number != (idx+1U))
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }

    if (timestamp.free_counter.timestamp == 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

  /* DeInit the GPDMA1_CH0 */
  hsp_tsc_deinit_dma();

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief HSP Engine Timestamp capture in Task mode.
  * @par Test Description
  *  The main objective of this test is to verify that the HSP monitoring service can capture timestamp data
  *  at each Task execution change.
  *  The TimeStamp data are captured in a buffer through a DMA transfer triggered by the HSP Trigger Output event
  *  configured on the Timestamp Capture event. This DMA configuration allows to have the best performance to 
  *  capture all timestamp data with minimal CPU intervention and reducing the Timestamp Overrun issue.
  *  The test verify two configurations:
  *    1 - Timestamp capture without using the prescaler (i.e. without the free-running counter)
  *        This configuration allows to get a Task counter which is incremented each time a different task is executed
  *    2 - Timestamp capture with the prescaler configured to have a timestamp counter.
  *        This configuration allows to get the timestamp of each task execution change and
  *        then to monitor the time spent by each task.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  For each TSC configuration:
  *    1- the timestamp data must be stored in a buffer.
  *       + For the first configuration, the TASKCNT counter must be incremented as expected by 1
  *         at each task change.
  *       + For the second configuration, the timestamp value must be incremented as expected by n HSP clock cycles 
  *         at each task change.
  *    2- the counter pointed by "p_bramab_counter" must be updated correctly
  *    3- the HSP should not report any errors
  * @par SRS Requirement IDs
  *  REQ_HSP_MONITORING_01, REQ_HSP_MONITORING_02, REQ_HSP_MONITORING_07, REQ_HSP_NOTIF_02, REQ_HSP_ROBU_05
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  *  None
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_MonitorTimestamp_SPEBreak_DMA(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;
  uint32_t a_timestamp[TIMESTAMP_MAX] = {0U};
  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_CORE_RegisterErrorCallback(&hhspmw, monitor_error_cb);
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
  *p_bramab_counter = 0;

  /* Record the same Processing list (implementing to increment a counter) on the 22 HSP Events */
  if (MW_HSP_VALID_Record_PL_PFCT28(&hhspmw, HSP_SEQ_PL_ID_COUNTER) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the GPDMA1_CH0 to store timestamp data into the buffer */
  /* This DMA is configured to make single transfer at each TRGO0 pulse */
  hal_dma_handle_t *hdma = hsp_tsc_init_dma();
  if (hdma == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Usecase with FreeCounter Running disabled -----------------------------------------------------------------------*/
  /* Configure the Timestamp capture */
  hsp_monitor_tsc_config_t tsc_config;
  tsc_config.prescaler = HSP_MONITOR_TSC_PRESCALER_DISABLE; //HSP_TSC_PRESCALER_BYPASSED;  /*! Prescaler for the Timestamp counter */
  tsc_config.task_filter = HSP_MONITOR_TSC_TASK_FILTER_NONE;  /*! Task filter for the Timestamp capture */
  ret_mw = HSP_MONITOR_SetConfigTimestampCapture(&hhspmw, &tsc_config);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_SetDebugBreakEvents(&hhspmw, HSP_MONITOR_DEBUG_BREAK_EVENT_PFCT28);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Applicative TSC callback before to start the TimeStamp Capture */
  if (HSP_MONITOR_RegisterTSC_CompleteCallback(&hhspmw, mw_hsp_valid_monitor_tsc_complete_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (HSP_MONITOR_RegisterTSC_ErrorCallback(&hhspmw, mw_hsp_valid_monitor_tsc_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Timestamp capture */
  g_tsc_complete = 0U;
  g_tsc_error = 0U;
  memset(a_timestamp, 0xDE, TIMESTAMP_MAX * sizeof(uint32_t));
  ret_mw = HSP_MONITOR_StartTimestampCapture(&hhspmw, HSP_MONITOR_TSC_SPE_BREAK,
                                             (void *)a_timestamp, 1U * sizeof(uint32_t));
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the processing list */
  g_error_fault_count = 0U;
  g_error_minor_count = 0U;

  /* Register the Processing List Notification Callback */
  if (HSP_SEQ_RegisterProcListEventsCallback(&hhspmw, proclist_notif_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_COUNTER, 1000U);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tsc_complete == 0U);

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_fault_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_minor_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Check the timestamp values. The timestamp should be ordered from task 1 to task 22. */
  /* This will proof also that the HSP Scheduler respect the priority event order        */
  hsp_monitor_tsc_timestamp_t timestamp;

  /* Extract the PFCTNB counter and check its value */
  timestamp.raw = a_timestamp[0U];

  if (timestamp.no_free_counter.task_number != HSP_SEQ_PL_ID_COUNTER)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_ResumeDebugBreakEvents(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Usecase with FreeCounter Running enabled ------------------------------------------------------------------------*/

  /* Configure the Timestamp capture */
  tsc_config.prescaler = HSP_TSC_PRESCALER_BYPASSED;
  tsc_config.task_filter = HSP_MONITOR_TSC_TASK_FILTER_NONE;  /*! Task filter for the Timestamp capture */
  ret_mw = HSP_MONITOR_SetConfigTimestampCapture(&hhspmw, &tsc_config);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Applicative TSC callback before to start the TimeStamp Capture */
  if (HSP_MONITOR_RegisterTSC_CompleteCallback(&hhspmw, mw_hsp_valid_monitor_tsc_complete_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (HSP_MONITOR_RegisterTSC_ErrorCallback(&hhspmw, mw_hsp_valid_monitor_tsc_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the Timestamp capture */
  g_tsc_complete = 0U;
  g_tsc_error = 0U;
  memset(a_timestamp, 0xDE, TIMESTAMP_MAX * sizeof(uint32_t));
  ret_mw = HSP_MONITOR_StartTimestampCapture(&hhspmw, HSP_MONITOR_TSC_TASK_CHANGE,
                                             (void *)a_timestamp, 1U * sizeof(uint32_t));
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Restart the processing lists */
  memset(a_timestamp, 0xFD, TIMESTAMP_MAX * sizeof(uint32_t));
  *p_bramab_counter = 0U;
  g_error_fault_count = 0U;
  g_error_minor_count = 0U;

  ret_mw = HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_COUNTER, 1000U);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  while (g_tsc_complete == 0U);

  ret_mw = HSP_MONITOR_StopTimestampCapture(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_fault_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (g_error_minor_count != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Check the timestamp values. The timestamp should be ordered from task 1 to task 22. */
  /* This will proof also that the HSP Scheduler respect the priority event order        */
  /* Extract the PFCTNB counter and check its value */
  timestamp.raw = a_timestamp[0U];

  if (timestamp.free_counter.task_number != HSP_SEQ_PL_ID_COUNTER)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (timestamp.free_counter.timestamp == 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_MONITOR_ResumeDebugBreakEvents(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* DeInit the GPDMA */
  hsp_tsc_deinit_dma();

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/* Private functions ---------------------------------------------------------*/
/**
 * @brief Record Counter Processing list
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_Counter(hsp_engine_context_t *hmw, uint32_t pl_id, uint32_t *p_counter)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, pl_id);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_counter, p_counter, 0U);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

/**
 * @brief Process 2 differents processing functions in a loop of 10 iterations.
 *   The changes of processing function execution will be monitored to capture the timestamp counter at each change.
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_PFCTLoop(hsp_engine_context_t *hmw, uint32_t *p_counter, float32_t *p_counter_f32)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, HSP_SEQ_PL_ID_PFCT_LOOP);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_Loop(hmw, 10U);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_counter, p_counter, 0U);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaLn_f32(hmw, p_counter_f32, p_counter_f32, 0U);
  if (mw_status != HSP_CORE_OK) error++;

//  mw_status = HSP_SEQ_ScaF2Q31(hmw, p_counter_f32, p_counter_u32, 0U);
//  if (mw_status != HSP_CORE_OK) error++;

//  mw_status = HSP_SEQ_CounterAdd(hmw, 0U, 1U);
//  if (mw_status != HSP_CORE_OK) error++;
  mw_status = HSP_SEQ_ScaExp_f32(hmw, p_counter_f32, p_counter_f32, 0U);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_LoopEnd(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

/**
 * @brief Record Processing list generating an HSP Memory access issue
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_BuggyCounter(hsp_engine_context_t *hmw, uint32_t pl_id, uint32_t *p_counter)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, pl_id);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaDiv_f32(hmw, (float *)p_counter, (float *)p_counter, (float *)p_counter, 0U);
  if (mw_status != HSP_CORE_OK) error++;
  mw_status = HSP_SEQ_SetFlag(hmw, 28);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

/**
 * @brief Record Processing list generating an HSP Memory access issue
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_PFCT28(hsp_engine_context_t *hmw, uint32_t pl_id)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, pl_id);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_SetFlag(hmw, 28);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

/* Callbacks -----------------------------------------------------------------*/
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
void monitor_error_cb(void *p_mw_ctx, uint32_t fw_err_code, uint32_t err_inf)
{
  g_error_fault_count++;
}
#else
void monitor_error_cb(void *p_mw_ctx, uint32_t err_status, uint32_t fw_err_code, uint32_t err_inf)
{
  if (err_status == HSP_HW_IF_ERROR_FAULT)
  {
    g_error_fault_count++;
  }
  else
  {
    g_error_minor_count++;
  }
}
#endif /* USE_HAL_HSP_CUBE1_LEGACY */

void tcu_task_started_cb(void *p_mw_ctx, uint32_t value)
{
  g_tcu_event_started = value;
}

void tcu_task_ended_cb(void *p_mw_ctx, uint32_t value)
{
  g_tcu_event_ended = value;
}

void mw_hsp_valid_monitor_tsc_complete_cb(void *hmw)
{
  g_tsc_complete = 1U;
}

void mw_hsp_valid_monitor_tsc_error_cb(void *hmw)
{
  g_tsc_error = 1U;
}

void proclist_notif_cb(void *p_mw_ctx, uint32_t value)
{
//  plnotif_it_id = value;
//  plnotif_it_occurred++;
}
