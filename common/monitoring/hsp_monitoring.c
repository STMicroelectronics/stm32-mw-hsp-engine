/**
  ******************************************************************************
  * @file    hsp_monitoring.c
  * @brief   This file implements the HSP Core functions.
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
#include "hsp_monitoring.h"
#include "hsp_hw_if.h"

/** @addtogroup HSP_ENGINE
  * @{
  */

/** @addtogroup HSP_MONITORING
  * @{
  */

/** @addtogroup HSP_MONITORING_Exported_Functions
  * @{
  */

/** @addtogroup HSP_MONITORING_Exported_Functions_Group1
  * @{
  */
/**
  * @brief Configure and start the monitoring of a Task.
  * @param  hmw      Pointer to a hsp_engine_context_t.
  * @param  tcu_id   ID of the Task Comparator Unit.
  * @param  task_id  Task ID to monitor.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_StartTaskComparator(const hsp_engine_context_t *hmw, uint32_t tcu_id, uint32_t task_id)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  HSP_ASSERT_DBG_STATE(hmw->global_state, (uint32_t)HSP_CORE_STATE_IDLE);

  if (HSP_HW_IF_StartTaskComparator(&(hmw->hw_if_ctx), tcu_id, task_id) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @brief Configure and start the monitoring of a Task in IT mode.
  * @param  hmw      Pointer to a hsp_engine_context_t.
  * @param  tcu_id   ID of the Task Comparator Unit.
  * @param  task_id  Task ID to monitor.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_StartTaskComparator_IT(const hsp_engine_context_t *hmw, uint32_t tcu_id, uint32_t task_id)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  HSP_ASSERT_DBG_STATE(hmw->global_state, (uint32_t)HSP_CORE_STATE_IDLE);

  if (HSP_HW_IF_StartTaskComparator_IT(&(hmw->hw_if_ctx), tcu_id, task_id) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @brief Stop the monitoring of a Task.
  * @param  hmw     Pointer to a hsp_engine_context_t.
  * @param  tcu_id  ID of the Task Comparator Unit.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_StopTaskComparator(const hsp_engine_context_t *hmw, uint32_t tcu_id)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  HSP_ASSERT_DBG_STATE(hmw->global_state, (uint32_t)HSP_CORE_STATE_IDLE);

  if (HSP_HW_IF_StopTaskComparator(&(hmw->hw_if_ctx), tcu_id) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @}
  */

/** @addtogroup HSP_MONITORING_Exported_Functions_Group2
  * @{
  */
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
/**
  * @brief  Enable the Timestamp capture.
  * @param  hmw   Pointer to the MW context.
  * @param  mode  Mode of capture.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_SetConfigTimestampCapture(const hsp_engine_context_t *hmw,
                                                        const hsp_monitor_tsc_config_t *p_config)
{
  HSP_ASSERT_DBG_PARAM(hmw != NULL);
  HSP_ASSERT_DBG_PARAM(p_config != NULL);

#if 0
  if (HSP_HW_IF_TSC_Enable(&(hmw->hw_if_ctx), (uint32_t)mode) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }
#endif /* 0 */
  return HSP_CORE_OK;
}

/**
  * @brief  Start the Timestamp capture.
  * @param  hmw   Pointer to the MW context.
  * @param  mode  Mode of capture.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_StartTimestampCapture(hsp_engine_context_t *hmw,
                                                    hsp_monitor_tsc_mode_t mode)
{
  HSP_ASSERT_DBG_PARAM(hmw != NULL);

  if (HSP_HW_IF_TSC_Start(&(hmw->hw_if_ctx), (uint32_t)mode) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @brief  Start the Timestamp capture in IT mode.
  * @param  hmw   Pointer to the MW context.
  * @param  mode  Mode of capture.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_StartTimestampCapture_IT(hsp_engine_context_t *hmw,
                                                       hsp_monitor_tsc_mode_t mode,
                                                       hsp_hw_if_buffer_t *p_fetch_buffer)
{
  HSP_ASSERT_DBG_PARAM(hmw != NULL);

  if (HSP_HW_IF_TSC_Start_IT(&(hmw->hw_if_ctx), (uint32_t)mode, p_fetch_buffer) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @brief  Stop the Timestamp capture.
  * @param  hmw   Pointer to the MW context.
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_StopTimestampCapture(const hsp_engine_context_t *hmw)
{
  HSP_ASSERT_DBG_PARAM(hmw != NULL);

  if (HSP_HW_IF_TSC_Stop(&(hmw->hw_if_ctx)) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

/**
  * @}
  */

