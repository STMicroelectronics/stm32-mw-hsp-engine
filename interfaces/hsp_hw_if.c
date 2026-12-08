/**
  ******************************************************************************
  * @file    hsp_hw_if.c
  * @brief   This file implements the service provide by the HSP Hardware
  *          Interface.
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
#include "hsp_hw_if.h"
#include "hsp_fw_def.h"
#include "hsp_fw_ram.h"

/** @addtogroup HSP_ENGINE
  * @{
  */

/** @addtogroup HSP_INTERFACES
  * @{
  */

/** @addtogroup HSP_HW_IF
  * @{
  */

/* Private constants ---------------------------------------------------------*/
/** @defgroup HSP_HW_IF_Private_Constants HSP_HW_IF Private Constants
  * @{
  */
#define HSP_ENGINE_INSTANCE_COUNT 1U

#define GET_HAL_HSP_TRGIN_ID(trgin_id)  \
  ((trgin_id == 0U)?HAL_HSP_TRGIN_0:    \
   (trgin_id == 1U)?HAL_HSP_TRGIN_1:    \
   (trgin_id == 2U)?HAL_HSP_TRGIN_2:    \
   (trgin_id == 3U)?HAL_HSP_TRGIN_3:    \
   (trgin_id == 4U)?HAL_HSP_TRGIN_4:    \
   (trgin_id == 5U)?HAL_HSP_TRGIN_5:    \
   (trgin_id == 6U)?HAL_HSP_TRGIN_6:    \
   (trgin_id == 7U)?HAL_HSP_TRGIN_7:    \
   (trgin_id == 8U)?HAL_HSP_TRGIN_8:    \
   (trgin_id == 9U)?HAL_HSP_TRGIN_9:0xFFFFU)

#define HSP_EVENT_GET_TRGINS_MASK(evt_id)                                                                  \
  ((((evt_id) == 1U) || ((evt_id) == 6U)  || ((evt_id) == 11U) || ((evt_id) == 16U) || ((evt_id) == 21U))? \
   (uint32_t)((1UL << 3U) | (1UL << 8U)):                                                                  \
   (((evt_id) == 2U) || ((evt_id) == 7U)  || ((evt_id) == 12U) || ((evt_id) == 17U) || ((evt_id) == 22U))? \
   (uint32_t)((1UL << 4U) | (1UL << 9U)):                                                                  \
   (((evt_id) == 3U) || ((evt_id) == 8U)  || ((evt_id) == 13U) || ((evt_id) == 18U))?                      \
   (uint32_t)((1UL << 0U) | (1UL << 5U)):                                                                  \
   (((evt_id) == 4U) || ((evt_id) == 9U)  || ((evt_id) == 14U) || ((evt_id) == 19U))?                      \
   (uint32_t)((1UL << 1U) | (1UL << 6U)):                                                                  \
   (((evt_id) == 5U) || ((evt_id) == 10U) || ((evt_id) == 15U))?(uint32_t)((1UL << 2U) | (1UL << 7U)):0xFFFFU)

#define HSP_EVENT_GET_FIRST_TRGIN_ID(evt_id)  (((evt_id) + 2U) % 5U)
#define HSP_EVENT_GET_SECOND_TRGIN_ID(evt_id)  ((HSP_EVENT_GET_FIRST_TRGIN_ID((evt_id))) + 5U)

