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
#include "mw_hsp_valid_f_adcin.h"

#include "hsp_core.h"
#include "hsp_bram.h"
#include "hsp_proclist.h"
#include "hsp_monitoring.h"

/* Private constants ---------------------------------------------------------*/
#define VALID_HSP_TIMEOUT_MS  50U  /* timeout in millisecond */
#define HSP_SEQ_PL_ID_COUNTER  HSP_SEQ_EVENT_5

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static volatile uint32_t g_tcu_event_started = 0U;
static volatile uint32_t g_tcu_event_ended = 0U;
static volatile uint32_t g_error_fault_count = 0U;
static volatile uint32_t g_error_minor_count = 0U;

/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_Record_PL_ReadADCReg(hsp_engine_context_t *hmw, uint32_t *p_counter,
                                                  uint32_t adcin_data_address,
                                                  uint32_t bramab_result_address);
static uint32_t MW_HSP_VALID_Record_PL_ReadADCRegx(hsp_engine_context_t *hmw, uint32_t *p_counter,
                                                  uint32_t *adcin_data_address, uint32_t array_size,
                                                  uint32_t **p_bramab_result_address);
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
static void adcin_error_cb(void *p_mw_ctx, uint32_t err_code, uint32_t err_inf);
#else
static void adcin_error_cb(void *p_mw_ctx, uint32_t err_status, uint32_t err_code, uint32_t err_inf);
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
static void tcu_task_started_cb(void *p_mw_ctx, uint32_t value);
static void tcu_task_ended_cb(void *p_mw_ctx, uint32_t value);

