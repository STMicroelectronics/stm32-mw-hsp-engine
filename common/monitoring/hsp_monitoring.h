/**
  ******************************************************************************
  * @file    hsp_monitoring.h
  * @brief   Header file for hsp_monitoring.c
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

/* Define to prevent recursive  ----------------------------------------------*/
#ifndef HSP_MONITORING_H
#define HSP_MONITORING_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "hsp_api_def.h"
#include "hsp_conf.h"
#include "hsp_hw_if.h"

/** @addtogroup HSP_ENGINE
  * @{
  */

/** @defgroup HSP_MONITORING HSP Monitoring
  * @{
  */
#define HSP_MONITOR_TSC_TASK_FILTER_NONE  (0xFFFFUL)

typedef enum
{
  HSP_TIMESTAMP_SPE_BREAK,
  HSP_TIMESTAMP_TASK_CHANGE,
  HSP_TIMESTAMP_PFCT_CHANGE,
} hsp_monitor_tsc_mode_t;

typedef struct
{
  uint32_t prescaler;    /*! Prescaler for the Timestamp counter */
  uint32_t task_filter;  /*! ID of task to monitor */
} hsp_monitor_tsc_config_t;

typedef struct
{
  uint8_t group_a;
  uint8_t group_b;
} hsp_snoop_config_t;

/** @defgroup HSP_MONITORING_Exported_Functions HSP Core Exported Functions
  * @{
  */
/** @defgroup HSP_CORE_Exported_Functions_Group1 HSP Task Comparator Management
  * @{
  */
hsp_core_status_t HSP_MONITOR_StartTaskComparator(const hsp_engine_context_t *hmw, uint32_t tcu_id, uint32_t task_id);
hsp_core_status_t HSP_MONITOR_StartTaskComparator_IT(const hsp_engine_context_t *hmw, uint32_t tcu_id,
                                                     uint32_t task_id);
hsp_core_status_t HSP_MONITOR_StopTaskComparator(const hsp_engine_context_t *hmw, uint32_t tcu_id);

/**
  * @}
  */

/** @defgroup HSP_MONITORING_Exported_Functions_Group2 HSP TimeStamp Capture
  * @{
  */
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
hsp_core_status_t HSP_MONITOR_SetConfigTimestampCapture(const hsp_engine_context_t *hmw,
                                                        const hsp_monitor_tsc_config_t *p_config);
hsp_core_status_t HSP_MONITOR_StartTimestampCapture(hsp_engine_context_t *hmw, hsp_monitor_tsc_mode_t mode);
hsp_core_status_t HSP_MONITOR_StartTimestampCapture_IT(hsp_engine_context_t *hmw,
                                                       hsp_monitor_tsc_mode_t mode,
                                                       hsp_hw_if_buffer_t *p_fetch_buffer);
hsp_core_status_t HSP_MONITOR_StopTimestampCapture(const hsp_engine_context_t *hmw);
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

/**
  * @}
  */

/** @defgroup HSP_MONITORING_Exported_Functions_Group3 HSP SNOOP
  * @{
  */
hsp_core_status_t HSP_MONITOR_SNOOP_Enable(hsp_engine_context_t *hmw, const hsp_snoop_config_t *p_config);
hsp_core_status_t HSP_MONITOR_SNOOP_Disable(hsp_engine_context_t *hmw);

/**
  * @}
  */

/** @defgroup HSP_MONITORING_Exported_Functions_Group4 HSP Counters
  * @{
  */
uint32_t HSP_MONITOR_GetPerformanceCounter(hsp_engine_context_t *hmw);

/**
  * @}
  */

/** @defgroup HSP_MONITORING_Exported_Functions_Group5 HSP Break management
  * @{
  */
hsp_core_status_t HSP_MONITOR_SetBreakMultiOutput(hsp_engine_context_t *hmw,
                                                  const uint32_t *p_config_array, uint32_t config_array_size);

/**
  * @}
  */

/** @defgroup HSP_MONITORING_Exported_Functions_Group6 HSP Callbacks
  * @{
  */
hsp_core_status_t HSP_MONITOR_RegisterTCU_TaskStartedCallback(hsp_engine_context_t *hmw,
                                                              p_hsp_engine_one_param_cb_t p_callback);
hsp_core_status_t HSP_MONITOR_RegisterTCU_TaskEndedCallback(hsp_engine_context_t *hmw,
                                                            p_hsp_engine_one_param_cb_t p_callback);
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
hsp_core_status_t HSP_MONITOR_RegisterTSC_TimestampBufferFullCallback(hsp_engine_context_t *hmw,
                                                                      p_hsp_engine_cb_t p_callback);
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* HSP_MONITORING_H */