/** @addtogroup HSP_MONITORING_Exported_Functions_Group3
  * @{
  */
/**
  * @brief Enable a group of HSP signals.
  * @param  hmw  Pointer to the MW context.
  * @param  group_id  SNOOP Group ID
  * @param  signal    Set of signals
  * @retval HSP_CORE_OK     Operation successful.
  * @retval HSP_CORE_ERROR  Operation failed.
  */
hsp_core_status_t HSP_MONITOR_SNOOP_Enable(hsp_engine_context_t *hmw, const hsp_snoop_config_t *p_config)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));
  HSP_ASSERT_DBG_STATE(hmw->global_state, (uint32_t)HSP_CORE_STATE_IDLE);

  if (HSP_HW_IF_SNOOP_SetSignal(&(hmw->hw_if_ctx), (const uint8_t *)p_config, 2U) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @brief Disable all SNOOP signals.
  * @param  hmw  Pointer to the MW context.
  * @param  group_id  SNOOP Group ID
  * @retval HSP_CORE_OK     Success.
  * @retval HSP_CORE_ERROR  Running failed.
  */
hsp_core_status_t HSP_MONITOR_SNOOP_Disable(hsp_engine_context_t *hmw)
{
  uint8_t a_config[2U] = { 0U, 0U };

  HSP_ASSERT_DBG_PARAM((hmw != NULL));
  HSP_ASSERT_DBG_STATE(hmw->global_state, (uint32_t)HSP_CORE_STATE_IDLE);

  if (HSP_HW_IF_SNOOP_SetSignal(&(hmw->hw_if_ctx), a_config, 2U) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @}
 */

/** @addtogroup HSP_MONITORING_Exported_Functions_Group4
  * @{
  */
/**
  * @brief Get HSP Performance counter.
  * @param  hmw  Pointer to the MW context.
  * @return  counter value
  */
uint32_t HSP_MONITOR_GetPerformanceCounter(hsp_engine_context_t *hmw)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  return *(hmw->hbram.p_perf_monitor_counter);
}

/**
  * @}
  */

/** @addtogroup HSP_MONITORING_Exported_Functions_Group5
  * @{
  */
hsp_core_status_t HSP_MONITOR_SetBreakMultiOutput(hsp_engine_context_t *hmw,
                                                  const uint32_t *p_config_array, uint32_t config_array_size)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));
  HSP_ASSERT_DBG_PARAM((p_config_array != NULL));

  HSP_ASSERT_DBG_STATE(hmw->global_state, (uint32_t)HSP_CORE_STATE_IDLE);

  if (HSP_HW_IF_BREAK_SetMultiOutput(&(hmw->hw_if_ctx), p_config_array, config_array_size) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

/**
  * @}
  */

/** @addtogroup HSP_MONITORING_Exported_Functions_Group6
  * @{
  */
hsp_core_status_t HSP_MONITOR_RegisterTCU_TaskStartedCallback(hsp_engine_context_t *hmw,
                                                              p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  if (HSP_HW_IF_RegisterTCU_TaskStartedCallback(&(hmw->hw_if_ctx), p_callback) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

hsp_core_status_t HSP_MONITOR_RegisterTCU_TaskEndedCallback(hsp_engine_context_t *hmw,
                                                            p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  if (HSP_HW_IF_RegisterTCU_TaskEndedCallback(&(hmw->hw_if_ctx), p_callback) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
hsp_core_status_t HSP_MONITOR_RegisterTSC_TimestampBufferFullCallback(hsp_engine_context_t *hmw,
                                                                      p_hsp_engine_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM((hmw != NULL));

  if (HSP_HW_IF_RegisterTSC_TimestampBufferFullCallback(&(hmw->hw_if_ctx), p_callback) != HSP_IF_OK)
  {
    return HSP_CORE_ERROR;
  }

  return HSP_CORE_OK;
}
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

/**
  * @}
  */