/* Exported functions --------------------------------------------------------*/
/**
  * @brief HSP Engine ADCIN all channels trigger test.
  * @par Test Description
  *  The main objective of this test is to check that ADC data forwarded to HSP through ADCIN,
  *  without channel filtering, triggers the related processing list.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The processing list start and completion notifications must be raised after the ADC sequence starts.
  *  The counter updated by the processing list in BRAM must be incremented once.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_12, REQ_HSP_PROCLIST_13, REQ_HSP_PROCLIST_14
  * @par Configuration Reference
  *  CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ADCIN_AllChannels(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;
  hsp_engine_hw_context_t h_hw_ctx;
  uint32_t a_adcin_selected[8U];

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  h_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &h_hw_ctx);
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

  uint32_t *p_bramab_adc_result = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_adc_result == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramab_adc_result = 0U;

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

  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0, HSP_SEQ_PL_ID_COUNTER);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure and start the ADCIN Trigger to trigger the Processing List */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;

  /* Attach the Processing to a DMA Trigger and enable the HSP Triggers */
  hsp_seq_event_adcin_config_t pl_adcin_config;
  pl_adcin_config.adc_source = HSP_ADCIN_SRC_ADC1;
  pl_adcin_config.adc_channel_filter = HSP_SEQ_ADCIN_FILTER_CHANNEL_NONE;
  ret_mw = HSP_SEQ_EVENT_SetConfig_ADCIN(&hhspmw, 
                                         HSP_SEQ_PL_ID_COUNTER, HSP_SEQ_EVENT_SYNC_TCU_DISABLED,
                                         &pl_adcin_config, 1U,
                                         a_adcin_selected);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Record the Processing List */
  if (MW_HSP_VALID_Record_PL_ReadADCReg(&hhspmw, p_bramab_counter,
                                        a_adcin_selected[0U],
                                        (uint32_t)p_bramab_adc_result) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the ADC instance */
  if (hsp_proclist_adcin_adc_init_all_channels_test() == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the HSP interfaces before to start ADC */
  uint32_t hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_COUNTER);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_ADCIN_Enable(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start ADC Conversion */
  hsp_proclist_adcin_adc_start_all_channels_test();

  /* Check until the processing list is terminated */
  while (g_tcu_event_started == 0U);

  while (g_tcu_event_ended == 0U);

  hsp_proclist_adcin_adc_stop_all_channels_test();

  ret_mw = HSP_SEQ_ADCIN_Disable(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Check the results */
  if (*p_bramab_counter != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Check the results */
//  if ((*p_bramab_adc_result < 0x0700) || (*p_bramab_adc_result > 0x0800))
//  {
//    VALIDATION_CHECK_FAIL(__LINE__);
//  }
//  
  
  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief HSP Engine ADCIN channel filtering trigger test.
  * @par Test Description
  *  The main objective of this test is to check that an ADCIN channel filter can be configured
  *  so that the related processing list is triggered on the selected ADC channel.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The processing list start and completion notifications must be raised for a conversion matching
  *  the configured ADC channel filter.
  *  The counter updated by the processing list in BRAM must be incremented once.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_12, REQ_HSP_PROCLIST_13, REQ_HSP_PROCLIST_14
  * @par Configuration Reference
  *  CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ADCIN_ChannelFiltering(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;
  uint32_t a_adcin_selected[8U];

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

  uint32_t *p_bramab_adc_result = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_bramab_adc_result == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  *p_bramab_adc_result = 0U;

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

  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0, HSP_SEQ_PL_ID_COUNTER);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure and start the ADCIN Trigger to trigger the Processing List */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;

  /* Attach the Processing to a DMA Trigger and enable the HSP Triggers */
  hsp_seq_event_adcin_config_t pl_adcin_config;
  pl_adcin_config.adc_source = HSP_ADCIN_SRC_ADC2;
  pl_adcin_config.adc_channel_filter = HSP_SEQ_ADCIN_FILTER_CHANNEL_10;
  ret_mw = HSP_SEQ_EVENT_SetConfig_ADCIN(&hhspmw,
                                         HSP_SEQ_PL_ID_COUNTER, HSP_SEQ_EVENT_SYNC_TCU_DISABLED,
                                         &pl_adcin_config, 1U,
                                         a_adcin_selected);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Record the Processing List */
  if (MW_HSP_VALID_Record_PL_ReadADCReg(&hhspmw, p_bramab_counter,
                                        a_adcin_selected[0U],
                                        (uint32_t)p_bramab_adc_result) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Initialize the ADCIN filter channel test */
  if (hsp_proclist_adcin_adc_init_filter_channel_test() == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the HSP interfaces before to start ADC */
  uint32_t hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_COUNTER);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_ADCIN_Enable(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the ADCIN filter channel test */
  hsp_proclist_adcin_adc_start_filter_channel_test();

  while (g_tcu_event_started == 0U);

  while (g_tcu_event_ended == 0U);

  if (*p_bramab_counter != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  g_tcu_event_started = 0U;
  hsp_proclist_adcin_adc_trig_next_conversion_filter_channel_test();

  uint32_t tickstart = HAL_GetTick();
  while (((HAL_GetTick() - tickstart) < 100U) && (g_tcu_event_started == 0U)) {};

  /* The Processing List must not be executed */
  if (g_tcu_event_started != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  hsp_proclist_adcin_adc_stop_filter_channel_test();

  ret_mw = HSP_SEQ_ADCIN_Disable(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_EVENT_Disable(&hhspmw, hsp_event_mask);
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
  * @brief HSP Engine ADCIN combined channels synchronization test.
  * @par Test Description
  *  The main objective of this test is to check that ADCIN synchronization delays the processing list
  *  execution until the paired ADCIN receives its matching filtered channel.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The first filtered channel alone must not trigger the processing list.
  *  Once the synchronized second ADCIN receives its filtered channel, the processing list must run.
  *  The counter updated by the processing list in BRAM must be incremented once.
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_12, REQ_HSP_PROCLIST_13, REQ_HSP_PROCLIST_14
  * @par Configuration Reference
  *  CF2
  * @par Called functions
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_ADCIN_CombineChannels(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;
  uint32_t a_adcin_selected[8U];
  uint32_t *p_bramab_adc_result[2U];

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  if (HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx) != HSP_CORE_OK)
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

  for (uint32_t i = 0; i < 2U; i++)
  {
    p_bramab_adc_result[i] = HSP_BRAM_Malloc(&hhspmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT);
    if (p_bramab_adc_result[i] == NULL)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
    *p_bramab_adc_result[i] = 0U;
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

  ret_mw = HSP_MONITOR_StartTaskComparator(&hhspmw, HSP_MONITOR_TASK_COMPARATOR_0, HSP_SEQ_PL_ID_COUNTER);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure and start the ADCIN Trigger to trigger the Processing List */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;

  /* Attach the Processing to a DMA Trigger and enable the HSP Triggers */
  hsp_seq_event_adcin_config_t pl_adcin_config[2U] =
  {
    {
      .adc_source = HSP_ADCIN_SRC_ADC3,
      .adc_channel_filter = HSP_SEQ_ADCIN_FILTER_CHANNEL_10
    },
    {
      .adc_source = HSP_ADCIN_SRC_ADC3,
      .adc_channel_filter = HSP_SEQ_ADCIN_FILTER_CHANNEL_8
    }
  };

  ret_mw = HSP_SEQ_EVENT_SetConfig_ADCIN(&hhspmw,
                                         HSP_SEQ_PL_ID_COUNTER, HSP_SEQ_EVENT_SYNC_TCU_DISABLED,
                                         pl_adcin_config, 2U,
                                         a_adcin_selected);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Record the Processing List */
  if (MW_HSP_VALID_Record_PL_ReadADCRegx(&hhspmw, p_bramab_counter,
                                        a_adcin_selected, 2U,
                                        p_bramab_adc_result) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Init the ADC instances */
  if (hsp_proclist_adcin_adc_init_combine_channels_test() == NULL)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the HSP interfaces before to start ADC */
  uint32_t hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_COUNTER);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_ADCIN_Enable(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the first ADC conversion */
  g_tcu_event_started = 0U;
  hsp_proclist_adcin_adc_start_combine_channels_test();

  hsp_event_mask = HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_COUNTER);
  ret_mw = HSP_SEQ_EVENT_Enable(&hhspmw, hsp_event_mask);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  uint32_t tickstart = HAL_GetTick();
  while ((HAL_GetTick() - tickstart) < 100U)  {};

  /* The Processing List must not be executed */
  if (g_tcu_event_started != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Start the second ADC conversion */
  g_tcu_event_started = 0U;
  g_tcu_event_ended = 0U;
  hsp_proclist_adcin_adc_trig_next_conversion_combine_channels_test();

  /* Wait the Start and the End of the Processing List */
  while (g_tcu_event_started == 0U);

  while (g_tcu_event_ended == 0U);

  if (*p_bramab_counter != 1U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  hsp_proclist_adcin_adc_stop_combine_channels_test();

  ret_mw = HSP_SEQ_ADCIN_Disable(&hhspmw);
  if (ret_mw != HSP_CORE_OK)
  {
     VALIDATION_CHECK_FAIL(__LINE__);
  }

  ret_mw = HSP_SEQ_EVENT_Disable(&hhspmw, hsp_event_mask);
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
static uint32_t MW_HSP_VALID_Record_PL_ReadADCReg(hsp_engine_context_t *hmw, uint32_t *p_counter,
                                                  uint32_t adcin_data_address,
                                                  uint32_t bramab_result_address)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, HSP_SEQ_PL_ID_COUNTER);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_counter, p_counter, HSP_SEQ_IOTYPE_DEFAULT);
  if (mw_status != HSP_CORE_OK) error++;

//  mw_status = HSP_SEQ_ScaSet_u32(hmw, (uint32_t *)adcin_data_address, (uint32_t *)bramab_result_address, HSP_SEQ_IOTYPE_ADC_0);
//  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_VectCopy_f32(hmw, (float32_t *)adcin_data_address, (float32_t *)bramab_result_address, 1U, HSP_SEQ_IOTYPE_ADC_0);
  if (mw_status != HSP_CORE_OK) error++;
  
  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

static uint32_t MW_HSP_VALID_Record_PL_ReadADCRegx(hsp_engine_context_t *hmw, uint32_t *p_counter,
                                                  uint32_t *adcin_data_address, uint32_t array_size,
                                                  uint32_t **p_bramab_result_address)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, HSP_SEQ_PL_ID_COUNTER);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_counter, p_counter, HSP_SEQ_IOTYPE_DEFAULT);
  if (mw_status != HSP_CORE_OK) error++;

  for (uint32_t i = 0; i < array_size; i++)
  {
    mw_status = HSP_SEQ_ScaSet_u32(hmw, (uint32_t *)(adcin_data_address[i]), p_bramab_result_address[i], HSP_SEQ_IOTYPE_DEFAULT);
    if (mw_status != HSP_CORE_OK) error++;
  }

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}


/* Callbacks -----------------------------------------------------------------*/
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
static void adcin_error_cb(void *p_mw_ctx, uint32_t fw_err_code, uint32_t err_inf)
{
  g_error_fault_count++;
}
#else
static void adcin_error_cb(void *p_mw_ctx, uint32_t err_status, uint32_t fw_err_code, uint32_t err_inf)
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

static void tcu_task_started_cb(void *p_mw_ctx, uint32_t value)
{
  g_tcu_event_started = value;
}

static void tcu_task_ended_cb(void *p_mw_ctx, uint32_t value)
{
  g_tcu_event_ended = value;
}