#define HSP_EVENT_GET_FIRST_ADCIN_ID(evt_id)  ((((evt_id) - 1U) & 0x3U))
#define HSP_EVENT_GET_SECOND_ADCIN_ID(evt_id)  ((HSP_EVENT_GET_FIRST_ADCIN_ID((evt_id))) + 4U)
/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup HSP_HW_IF_Private_Macros HSP_HW_IF Private Macros
  * @{
  */
#define POSITION_FIRST_ZERO(VAL) (__CLZ(__RBIT(~(VAL))))
#if defined(HAL_HSP_SMARTCLOCKING_HSPDMA)
#define HSP_HW_IF_GET_CLOCK(clock_id)                                             \
  (((clock_id) == HSP_HW_IF_SMARTCLOCKING_CTRL)?HAL_HSP_SMARTCLOCKING_CTRL:       \
   ((clock_id) == HSP_HW_IF_SMARTCLOCKING_SPE)?HAL_HSP_SMARTCLOCKING_SPE:         \
   ((clock_id) == HSP_HW_IF_SMARTCLOCKING_MMC)?HAL_HSP_SMARTCLOCKING_MMC:         \
   ((clock_id) == HSP_HW_IF_SMARTCLOCKING_HSPDMA)?HAL_HSP_SMARTCLOCKING_HSPDMA:0U)
#else /* HAL_HSP_SMARTCLOCKING_HSPDMA */
#define HSP_HW_IF_GET_CLOCK(clock_id)                                        \
  (((clock_id) == HSP_HW_IF_SMARTCLOCKING_CTRL)?HAL_HSP_SMARTCLOCKING_CTRL:  \
   ((clock_id) == HSP_HW_IF_SMARTCLOCKING_SPE)?HAL_HSP_SMARTCLOCKING_SPE:    \
   ((clock_id) == HSP_HW_IF_SMARTCLOCKING_MMC)?HAL_HSP_SMARTCLOCKING_MMC:0U)
#endif /* HAL_HSP_SMARTCLOCKING_HSPDMA */

/**
  * @brief Verify the PRC Event identifier.
  * @param  event_id  Event identifier.
  * @retval SET    event_id is valid.
  * @retval RESET  event_id is invalid.
  */
#define IS_HSP_HW_IF_PRC_EVENT_ID(event_id)  \
  (((event_id) >= HSP_HW_IF_PRC_EVENT_1) && ((event_id) <= HSP_HW_IF_PRC_EVENT_22))

/**
  * @brief Get the MW HSP Engine ID from the handle.
  * @param hhsp Handle of the HSP.
  * @param mw_id  MW HSP Engine ID to be returned.
  */
#define GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id)                                   \
  do                                                                             \
  {                                                                              \
    for (uint8_t index = 0; index < (uint8_t)HSP_ENGINE_INSTANCE_COUNT; index++) \
    {                                                                            \
      if (a_hsp_hw_if_ctx[index]->hdriver == (hhsp))                             \
      {                                                                          \
        (mw_id) = index;                                                         \
        break;                                                                   \
      }                                                                          \
    }                                                                            \
  } while(0);

/**
  * @}
  */

/* Private types -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/** @defgroup HSP_ENGINE_HW_IF_Private_Variables HSP_ENGINE_HW_IF Private Variables
  * @{
  */
hsp_hw_if_ctx_t *a_hsp_hw_if_ctx[HSP_ENGINE_INSTANCE_COUNT];
/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @defgroup HSP_ENGINE_HW_IF_Private_Functions HSP_ENGINE_HW_IF Private Functions
  * @{
  */
/* Overridden HAL Callbacks --------------------------------------------------*/
static void HSP_HW_IF_ErrorCallback(hal_hsp_handle_t *hhsp,
                                    uint32_t fw_error_code, uint32_t spe_error_inf);
#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT == 1U)
static void HSP_HW_IF_PROCLIST_EventsCallback(hal_hsp_handle_t *hhsp, uint32_t events_mask);
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT */
#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
static void HSP_HW_IF_STREAM_BufferEmptyCallback(hal_hsp_handle_t *hhsp, uint32_t buffers_mask);
static void HSP_HW_IF_STREAM_BufferFullCallback(hal_hsp_handle_t *hhsp, uint32_t buffers_mask);
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */
static void HSP_HW_IF_TCU_TaskStartedCallback(hal_hsp_handle_t *hhsp, uint32_t tcu_ids);
static void HSP_HW_IF_TCU_TaskEndedCallback(hal_hsp_handle_t *hhsp, uint32_t tcu_ids);

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
static void HSP_HW_IF_TSC_DMA_XferCpltCallback(hal_dma_handle_t *hdma);
static void HSP_HW_IF_TSC_DMA_ErrorCallback(hal_dma_handle_t *hdma);
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

static uint32_t HSP_HW_IF_Retrieve_TRGIN_HAL_Event_Source_Enum(uint32_t event_id, uint32_t trgin_id,
                                                               hal_hsp_event_source_t *enum_value);

#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
static hal_hsp_stream_buffer_t HSP_HW_IF_RetrieveSTREAMBufferFromEventID(uint32_t pl_id);
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup HSP_HW_IF_Exported_Functions
  * @{
  */
/**
  * @brief  Init the interface.
  * @param  p_if_ctx     Pointer to the interface context.
  * @param  hdriver      HSP Driver handle.
  * @param  p_user_data  Pointer to user data.
  * @param  mw_id     Id for Interface Context
  */
void HSP_HW_IF_Init(hsp_hw_if_ctx_t *p_if_ctx, void *hdriver, void *p_user_data, uint32_t mw_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  p_if_ctx->hdriver = hdriver;
  p_if_ctx->p_user_data = p_user_data;

  (void)HAL_HSP_RegisterErrorCallback(hhsp, HSP_HW_IF_ErrorCallback);
#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT == 1U)
  (void)HAL_HSP_RegisterFWEVT_ProcessingEventCallback(hhsp, HSP_HW_IF_PROCLIST_EventsCallback);
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT */
#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
  for (uint32_t i = 0U; i < 4U; i++)
  {
    p_if_ctx->a_user_stream_buffer[i].data_counter = 0U;
    p_if_ctx->a_user_stream_buffer[i].p_data = NULL;
  }

  (void)HAL_HSP_RegisterSTREAM_BufferEmptyCallback(hhsp, HSP_HW_IF_STREAM_BufferEmptyCallback);
  (void)HAL_HSP_RegisterSTREAM_BufferFullCallback(hhsp, HSP_HW_IF_STREAM_BufferFullCallback);
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

  (void)HAL_HSP_RegisterTCU_TaskStartedCallback(hhsp, HSP_HW_IF_TCU_TaskStartedCallback);
  (void)HAL_HSP_RegisterTCU_TaskEndedCallback(hhsp, HSP_HW_IF_TCU_TaskEndedCallback);

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
  p_if_ctx->p_tsc_complete_cb = NULL;
  p_if_ctx->p_tsc_error_cb = NULL;
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

  /* Link the hdriver to the MW Ctx */
  a_hsp_hw_if_ctx[mw_id] = p_if_ctx;
}

/**
  * @brief  Deinit the interface.
  * @param  p_if_ctx  Pointer to the interface context.
  */
void HSP_HW_IF_DeInit(hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  (void)HAL_HSP_RegisterErrorCallback(hhsp, HAL_HSP_ErrorCallback);
#if defined(USE_HSP_MODULES_PROCLIST) && (USE_HSP_MODULES_PROCLIST == 1U)
  (void)HAL_HSP_RegisterFWEVT_ProcessingEventCallback(hhsp, HAL_HSP_ProcessingEventCallback);
#endif /* USE_HSP_MODULES_PROCLIST */
#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
  (void)HAL_HSP_RegisterSTREAM_BufferEmptyCallback(hhsp, HAL_HSP_EVT_STREAM_BufferEmptyCallback);
  (void)HAL_HSP_RegisterSTREAM_BufferFullCallback(hhsp, HAL_HSP_EVT_STREAM_BufferFullCallback);
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

  (void)HAL_HSP_RegisterTCU_TaskStartedCallback(hhsp, HAL_HSP_EVT_TCU_TaskStartedCallback);
  (void)HAL_HSP_RegisterTCU_TaskEndedCallback(hhsp, HAL_HSP_EVT_TCU_TaskEndedCallback);

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
  (void)HAL_HSP_RegisterTSC_TimestampReadyCallback(hhsp, HAL_HSP_EVT_TSC_TimestampReadyCallback);
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

  p_if_ctx->p_user_data = NULL;
}

/**
  * @brief  Get the Direct Command Hardware Information.
  * @param  p_if_ctx          Pointer to the interface context.
  * @param  p_dcmd_id         Pointer to the direct command ID register pointer.
  * @param  p_dcmd_data_ptr   Pointer to the direct command data register pointer.
  * @param  p_dcmd_param_data Pointer to the direct command parameter register pointer.
  */
void HSP_HW_IF_GetDCMDHWInfo(hsp_hw_if_ctx_t *p_if_ctx,
                             volatile uint32_t **p_dcmd_id, volatile uint32_t **p_dcmd_data_ptr,
                             volatile uint32_t **p_dcmd_param_data)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_hw_info_t hsp_hwinfo;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  HSP_ASSERT_DBG_PARAM(p_dcmd_id != NULL);
  HSP_ASSERT_DBG_PARAM(p_dcmd_data_ptr != NULL);
  HSP_ASSERT_DBG_PARAM(p_dcmd_param_data != NULL);

  HAL_HSP_GetCapabilities(hhsp, &hsp_hwinfo);

  *p_dcmd_id = &(hhsp->Instance->DCMDIDR); /* hsp_hwinfo.dcmd_cmdid_ptr;*/
  *p_dcmd_data_ptr = &(hhsp->Instance->DCMDPTR0); /* hsp_hwinfo.dcmd_data_ptr;*/
  *p_dcmd_param_data = &(hhsp->Instance->PARAMR0); /* hsp_hwinfo.dcmd_param_ptr; */
}

/**
  * @brief  Load a Firmware OpCode & data respectively in CRAM & DRAM.
  * @param  p_if_ctx   Pointer to the interface context.
  * @param  p_fw_cram  Pointer to CRAM Firmware structure
  * @param  p_fw_dram  Pointer to DRAM Firmware structure
  * @retval HSP_IF_OK     Load complete successfully
  * @retval HSP_IF_ERROR  Load failed
  */
hsp_if_status_t HSP_HW_IF_LoadFW(hsp_hw_if_ctx_t *p_if_ctx, const void *p_fw_cram, const void *p_fw_dram)
{
  hal_hsp_handle_t *hhsp;
  hsp_fw_descriptor_t *p_cram;
  hsp_fw_descriptor_t *p_dram;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_fw_cram != NULL);
  HSP_ASSERT_DBG_PARAM(p_fw_dram != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);
  p_cram = (hsp_fw_descriptor_t *)p_fw_cram;
  p_dram = (hsp_fw_descriptor_t *)p_fw_dram;

  if (HAL_HSP_LoadFirmware(hhsp,
                           p_cram->p_binary, p_cram->size_byte,
                           p_dram->p_binary, p_dram->size_byte) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Load a Plugin in CRAM.
  * @param  hdriver    HSP Driver handle.
  * @param  p_bin      Pointer to the Plugin binary.
  * @param  size_byte  Size in byte of Plugin binary.
  * @retval HSP_IF_OK     Load complete successfully
  * @retval HSP_IF_ERROR  Load failed
  */
hsp_if_status_t HSP_HW_IF_LoadPlugin(void *hdriver, const uint8_t *p_bin, uint32_t size_byte)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);
  HSP_ASSERT_DBG_PARAM(p_bin != NULL);

  if (HAL_HSP_LoadPlugin((hal_hsp_handle_t *)(hdriver), p_bin, size_byte) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Boot the HSP.
  * @param  p_if_ctx          Pointer to the interface context.
  * @param  enableCycleCount  Enable cycle count on HSP side
  * @retval HSP_IF_OK     Boot complete successfully
  * @retval HSP_IF_ERROR  Boot failed
  */
hsp_if_status_t HSP_HW_IF_Boot(hsp_hw_if_ctx_t *p_if_ctx, uint32_t enableCycleCount)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_boot_config_t boot_cfg;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);
  boot_cfg.boot_cmd_id = HSP_CMD_FW_START;
  boot_cfg.boot_success_code = HSP_BSTAT_BOOTOK;
  boot_cfg.perf_mon = (hal_hsp_perf_monitor_state_t)enableCycleCount;
  boot_cfg.perf_counter_offset = HSP_DRAM_CC_ADDR;

  if (HAL_HSP_Boot(hhsp, &boot_cfg, HSP_BOOT_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

#if 0
  hal_hsp_fw_version_t rom_version;
  if (HAL_HSP_GetCROMVersion(&(h_hw_hsp_if[hsp_id].hhsp), &rom_version) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  if (rom_version.major != HSP_FW_DEF_ROM_VERSION_MAJOR)
  {
    return HSP_IF_ERROR;
  }

  if (rom_version.minor != HSP_FW_DEF_ROM_VERSION_MINOR)
  {
    return HSP_IF_ERROR;
  }

  hal_hsp_fw_version_t ram_version;
  if (HAL_HSP_GetCRAMVersion(&(h_hw_hsp_if[hsp_id].hhsp), &ram_version) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  if (ram_version.major != HSP_FW_DEF_RAM_VERSION_MAJOR)
  {
    return HSP_IF_ERROR;
  }

  if (ram_version.minor != HSP_FW_DEF_RAM_VERSION_MINOR)
  {
    return HSP_IF_ERROR;
  }
#endif /* if 0 */
  return HSP_IF_OK;
}

/* API to communicate with the HSP -------------------------------------------*/
/**
  * @brief Send a command with MsgBox Interface.
  * @param  hdriver     HSP Driver handle.
  * @param  command_id  Command ID.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SendCommand(void *hdriver, uint32_t command_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_MSGBOX_SendCommand(hhsp, command_id, HSP_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Write a parameter data for a Direct Command or a MsgBox.
  * @param  hdriver   HSP Driver handle.
  * @param  param_id  Parameter ID.
  * @param  value     Value to set.
  */
void HSP_HW_IF_WriteParameter(void *hdriver, uint32_t param_id, uint32_t value)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  (void) HAL_HSP_WriteParameter(hhsp, (hal_hsp_param_t)param_id, value);
}

/**
  * @brief Read the parameter data of a Direct Command or a MsgBox.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  param_id  Parameter ID.
  * @return Value of parameter.
  */
uint32_t HSP_HW_IF_ReadParameter(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t param_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  return HAL_HSP_ReadParameter(hhsp, (hal_hsp_param_t)param_id);
}

/**
  * @brief Clear the Firmware Error Code.
  * @param  hdriver   HSP Driver handle.
  * @return  Firmware Error Code.
  */
uint32_t HSP_HW_IF_ClearFWERR(void *hdriver)
{
  uint32_t tickstart;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  HAL_HSP_DIRECT_WriteCommand(hhsp, HSP_DIRECT_CMD_CLR_FWERR);

  /* Wait until the command is done */
  tickstart = HAL_GetTick();
  while (HAL_HSP_DIRECT_IsCommandReady(hhsp) != HAL_HSP_DIRECT_CMD_READY)
  {
    /* Check for the Timeout */
    if ((HAL_GetTick() - tickstart) > HSP_TIMEOUT_MS)
    {
      return 0U;
    }
  }

  return HAL_HSP_ReadParameter(hhsp, HAL_HSP_PARAM_0);
}

/* API to manage the SmartClocking -------------------------------------------*/
/**
  * @brief Enable SmartClocking capabilities of HSP blocks.
  * @param  hdriver   HSP Driver handle.
  * @param  clock_id  Clock ID
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_EnableSmartClocking(void *hdriver, uint32_t clock_id)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);
  uint32_t clock = HSP_HW_IF_GET_CLOCK(clock_id);
  if (clock == 0U)
  {
    return HSP_IF_ERROR;
  }

  if (HAL_HSP_SMARTCLOCKING_Enable(hhsp, clock) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }
  return HSP_IF_OK;
}

/**
  * @brief Disable SmartClocking capabilities of HSP blocks.
  * @param  hdriver   HSP Driver handle.
  * @param  clock_id  Clock ID
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_DisableSmartClocking(void *hdriver, uint32_t clock_id)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);
  uint32_t clock = HSP_HW_IF_GET_CLOCK(clock_id);
  if (clock == 0U)
  {
    return HSP_IF_ERROR;
  }

  if (HAL_HSP_SMARTCLOCKING_Disable(hhsp, clock) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }
  return HSP_IF_OK;
}

/**
  * @brief Return the SmartClocking status of a HSP block.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  clock_id  Clock ID
  * @retval 0U  SmartClocking disabled
  * @retval 1U  SmartClocking enabled
  */
uint32_t HSP_HW_IF_IsEnabledSmartClocking(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t clock_id)
{
  const hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (const hal_hsp_handle_t *)(p_if_ctx->hdriver);

  return (uint32_t)HAL_HSP_SMARTCLOCKING_IsEnabled(hhsp, clock_id);
}

/* API to manage OUTPUT ------------------------------------------------------*/
/**
  * @brief Configure the source of a TRGO output.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  trgo_id   TRGO output ID.
  * @param  source    Source value.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_OUTPUT_SetConfig(hsp_hw_if_ctx_t *p_if_ctx, uint32_t trgo_id, uint32_t source)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_OUTPUT_SetConfigTrigger(hhsp, (hal_hsp_output_trigger_t)trgo_id,
                                      (hal_hsp_output_trigger_source_t)source) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }
  return HSP_IF_OK;
}

/**
  * @brief Enable GPO & TRGO outputs.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_OUTPUT_Enable(hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_OUTPUT_Enable(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Disable GPO & TRGO outputs.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_OUTPUT_Disable(hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_OUTPUT_Disable(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Return the enabling status of HSP Outputs.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_ACTIVATION_DISABLED  HSP Outputs are disabled
  * @retval HSP_IF_ACTIVATION_ENABLED   HSP Outputs are enabled
  */
hsp_if_activation_status_t  HSP_HW_IF_OUTPUT_IsEnabled(const hsp_hw_if_ctx_t *p_if_ctx)
{
  const hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_OUTPUT_IsEnabled(hhsp) == HAL_HSP_OUTPUT_DISABLED)
  {
    return HSP_IF_ACTIVATION_DISABLED;
  }
  return HSP_IF_ACTIVATION_ENABLED;
}

/* API to manage Processing List ---------------------------------------------*/
/**
  * @brief  Start the record of a Processing List.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  pl_id     Processing List ID
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_StartRecord(hsp_hw_if_ctx_t *p_if_ctx, uint32_t pl_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_TASK_Run(hhsp, HAL_HSP_TASK_SUPERVISOR, HSP_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  HAL_HSP_WriteParameter(hhsp, HAL_HSP_PARAM_0, pl_id);

  if (HAL_HSP_MSGBOX_SendCommand(hhsp, HSP_CMD_PRO_CFG_START, HSP_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }
  return HSP_IF_OK;
}

/**
  * @brief  Stop the record of the Processing List.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_StopRecord(hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_MSGBOX_SendCommand(hhsp, HSP_CMD_PRO_CFG_END, HSP_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Reset all Processing List.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK success
  *         HSP_IF_ERROR failure
  */
hsp_if_status_t HSP_HW_IF_SEQ_ResetPL(const hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_TASK_Run(hhsp, HAL_HSP_TASK_SUPERVISOR, HSP_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  HAL_HSP_WriteParameter(hhsp, HAL_HSP_PARAM_1, ENABLE_HSP_PERFORMANCE_MONITOR);

  if (HAL_HSP_MSGBOX_SendCommand(hhsp, HSP_CMD_PL_RESET, HSP_TIMEOUT_MS) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Execute a Task/Processing list with the lowest priority.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  task_id   Task Identifier
  * @param  timeout_ms  Timeout in millisecond
  * @retval HSP_IF_OK success
  *         HSP_IF_ERROR failure
  */
hsp_if_status_t HSP_HW_IF_SEQ_RunTask(void *hdriver, uint32_t task_id, uint32_t timeout_ms)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_TASK_Run(hhsp, (hal_hsp_task_t)task_id, timeout_ms) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT == 1)
/**
  * @brief  Enable all Processing List ITs.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK success
  *         HSP_IF_ERROR failure
  */
hsp_if_status_t HSP_HW_IF_SEQ_EnableProclistNotificationIT(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t interrupts)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_PROCLIST_EnableIT(hhsp, interrupts) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Disable all Processing List ITs.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK success
  *         HSP_IF_ERROR failure
  */
hsp_if_status_t HSP_HW_IF_SEQ_DisableProclistNotificationIT(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t interrupts)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_PROCLIST_DisableIT(hhsp, interrupts) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT */

/**
  * @brief  Poll for Processing List notifications.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK success
  * @retval HSP_IF_ERROR failure
  */
hsp_if_status_t HSP_HW_IF_SEQ_PollForProclistNotification(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t pfct_events,
                                                          uint32_t timeout_ms)
{
  hal_hsp_handle_t *hhsp;
  uint32_t pfct_events_status;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  pfct_events_status = 0U;
  if (HAL_HSP_PROCLIST_PollForNotification(hhsp, HAL_HSP_POLLING_FOR_ALL_EVENT, pfct_events, timeout_ms,
                                           &pfct_events_status) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/* API to manage Trigger & Event configuration -------------------------------*/
#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
/**
  * @brief Configure an event with a STREAM Buffer as source.
  * @param  hdriver           HSP Driver handle.
  * @param  event_id          Event identifier in range [1..22].
  * @param  stream_buffer_id  STREAM Buffer Identifier.
  * @param  direction         STREAM Buffer Direction (0:RX, 1:TX)
  * @param  buffer_sync       Synchronization with the adjacent STREAM Buffer
  * @param  tcu_sync          Task Comparator Synchronization
  * @note  The enable of STREAM is not perform at the end of the configuration otherwise it will be impossible
  *        to configure the next Stream Buffer.
  *        The application must do it after all STREAM Buffer configurations.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_SetConfig_StreamBuffer(void *hdriver, uint32_t event_id,
                                                           uint32_t stream_buffer_id,
                                                           uint32_t direction, uint32_t buffer_sync,
                                                           uint32_t tcu_sync)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_stream_buffer_config_t stream_cfg;
  hal_hsp_prc_task_config_t evt_cfg;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);
  HSP_ASSERT_DBG_PARAM(IS_HSP_HW_IF_PRC_EVENT_ID(event_id));

  hhsp = (hal_hsp_handle_t *)(hdriver);

  /* Config the stream */
  stream_cfg.direction = (hal_hsp_stream_buffer_direction_t)direction;

  if (buffer_sync == 0U)
  {
    stream_cfg.sync_state = HAL_HSP_STREAM_BUFFER_SYNC_DISABLE;
  }
  else
  {
    stream_cfg.sync_state = HAL_HSP_STREAM_BUFFER_SYNC_ENABLE;
  }

  if (HAL_HSP_STREAM_SetConfig(hhsp, HSP_HW_IF_RetrieveSTREAMBufferFromEventID(event_id), &stream_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  /* Configure the Event */
  evt_cfg.source = HAL_HSP_EVENT_SOURCE_GET_ENUM_FOR_STREAM(event_id);
  if (evt_cfg.source == HAL_HSP_EVENT_RESERVED)
  {
    return HSP_IF_ERROR;
  }

  if (tcu_sync == HSP_HW_IF_SEQ_EVENT_SYNC_DISABLED)
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_DISABLE;
    evt_cfg.sync.tcu = HAL_HSP_TASK_COMPARATOR_0;
  }
  else
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_ENABLE;
    evt_cfg.sync.tcu = (hal_hsp_task_comparator_t)tcu_sync;
  }

  if (HAL_HSP_EVENT_SetConfig(hhsp, &evt_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Enable the Integer To Float conversion for all STREAM Buffers.
  * @param  hdriver   HSP Driver handle.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_STREAM_EnableIntToFloat(void *hdriver)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_STREAM_EnableIntToFloat(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Disable the Integer To Float conversion for all STREAM Buffers.
  * @param  hdriver   HSP Driver handle.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_STREAM_DisableIntToFloat(void *hdriver)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_STREAM_DisableIntToFloat(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Enable all STREAM Buffers.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_STREAM_Enable(hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  /* Build STREAM Buffer IT to enable */
  uint32_t evt_its = 0U;
  uint32_t err_its = 0U;
  for (uint32_t i = 0U; i < 4U; i++)
  {
    hsp_hw_if_buffer_t *p_if_buffer = &(p_if_ctx->a_user_stream_buffer[i]);
    if (p_if_buffer->data_counter > 0U)
    {
      evt_its |= (HAL_HSP_IT_EVT_STREAM0_READY << i);
      err_its |= (HAL_HSP_IT_ERR_STREAM0_OVR << i);
    }
  }

  if (HAL_HSP_STREAM_Start(hhsp, evt_its, err_its) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Disable all STREAM Buffers.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_STREAM_Disable(hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_STREAM_Stop(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Get a STREAM Buffer address.
  * @param  hdriver  Pointer to a driver.
  * @param  stream_buffer_id  Stream buffer id.
  * @return Buffer address.
  */
volatile uint32_t *HSP_HW_IF_SEQ_STREAM_GetBufferAddress(void *hdriver, uint32_t stream_buffer_id)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  return HAL_HSP_STREAM_GetBufferAddress(hhsp, (hal_hsp_stream_buffer_t)stream_buffer_id);
}

/**
  * @brief  Retrieve the STREAM Buffer address from Processing List identifier.
  * @param  hdriver  Pointer to a driver.
  * @param  pl_id  Processing List identifier.
  * @return Buffer address.
  */
volatile uint32_t *HSP_HW_IF_SEQ_STREAM_GetBufferAddressFromPLID(void *hdriver, uint32_t pl_id)
{
  hal_hsp_stream_buffer_t stream_buffer_id;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);
  HSP_ASSERT_DBG_PARAM(IS_HSP_HW_IF_PRC_EVENT_ID(pl_id));

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (!IS_HSP_HW_IF_PRC_EVENT_ID(pl_id))
  {
    return NULL;
  }

  /* The processing list identifier must has the same value of PRC Event identifier attached to the STREAM Buffer */
  stream_buffer_id = HSP_HW_IF_RetrieveSTREAMBufferFromEventID(pl_id);

  return HAL_HSP_STREAM_GetBufferAddress(hhsp, stream_buffer_id);
}

/**
  * @brief  Start the write/read of data to/from a STREAM Buffer in IT mode.
  *         The Write or Read is depend of the Stream Buffer Direction.
  * @param  p_if_ctx           Pointer to the interface context.
  * @param  stream_buffer_id  Stream buffer id.
  * @param  p_buffer          Data buffer.
  * @param  buffer_size       Number of data.
  */
hsp_if_status_t HSP_HW_IF_SEQ_STREAM_Buffer_Start(hsp_hw_if_ctx_t *p_if_ctx, uint32_t stream_buffer_id,
                                                  const int32_t *p_buffer,
                                                  uint32_t buffer_size)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_buffer != NULL);

  /* Store the data buffer in the Interface Context */
  hsp_hw_if_buffer_t *p_if_buffer = &(p_if_ctx->a_user_stream_buffer[stream_buffer_id]);
  p_if_buffer->p_data = (uint32_t *)p_buffer;
  p_if_buffer->data_counter = buffer_size;

  return HSP_IF_OK;
}

#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

/**
  * @brief Configure an event with a TRGIN trigger as source.
  * @param  p_if_ctx        Pointer to the interface context.
  * @param  event_id        Event ID.
  * @param  trigger_source  TRGIN Source
  * @param  polarity        Rising or Falling edge
  * @param  event_sync      Enable Synchronisation with End Of Task.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_SetConfig_Trigger(hsp_hw_if_ctx_t *p_if_ctx, uint32_t event_id,
                                                      uint32_t trigger_source, uint32_t polarity,
                                                      uint32_t event_sync)
{
  hal_hsp_handle_t *hhsp;
  uint32_t trgin_instances;
  uint32_t evt_trgins_msk;
  hal_hsp_prc_task_config_t evt_cfg;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(IS_HSP_HW_IF_PRC_EVENT_ID(event_id));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  /* Get the TRGIN used status */
  trgin_instances = p_if_ctx->trgin_instances;

  evt_trgins_msk = HSP_EVENT_GET_TRGINS_MASK(event_id);

  /* Check if one is available */
  uint32_t trgin_available = (evt_trgins_msk & ~trgin_instances);
  if (trgin_available == 0U)
  {
    return HSP_IF_ERROR;
  }

  /* Find the first TRGIN available */
  trgin_available = POSITION_FIRST_ZERO(~trgin_available);

  /* Book the TRGIN instance*/
  p_if_ctx->trgin_instances = (trgin_instances | (1UL << trgin_available));

  /* Get the HAL HSP TRGIN define value */
  uint32_t hal_trgin_id = GET_HAL_HSP_TRGIN_ID(trgin_available);

  /* Config the TRGINx */
  hal_hsp_trgin_config_t trgin_cfg;
  trgin_cfg.polarity = (hal_hsp_trgin_polarity_t)polarity;
  trgin_cfg.source = (hal_hsp_trgin_source_t)trigger_source;

  if (HAL_HSP_TRGIN_SetConfig(hhsp, hal_trgin_id, &trgin_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  /* Configure the Event */
  if (HSP_HW_IF_Retrieve_TRGIN_HAL_Event_Source_Enum(event_id, trgin_available, &evt_cfg.source) != 0U)
  {
    return HSP_IF_ERROR;
  }

  if (event_sync == HSP_HW_IF_SEQ_EVENT_SYNC_DISABLED)
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_DISABLE;
    evt_cfg.sync.tcu = HAL_HSP_TASK_COMPARATOR_0;
  }
  else
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_ENABLE;
    evt_cfg.sync.tcu = (hal_hsp_task_comparator_t)event_sync;
  }

  if (HAL_HSP_EVENT_SetConfig(hhsp, &evt_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  /* Enable the TRGINx instance */
  if (HAL_HSP_TRGIN_Enable(hhsp, hal_trgin_id) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Configure an event with the CSEG interface as source.
  * @param  hdriver   HSP Driver handle.
  * @param  event_id  Event ID.
  * @param  tcu_sync  Task Comparator Synchronization
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_SetConfig_CSEG(void *hdriver, uint32_t event_id, uint32_t tcu_sync)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_prc_task_config_t evt_cfg;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  evt_cfg.source = HAL_HSP_EVENT_SOURCE_GET_ENUM_FOR_CSEG(event_id);

  if (tcu_sync == HSP_HW_IF_SEQ_EVENT_SYNC_DISABLED)
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_DISABLE;
    evt_cfg.sync.tcu = HAL_HSP_TASK_COMPARATOR_0;
  }
  else
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_ENABLE;
    evt_cfg.sync.tcu = (hal_hsp_task_comparator_t)tcu_sync;
  }

  if (HAL_HSP_EVENT_SetConfig(hhsp, &evt_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Configure an event with the HSEG interface as source.
  * @param  hdriver   HSP Driver handle.
  * @param  event_id  Event ID.
  * @param  tcu_sync  Task Comparator Synchronization
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_SetConfig_SPE(void *hdriver, uint32_t event_id, uint32_t tcu_sync)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_prc_task_config_t evt_cfg;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  evt_cfg.source = HAL_HSP_EVENT_SOURCE_GET_ENUM_FOR_HSEG(event_id);

  if (tcu_sync == HSP_HW_IF_SEQ_EVENT_SYNC_DISABLED)
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_DISABLE;
    evt_cfg.sync.tcu = HAL_HSP_TASK_COMPARATOR_0;
  }
  else
  {
    evt_cfg.sync.state = HAL_HSP_EVENT_SYNC_ENABLE;
    evt_cfg.sync.tcu = (hal_hsp_task_comparator_t)tcu_sync;
  }

  if (HAL_HSP_EVENT_SetConfig(hhsp, &evt_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Enable HSP events attached to Processing Lists.
  * @param  hdriver   HSP Driver handle.
  * @param  events_mask  Mask of Events to enable.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_Enable(void *hdriver, uint32_t events_mask)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_EVENT_Enable(hhsp, events_mask) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Disable HSP events attached to Processing Lists.
  * @param  hdriver   HSP Driver handle.
  * @param  events_mask  Mask of Events to disable.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_Disable(void *hdriver, uint32_t events_mask)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_EVENT_Disable(hhsp, events_mask) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Get the enabling status of HSP events.
  * @param  hdriver   HSP Driver handle.
  * @return Mask of enabled HSP Events
  */
uint32_t HSP_HW_IF_SEQ_EVENT_GetStatus(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  return HAL_HSP_EVENT_GetStatus(hhsp);
}

/**
  * @brief Request execution of Processing Lists attached to CSEG interface.
  * @param  hdriver   HSP Driver handle.
  * @param  events_mask  Mask of Events to trig.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_Trig_CSEG(void *hdriver, uint32_t events_mask)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_EVENT_RequestSWTrigger(hhsp, events_mask) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Poll until the Request execution is taken into account.
  * @param  hdriver   HSP Driver handle.
  * @param  events_mask  Mask of Events to poll.
  * @param  timeout_ms   Timeout in millisecond
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_SEQ_EVENT_PollForPending(void *hdriver, uint32_t events_mask, uint32_t timeout_ms)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);
  uint32_t event_status = 0U;

  if (HAL_HSP_EVENT_PollForPending(hhsp, HAL_HSP_POLLING_FOR_ALL_EVENT,
                                   events_mask, timeout_ms, &event_status) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/* API to BRAM Access control ------------------------------------------------*/
hsp_if_status_t HSP_HW_IF_BRAM_EnableConflictAccessCounter(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_BRAM_EnableConflictAccessCounter(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

hsp_if_status_t HSP_HW_IF_BRAM_DisableConflictAccessCounter(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_BRAM_DisableConflictAccessCounter(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

uint32_t HSP_HW_IF_BRAM_GetConflictAccessCounter(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  return HAL_HSP_BRAM_GetConflictAccessCounter(hhsp);
}

hsp_if_status_t HSP_HW_IF_BRAM_SetBandwidthArbitration(void *hdriver, uint32_t latency)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_bram_latency_t hal_latency;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  switch (latency)
  {
    case 0 :
      hal_latency = HAL_HSP_BRAM_ARBITRATION_LATENCY_16_CYCLES;
      break;
    case 1 :
      hal_latency = HAL_HSP_BRAM_ARBITRATION_LATENCY_8_CYCLES;
      break;
    case 2 :
      hal_latency = HAL_HSP_BRAM_ARBITRATION_LATENCY_4_CYCLES;
      break;
    default:
      return HSP_IF_ERROR;
  }

  if (HAL_HSP_BRAM_SetBandwidthArbitration(hhsp, hal_latency) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

uint32_t HSP_HW_IF_BRAM_GetBandwidthArbitration(void *hdriver)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_bram_latency_t hal_value;
  uint32_t mw_hsp_latency;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  hal_value = HAL_HSP_BRAM_GetBandwidthArbitration(hhsp);
  switch (hal_value)
  {
    case HAL_HSP_BRAM_ARBITRATION_LATENCY_16_CYCLES:
      mw_hsp_latency = 0U;
      break;
    case HAL_HSP_BRAM_ARBITRATION_LATENCY_8_CYCLES:
      mw_hsp_latency = 1U;
      break;
    case HAL_HSP_BRAM_ARBITRATION_LATENCY_4_CYCLES:
      mw_hsp_latency = 2U;
      break;
    default:
      return 0U;
  }

  return mw_hsp_latency;
}

/* API for secure Access -----------------------------------------------------*/
hsp_if_status_t HSP_HW_IF_Lock(const hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_Lock(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

#if defined(USE_HSP_MODULES_PROCLIST) && (USE_HSP_MODULES_PROCLIST == 1U)
hsp_if_status_t HSP_HW_IF_SEQ_EnableProclistEventsIT(void *hdriver, uint32_t interrupts)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_PROCLIST_EnableIT(hhsp, interrupts) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

hsp_if_status_t HSP_HW_IF_SEQ_DisableProclistEventsIT(void *hdriver, uint32_t interrupts)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_PROCLIST_DisableIT(hhsp, interrupts) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}
#endif /* USE_HSP_MODULES_PROCLIST */

/* API to manage Task Comparator Unit ----------------------------------------*/

/**
  * @brief Configure and start a Task Comparator.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  tcu_id    ID of the Task Comparator Unit.
  * @param  task_id   Task ID to monitor.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_StartTaskComparator(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t tcu_id, uint32_t task_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM((p_if_ctx != NULL));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_TCU_StartComparator(hhsp, (hal_hsp_task_comparator_t)tcu_id,
                                  (hal_hsp_task_t)task_id, HAL_HSP_IT_NONE) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Configure and start a Task Comparator in IT mode.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  tcu_id    ID of the Task Comparator Unit.
  * @param  task_id   Task ID to monitor.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_StartTaskComparator_IT(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t tcu_id, uint32_t task_id)
{
  hal_hsp_handle_t *hhsp;
  uint32_t interrupts;

  HSP_ASSERT_DBG_PARAM((p_if_ctx != NULL));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  interrupts = (HAL_HSP_IT_EVT_TCU0_ALL << tcu_id);

  if (HAL_HSP_TCU_StartComparator(hhsp, (hal_hsp_task_comparator_t)tcu_id,
                                  (hal_hsp_task_t)task_id, interrupts) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Stop a Task Comparator.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  tcu_id    ID of the Task Comparator Unit.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_StopTaskComparator(const hsp_hw_if_ctx_t *p_if_ctx, uint32_t tcu_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM((p_if_ctx != NULL));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_TCU_StopComparator(hhsp, (hal_hsp_task_comparator_t)tcu_id) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/* API for TimeStamp Capture -------------------------------------------------*/
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
/**
  * @brief Configure the TimeStamp Capture.
  * @param  p_if_ctx    Pointer to the interface context.
  * @param  prescaler  Timestamp counter prescaler
  * @param  task_id    Task ID to monitor
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_TSC_SetConfig(const hsp_hw_if_ctx_t *p_if_ctx,
                                        uint32_t prescaler, uint32_t task_id)
{
  hal_hsp_handle_t *hhsp;
  hal_hsp_tsc_config_t tsc_cfg;

  HSP_ASSERT_DBG_PARAM((p_if_ctx != NULL));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (prescaler == 0U)
  {
    tsc_cfg.prescaler = HAL_HSP_TSC_PRESCALER_BYPASSED;
    tsc_cfg.counter = HAL_HSP_TSC_FREE_COUNTER_DISABLE;
  }
  else
  {
    tsc_cfg.prescaler = (hal_hsp_tsc_prescaler_t)prescaler;
    tsc_cfg.counter = HAL_HSP_TSC_FREE_COUNTER_ENABLE;
  }

  if (task_id < (uint32_t)HAL_HSP_TASK_SUPERVISOR)
  {
    tsc_cfg.filter = HAL_HSP_TSC_TASK_FILTER_TSKCMP0;

    if (HAL_HSP_TCU_StartComparator(hhsp, HAL_HSP_TASK_COMPARATOR_0,
                                    (hal_hsp_task_t)task_id, HAL_HSP_IT_NONE) != HAL_OK)
    {
      return HSP_IF_ERROR;
    }
  }
  else
  {
    tsc_cfg.filter = HAL_HSP_TSC_TASK_FILTER_NONE;
  }

  if (HAL_HSP_TSC_SetConfig(hhsp, &tsc_cfg) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Start the TimeStamp Capture.
  * @param  p_if_ctx  Pointer to the interface context.
  * @param  mode      Mode of capture
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_TSC_Start(hsp_hw_if_ctx_t *p_if_ctx, uint32_t mode)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM((p_if_ctx != NULL));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  p_if_ctx->tsc_buffer.p_data = NULL;
  p_if_ctx->tsc_buffer.data_counter = 0U;

  if (HAL_HSP_TSC_Enable(hhsp, (HAL_HSP_TSC_Capture_ModeTypeDef)mode) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Stop the TimeStamp Capture.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_TSC_Stop(const hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM((p_if_ctx != NULL));

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_TSC_Disable(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  if (HAL_HSP_TCU_StopComparator(hhsp, HAL_HSP_TASK_COMPARATOR_0) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief  Get the address of the TimeStamp Capture buffer.
  * @param  p_if_ctx  Pointer to the interface context.
  * @retval Pointer to the TimeStamp Capture buffer
  */
volatile const uint32_t *HSP_HW_IF_TSC_GetBufferAddress(const hsp_hw_if_ctx_t *p_if_ctx)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  return &(((HSP_TypeDef *)(hhsp->Instance))->CAPDR); /* HAL_HSP_TSC_GetBufferAddress(hhsp);*/
}

#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

/**
  * @brief Retrieve the HSP Firmware Error Code.
  * @param  hdriver  Pointer to a HSP handle.
  * @return FW Error Code
  */
uint32_t HSP_HW_IF_GetFirmwareError(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  return HAL_HSP_GetFirmwareError(hhsp);
}

/**
  * @brief Wait semaphore and release semaphore.
  * @param  hdriver  Pointer to a HSP handle.
  * @retval HSP_IF_OK     Action complete successfully
  */
hsp_if_status_t HSP_HW_IF_WaitAndReleaseSemaphore(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  /* Wait direct command done */
  while (HAL_HSP_MSGBOX_IsMsgAvailable(hhsp) == HAL_HSP_MSGBOX_SEMAPHORE_NO_MSG);

  /* Clear Semahore */
  HAL_HSP_MSGBOX_ReleaseSemaphore(hhsp);

  return HSP_IF_OK;
}

/**
  * @brief Wait semaphore and release semaphore.
  * @param  hdriver  Pointer to a HSP handle.
  * @retval HSP_IF_OK     Action complete successfully
  */
hsp_if_status_t HSP_HW_IF_WaitSemaphore(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  /* Wait direct command done */
  while (HAL_HSP_MSGBOX_IsMsgAvailable(hhsp) == HAL_HSP_MSGBOX_SEMAPHORE_NO_MSG);

  return HSP_IF_OK;
}

/**
  * @brief Release Semaphore.
  * @param  hdriver  Pointer to a HSP handle.
  */
void HSP_HW_IF_ReleaseSemaphore(void *hdriver)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  /* Clear Semaphore */
  HAL_HSP_MSGBOX_ReleaseSemaphore(hhsp);
}

/* API for CNN ---------------------------------------------------------------*/
/**
  * @brief Prepare the HSP to execute the CNN.
  *   The function disables all HSP Event & ITs to avoid any interruption during the CNN processing.
  * @param  hdriver  Pointer to a HSP handle.
  * @param  cmd_id   CNN Command ID.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_CNN_Begin(void *hdriver, uint32_t cmd_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  /* Send the CNN Direct Command */
  (void) HAL_HSP_DIRECT_WriteCommand(hhsp, cmd_id);

  if (HAL_HSP_CNN_EnterSafeMode(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/**
  * @brief Run the computing of a CNN.
  * @param  hdriver     Pointer to a HSP handle.
  * @param  cnn_cmd_id  CNN Command ID.
  * @retval HSP_IF_OK   Action complete successfully
  */
hsp_if_status_t HSP_HW_IF_CNN_StartOfProcess(void *hdriver, uint32_t cnn_cmd_id)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  (void)HAL_HSP_CNN_Run(hhsp, cnn_cmd_id);

  return HSP_IF_OK;
}

/**
  * @brief Wait End of CNN .
  * @param  hdriver  Pointer to a HSP handle.
  * @retval HSP_IF_OK     Action complete successfully
  */
hsp_if_status_t HSP_HW_IF_CNN_WaitEndOfProcess(void *hdriver)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hhsp = (hal_hsp_handle_t *)(hdriver);

  /* Wait direct command done */
  while (HAL_HSP_MSGBOX_IsMsgAvailable(hhsp) == HAL_HSP_MSGBOX_SEMAPHORE_NO_MSG);

  /* Clear Semahore */
  HAL_HSP_MSGBOX_ReleaseSemaphore(hhsp);

  return HSP_IF_OK;
}

/**
  * @brief End the process of a CNN.
  * @param  hdriver  Pointer to a HSP handle.
  * @retval HSP_IF_OK     Action complete successfully
  * @retval HSP_IF_ERROR  Action failed
  */
hsp_if_status_t HSP_HW_IF_CNN_End(void *hdriver)
{
  HSP_ASSERT_DBG_PARAM(hdriver != NULL);

  hal_hsp_handle_t *hhsp = (hal_hsp_handle_t *)(hdriver);

  if (HAL_HSP_CNN_ExitSafeMode(hhsp) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}

/* API for BREAK -------------------------------------------------------------*/
hsp_if_status_t HSP_HW_IF_BREAK_SetMultiOutput(hsp_hw_if_ctx_t *p_if_ctx,
                                               const uint32_t *p_config_array, uint32_t config_array_size)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_config_array != NULL);
  HSP_ASSERT_DBG_PARAM(config_array_size > 0U);

  return HSP_IF_ERROR;
}

hsp_if_status_t HSP_HW_IF_BREAK_SetDebugEvents(hsp_hw_if_ctx_t *p_if_ctx, uint32_t debug_events)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  return HSP_IF_ERROR;
}

hsp_if_status_t HSP_HW_IF_BREAK_ResumeDebugEvents(hsp_hw_if_ctx_t *p_if_ctx)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  return HSP_IF_ERROR;
}

/* API for STI ---------------------------------------------------------------*/
#if defined(USE_HSP_STI_AP_PORT) && (USE_HSP_STI_AP_PORT == 1)
hsp_if_status_t HSP_HW_IF_STI_SetPortAddress(hsp_hw_if_ctx_t *p_if_ctx, uint32_t sti_port_id, uint32_t block_address)
{
  hal_hsp_handle_t *hhsp;

  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  hhsp = (hal_hsp_handle_t *)(p_if_ctx->hdriver);

  if (HAL_HSP_STI_SetPortAddress(hhsp, (hal_hsp_sti_ap_port_t)sti_port_id, block_address) != HAL_OK)
  {
    return HSP_IF_ERROR;
  }

  return HSP_IF_OK;
}
#endif /* USE_HSP_STI_AP_PORT */

/* API for DMA ---------------------------------------------------------------*/
hsp_if_status_t HSP_HW_IF_DMA_Start(void *hdma, uint32_t src_addr, uint32_t dest_addr, uint32_t data_size)
{
  HSP_ASSERT_DBG_PARAM(hdma != NULL);
  UNUSED(src_addr);
  UNUSED(dest_addr);
  UNUSED(data_size);

  return HSP_IF_ERROR;
}

/* API Register MW Callbacks ------------------------------------------------ */
/**
  * @brief  Register a User HSP callback for any Error Event.
  * @param  p_if_ctx    Pointer to the interface context.
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterErrorCallback(hsp_hw_if_ctx_t *p_if_ctx, p_hsp_engine_error_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_error_cb = p_callback;

  return HSP_IF_OK;
}

#if defined(USE_HSP_MODULES_PROCLIST) && (USE_HSP_MODULES_PROCLIST == 1U)
/**
  * @brief  Register a User HSP callback for any Processing List Event.
  * @param  p_if_ctx    Pointer to the interface context.
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterProcListEventsCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                         p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->ProcListEventsCallback = p_callback;

  return HSP_IF_OK;
}
#endif /* USE_HSP_MODULES_PROCLIST */

#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
/**
  * @brief  Register a User HSP callback for any Stream Buffer Write Complete Event.
  * @param  p_if_ctx    Pointer to the interface context.
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterStreamBufferWriteCpltCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                                p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_stream_buffer_write_cplt_cb = p_callback;

  return HSP_IF_OK;
}

/**
  * @brief  Register a User HSP callback for any Stream Buffer Read Complete Event.
  * @param  p_if_ctx    Pointer to the interface context
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterStreamBufferReadCpltCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                               p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_stream_buffer_read_cplt_cb = p_callback;

  return HSP_IF_OK;
}
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

/**
  * @brief  Register a User HSP callback for Task Comparator Started IT.
  * @param  p_if_ctx    Pointer to the interface context
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterTCU_TaskStartedCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                          p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_tcu_task_started_cb = p_callback;

  return HSP_IF_OK;
}

/**
  * @brief  Register a User HSP callback for Task Comparator Ended IT.
  * @param  p_if_ctx    Pointer to the interface context
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterTCU_TaskEndedCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                        p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_tcu_task_ended_cb = p_callback;

  return HSP_IF_OK;
}

#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT == 1U)
/**
  * @brief  Register a User HSP callback for Processing List Notification by interrupt.
  * @param  p_if_ctx    Pointer to the interface context
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterProcessingEventCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                          p_hsp_engine_one_param_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_proclist_event_cb = p_callback;

  return HSP_IF_OK;
}
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT */

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
/**
  * @brief Check if a User HSP callback for Timestamp Capture Complete is registered.
  * @param  p_if_ctx    Pointer to the interface context
  * @retval HSP_IF_ERROR  No callback registered
  * @retval HSP_IF_OK     Callback registered
  */
hsp_if_status_t HSP_HW_IF_TSC_IsCompleteCallback(hsp_hw_if_ctx_t *p_if_ctx)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  return (p_if_ctx->p_tsc_complete_cb == NULL) ? HSP_IF_ERROR : HSP_IF_OK;
}

/**
  * @brief Check if a User HSP callback for Timestamp Capture Error is registered.
  * @param  p_if_ctx    Pointer to the interface context
  * @retval HSP_IF_ERROR  No callback registered
  * @retval HSP_IF_OK     Callback registered
  */
hsp_if_status_t HSP_HW_IF_TSC_IsErrorCallback(hsp_hw_if_ctx_t *p_if_ctx)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);

  return (p_if_ctx->p_tsc_error_cb == NULL) ? HSP_IF_ERROR : HSP_IF_OK;
}

/**
  * @brief  Register a User HSP callback to inform the Timestamp Capture is completed.
  * @param  p_if_ctx    Pointer to the interface context
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterTSC_CompleteCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                       p_hsp_engine_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_tsc_complete_cb = p_callback;

  return HSP_IF_OK;
}

/**
  * @brief  Register a User HSP callback to inform an error on the Timestamp Capture service.
  * @param  p_if_ctx    Pointer to the interface context
  * @param  p_callback  Pointer to the callback function.
  * @retval HSP_IF_OK   Registering completed successfully.
  */
hsp_if_status_t HSP_HW_IF_RegisterTSC_ErrorCallback(hsp_hw_if_ctx_t *p_if_ctx,
                                                    p_hsp_engine_cb_t p_callback)
{
  HSP_ASSERT_DBG_PARAM(p_if_ctx != NULL);
  HSP_ASSERT_DBG_PARAM(p_callback != NULL);

  p_if_ctx->p_tsc_error_cb = p_callback;

  return HSP_IF_OK;
}
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @addtogroup HSP_ENGINE_HW_IF_Private_Functions
  * @{
  */
/**
  * @brief  Error callback.
  * @param  hhsp          Pointer to a @ref hal_hsp_handle_t.
  * @param  fw_error_code  FW Error Code value.
  * @param  spe_error_inf  SPE Error information value.
  */
static void HSP_HW_IF_ErrorCallback(hal_hsp_handle_t *hhsp, uint32_t fw_error_code, uint32_t spe_error_inf)
{
  uint32_t mw_id = 0U;
  GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id);

  a_hsp_hw_if_ctx[mw_id]->p_error_cb(a_hsp_hw_if_ctx[mw_id], 0U, fw_error_code, spe_error_inf);
}

#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT == 1U)
/**
  * @brief  Processing List Events callback.
  * @param  hhsp         Pointer to a @ref hal_hsp_handle_t.
  * @param  events_mask  Mask of Processing list events.
  */
static void HSP_HW_IF_PROCLIST_EventsCallback(hal_hsp_handle_t *hhsp, uint32_t events_mask)
{
  uint32_t mw_id = 0U;
  GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id);

  a_hsp_hw_if_ctx[mw_id]->p_proclist_event_cb(a_hsp_hw_if_ctx[mw_id], events_mask);
}
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT */

#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
/**
  * @brief  Stream Buffer Empty callback.
  * @param  hhsp          Pointer to a @ref hal_hsp_handle_t.
  * @param  buffers_mask  Mask of Empty STREAM Buffers.
  */
static void HSP_HW_IF_STREAM_BufferEmptyCallback(hal_hsp_handle_t *hhsp, uint32_t buffers_mask)
{
  uint32_t buffer_cplt = 0U;
  uint32_t mw_id = 0U;
  GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id);

  for (uint8_t id = 0U; id < 4U; id++)
  {
    if ((buffers_mask & (1UL << id)) != 0U)
    {
      /* The STREAM Buffer <id> is empty */
      hsp_hw_if_buffer_t *p_buffer = (hsp_hw_if_buffer_t *) & (a_hsp_hw_if_ctx[mw_id]->a_user_stream_buffer[id]);
      HAL_HSP_STREAM_WriteBufferData(hhsp, (hal_hsp_stream_buffer_t) id, *(p_buffer->p_data));

      p_buffer->p_data++;
      p_buffer->data_counter--;
      if (p_buffer->data_counter == 0U)
      {
        p_buffer->p_data = NULL;
        buffer_cplt |= (1UL << id);
      }
      else
      {
        /* RE enable the IT which are automatically disabled by the HAL IRQ Handler */
        HAL_HSP_STREAM_Start(hhsp, HAL_HSP_IT_EVT_STREAM0_READY << id, HAL_HSP_IT_ERR_STREAM0_OVR << id);
      }
    }
  }

  if (buffer_cplt != 0U)
  {
    a_hsp_hw_if_ctx[mw_id]->p_stream_buffer_write_cplt_cb(a_hsp_hw_if_ctx[mw_id], buffer_cplt);
  }
}

/**
  * @brief  Stream Buffer Full callback.
  * @param  hhsp Pointer to a @ref hal_hsp_handle_t.
  * @param  buffers_mask  Mask of Full STREAM Buffers.
  */
static void HSP_HW_IF_STREAM_BufferFullCallback(hal_hsp_handle_t *hhsp, uint32_t buffers_mask)
{
  uint32_t buffer_cplt = 0U;
  uint32_t mw_id = 0U;
  GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id);

  for (uint8_t id = 0U; id < 4U; id++)
  {
    if ((buffers_mask & (1UL << id)) != 0U)
    {
      /* The STREAM Buffer <id> is full */
      hsp_hw_if_buffer_t *p_buffer = (hsp_hw_if_buffer_t *) & (a_hsp_hw_if_ctx[mw_id]->a_user_stream_buffer[id]);
      *(p_buffer->p_data) = HAL_HSP_STREAM_ReadBufferData(hhsp, (hal_hsp_stream_buffer_t) id);

      p_buffer->p_data++;
      p_buffer->data_counter--;
      if (p_buffer->data_counter == 0U)
      {
        p_buffer->p_data = NULL;
        buffer_cplt |= (1UL << id);
      }
      else
      {
        /* RE enable the IT which are automatically disabled by the HAL IRQ Handler */
        HAL_HSP_STREAM_Start(hhsp, HAL_HSP_IT_EVT_STREAM0_READY << id, HAL_HSP_IT_ERR_STREAM0_OVR << id);
      }
    }
  }

  if (buffer_cplt != 0U)
  {
    a_hsp_hw_if_ctx[mw_id]->p_stream_buffer_read_cplt_cb(a_hsp_hw_if_ctx[mw_id], buffers_mask);
  }
}
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

/**
  * @brief  TCU Started Task callback.
  * @param  hhsp    Pointer to a @ref hal_hsp_handle_t.
  * @param tcu_ids  TCU IDs mask.
  */
static void HSP_HW_IF_TCU_TaskStartedCallback(hal_hsp_handle_t *hhsp, uint32_t tcu_ids)
{
  uint32_t mw_id = 0U;
  GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id);

  a_hsp_hw_if_ctx[mw_id]->p_tcu_task_started_cb(a_hsp_hw_if_ctx[mw_id], tcu_ids);
}

/**
  * @brief  TCU Ended Task callback.
  * @param  hhsp    Pointer to a @ref hal_hsp_handle_t.
  * @param tcu_ids  TCU IDs mask.
  */
static void HSP_HW_IF_TCU_TaskEndedCallback(hal_hsp_handle_t *hhsp, uint32_t tcu_ids)
{
  uint32_t mw_id = 0U;
  GET_MW_ID_FROM_HSP_HANDLE(hhsp, mw_id);

  a_hsp_hw_if_ctx[mw_id]->p_tcu_task_ended_cb(a_hsp_hw_if_ctx[mw_id], tcu_ids);
}

/**
  * @brief  Retrieve the HAL enum value of Event TRGIN source related to event ID and TRGIN ID.
  * @param  event_id  Event ID.
  * @param  trgin_id  TRGIN ID.
  * @param  enum_value Pointer to hal_hsp_event_source_t to be filled.
  * @retval 0 Success.
  * @retval 1 Error.
  */
static uint32_t HSP_HW_IF_Retrieve_TRGIN_HAL_Event_Source_Enum(uint32_t event_id, uint32_t trgin_id,
                                                               hal_hsp_event_source_t *enum_value)
{
  HSP_ASSERT_DBG_PARAM(enum_value != NULL);

  switch (event_id)
  {
    case 1U:
    {
      if (trgin_id == 3U) { *enum_value = HAL_HSP_EVENT_1_TRGIN3; }
      else if (trgin_id == 8U) { *enum_value = HAL_HSP_EVENT_1_TRGIN8; }
      else return 1U;
      break;
    }
    case 2U:
    {
      if (trgin_id == 4U) { *enum_value = HAL_HSP_EVENT_2_TRGIN4; }
      else if (trgin_id == 9U) { *enum_value = HAL_HSP_EVENT_2_TRGIN9; }
      else return 1U;
      break;
    }
    case 3U:
    {
      if (trgin_id == 0U) { *enum_value = HAL_HSP_EVENT_3_TRGIN0; }
      else if (trgin_id == 5U) { *enum_value = HAL_HSP_EVENT_3_TRGIN5; }
      else return 1U;
      break;
    }
    case 4U:
    {
      if (trgin_id == 1U) { *enum_value = HAL_HSP_EVENT_4_TRGIN1; }
      else if (trgin_id == 6U) { *enum_value = HAL_HSP_EVENT_4_TRGIN6; }
      else return 1U;
      break;
    }
    case 5U:
    {
      if (trgin_id == 2U) { *enum_value = HAL_HSP_EVENT_5_TRGIN2; }
      else if (trgin_id == 7U) { *enum_value = HAL_HSP_EVENT_5_TRGIN7; }
      else return 1U;
      break;
    }
    case 6U:
    {
      if (trgin_id == 3U) { *enum_value = HAL_HSP_EVENT_6_TRGIN3; }
      else if (trgin_id == 8U) { *enum_value = HAL_HSP_EVENT_6_TRGIN8; }
      else return 1U;
      break;
    }
    case 7U:
    {
      if (trgin_id == 4U) { *enum_value = HAL_HSP_EVENT_7_TRGIN4; }
      else if (trgin_id == 9U) { *enum_value = HAL_HSP_EVENT_7_TRGIN9; }
      else return 1U;
      break;
    }
    case 8U:
    {
      if (trgin_id == 0U) { *enum_value = HAL_HSP_EVENT_8_TRGIN0; }
      else if (trgin_id == 5U) { *enum_value = HAL_HSP_EVENT_8_TRGIN5; }
      else return 1U;
      break;
    }
    case 9U:
    {
      if (trgin_id == 1U) { *enum_value = HAL_HSP_EVENT_9_TRGIN1; }
      else if (trgin_id == 6U) { *enum_value = HAL_HSP_EVENT_9_TRGIN6; }
      else return 1U;
      break;
    }
    case 10U:
    {
      if (trgin_id == 2U) { *enum_value = HAL_HSP_EVENT_10_TRGIN2; }
      else if (trgin_id == 7U) { *enum_value = HAL_HSP_EVENT_10_TRGIN7; }
      else return 1U;
      break;
    }
    case 11U:
    {
      if (trgin_id == 3U) { *enum_value = HAL_HSP_EVENT_11_TRGIN3; }
      else if (trgin_id == 8U) { *enum_value = HAL_HSP_EVENT_11_TRGIN8; }
      else return 1U;
      break;
    }
    case 12U:
    {
      if (trgin_id == 4U) { *enum_value = HAL_HSP_EVENT_12_TRGIN4; }
      else if (trgin_id == 9U) { *enum_value = HAL_HSP_EVENT_12_TRGIN9; }
      else return 1U;
      break;
    }
    case 13U:
    {
      if (trgin_id == 0U) { *enum_value = HAL_HSP_EVENT_13_TRGIN0; }
      else if (trgin_id == 5U) { *enum_value = HAL_HSP_EVENT_13_TRGIN5; }
      else return 1U;
      break;
    }
    case 14U:
    {
      if (trgin_id == 1U) { *enum_value = HAL_HSP_EVENT_14_TRGIN1; }
      else if (trgin_id == 6U) { *enum_value = HAL_HSP_EVENT_14_TRGIN6; }
      else return 1U;
      break;
    }
    case 15U:
    {
      if (trgin_id == 2U) { *enum_value = HAL_HSP_EVENT_15_TRGIN2; }
      else if (trgin_id == 7U) { *enum_value = HAL_HSP_EVENT_15_TRGIN7; }
      else return 1U;
      break;
    }
    case 16U:
    {
      if (trgin_id == 3U) { *enum_value = HAL_HSP_EVENT_16_TRGIN3; }
      else if (trgin_id == 8U) { *enum_value = HAL_HSP_EVENT_16_TRGIN8; }
      else return 1U;
      break;
    }
    case 17U:
    {
      if (trgin_id == 4U) { *enum_value = HAL_HSP_EVENT_17_TRGIN4; }
      else if (trgin_id == 9U) { *enum_value = HAL_HSP_EVENT_17_TRGIN9; }
      else return 1U;
      break;
    }
    case 18U:
    {
      if (trgin_id == 0U) { *enum_value = HAL_HSP_EVENT_18_TRGIN0; }
      else if (trgin_id == 5U) { *enum_value = HAL_HSP_EVENT_18_TRGIN5; }
      else return 1U;
      break;
    }
    case 19U:
    {
      if (trgin_id == 1U) { *enum_value = HAL_HSP_EVENT_19_TRGIN1; }
      else if (trgin_id == 6U) { *enum_value = HAL_HSP_EVENT_19_TRGIN6; }
      else return 1U;
      break;
    }
    case 20U:
    {
      if (trgin_id == 2U) { *enum_value = HAL_HSP_EVENT_20_TRGIN2; }
      else if (trgin_id == 7U) { *enum_value = HAL_HSP_EVENT_20_TRGIN7; }
      else return 1U;
      break;
    }
    case 21U:
    {
      if (trgin_id == 3U) { *enum_value = HAL_HSP_EVENT_21_TRGIN3; }
      else if (trgin_id == 8U) { *enum_value = HAL_HSP_EVENT_21_TRGIN8; }
      else return 1U;
      break;
    }
    case 22U:
    {
      if (trgin_id == 4U) { *enum_value = HAL_HSP_EVENT_22_TRGIN4; }
      else if (trgin_id == 9U) { *enum_value = HAL_HSP_EVENT_22_TRGIN9; }
      else return 1U;
      break;
    }
    default:
      return 1U;
  }

  return 0U;
}

#if defined(USE_HSP_ENGINE_STREAM_BUFFER) && (USE_HSP_ENGINE_STREAM_BUFFER == 1U)
/**
  * @brief  Retrieve the HAL STREAM Buffer enum value from the HSP PRC Event identifier.
  * @param  event_id  Event Identifier in range [1..22].
  * @param  enum_value Pointer to hal_hsp_event_source_t to be filled.
  * @note  The Processing List identifier has the same value thant the HSP PRC Event identifier
  *        if attached to a STREAM Buffer
  * @retval 0 Success.
  * @retval 1 Error.
  */
static hal_hsp_stream_buffer_t HSP_HW_IF_RetrieveSTREAMBufferFromEventID(uint32_t evt_id)
{
  return (hal_hsp_stream_buffer_t)((evt_id - 1U) % 4U);
}
#endif /* USE_HSP_ENGINE_STREAM_BUFFER */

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
