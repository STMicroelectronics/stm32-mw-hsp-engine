/**
  ******************************************************************************
  * @file           : mx_gpdma1_ch10.c
  * @brief          : Provides GPDMA1_CH0 services
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_stm32h7pxx_hal_drivers_license.md file
  * in the same directory as the generated code.
  * If no mx_stm32h7pxx_hal_drivers_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ----------------------------------------------------------------------------------------------------------*/
#include "mx_gpdma1_ch1.h"

/* Exported variables by reference------------------------------------------------------------------------------------*/
static hal_dma_handle_t handle_GPDMA1_Channel1;
static volatile uint32_t g_gpdma1_ch1_xfer_cplt = 0U;

void GPDMA1_CH1_IRQHandler(void);
void gpdma1ch1_ping_to_bramab_tc_cb(hal_dma_handle_t *hdma);
void gpdma1ch1_error_cb(hal_dma_handle_t *hdma);

/**********************************************************************************************************************/
/* Exported functions for GPDMA1_CH0 in HAL layer */
/**********************************************************************************************************************/
/**
  * @brief  Initialize and configure the gpdma1_ch1 (configuration 1) through HAL layer.
  * @retval Pointer to hal_dma_handle_t structure.
  */
hal_dma_handle_t *mx_gpdma1_ch1_init(void)
{
  DMA_TriggerConfTypeDef TriggerConfig = {0};

  /* Peripheral clock enable */
  __HAL_RCC_GPDMA1_CLK_ENABLE();

  /* GPDMA1 interrupt Init */
  HAL_NVIC_SetPriority(GPDMA1_Channel1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(GPDMA1_Channel1_IRQn);

  handle_GPDMA1_Channel1.Instance = GPDMA1_Channel1;
  handle_GPDMA1_Channel1.Init.Request = DMA_REQUEST_SW;
  handle_GPDMA1_Channel1.Init.BlkHWRequest = DMA_BREQ_SINGLE_BURST;
  handle_GPDMA1_Channel1.Init.Direction = DMA_MEMORY_TO_MEMORY;
  handle_GPDMA1_Channel1.Init.SrcInc = DMA_SINC_INCREMENTED;
  handle_GPDMA1_Channel1.Init.DestInc = DMA_DINC_INCREMENTED;
  handle_GPDMA1_Channel1.Init.SrcDataWidth = DMA_SRC_DATAWIDTH_WORD;
  handle_GPDMA1_Channel1.Init.DestDataWidth = DMA_DEST_DATAWIDTH_WORD;
  handle_GPDMA1_Channel1.Init.Priority = DMA_LOW_PRIORITY_HIGH_WEIGHT;
  handle_GPDMA1_Channel1.Init.SrcBurstLength = 1;
  handle_GPDMA1_Channel1.Init.DestBurstLength = 1;
  handle_GPDMA1_Channel1.Init.TransferAllocatedPort = DMA_SRC_ALLOCATED_PORT0|DMA_DEST_ALLOCATED_PORT0;
  handle_GPDMA1_Channel1.Init.TransferEventMode = DMA_TCEM_BLOCK_TRANSFER;
  handle_GPDMA1_Channel1.Init.Mode = DMA_NORMAL;
  if (HAL_DMA_Init(&handle_GPDMA1_Channel1) != HAL_OK)
  {
    NULL;
  }

  if (HAL_DMA_ConfigChannelAttributes(&handle_GPDMA1_Channel1, DMA_CHANNEL_NPRIV) != HAL_OK)
  {
    NULL;
  }
  /* USER CODE BEGIN GPDMA1_Init 2 */
  HAL_DMA_RegisterCallback(&handle_GPDMA1_Channel1, HAL_DMA_XFER_CPLT_CB_ID, gpdma1ch1_ping_to_bramab_tc_cb);
  HAL_DMA_RegisterCallback(&handle_GPDMA1_Channel1, HAL_DMA_XFER_ERROR_CB_ID, gpdma1ch1_error_cb);

  /* USER CODE END GPDMA1_Init 2 */

  return &handle_GPDMA1_Channel1;

//
//  if (HAL_DMA_Init(&hGPDMA1_CH0, HAL_GPDMA1_CH0) != HAL_OK)
//  {
//    return NULL;
//  }
//
//  HAL_RCC_GPDMA1_EnableClock();
//
//  hal_dma_direct_xfer_config_t xfer_cfg;
//
//  xfer_cfg.request         = HAL_DMA_REQUEST_SW;
//  xfer_cfg.direction       = HAL_DMA_DIRECTION_MEMORY_TO_MEMORY;
//  xfer_cfg.src_inc         = HAL_DMA_SRC_ADDR_FIXED;
//  xfer_cfg.dest_inc        = HAL_DMA_DEST_ADDR_INCREMENTED;
//  xfer_cfg.src_data_width  = HAL_DMA_SRC_DATA_WIDTH_WORD;
//  xfer_cfg.dest_data_width = HAL_DMA_DEST_DATA_WIDTH_WORD;
//  xfer_cfg.priority        = HAL_DMA_PRIORITY_HIGH;
//
//  if (HAL_DMA_SetConfigDirectXfer(&hGPDMA1_CH0, &xfer_cfg) != HAL_OK)
//  {
//    return NULL;
//  }
//
//  /* Set DMA channel trigger xfer configuration */
//  {
//    hal_dma_trigger_config_t trigger_cfg;
//
//    trigger_cfg.source    = HAL_GPDMA1_TRIGGER_HSP1_TRGO0;
//    trigger_cfg.polarity  = HAL_DMA_TRIGGER_POLARITY_RISING;
//    trigger_cfg.mode      = HAL_DMA_TRIGGER_SINGLE_BURST_TRANSFER;
//    if (HAL_DMA_SetConfigDirectXferTrigger(&hGPDMA1_CH0, &trigger_cfg) != HAL_OK)
//    {
//      return NULL;
//    }
//  }
//
//  if (HAL_DMA_RegisterXferCpltCallback(&hGPDMA1_CH0, GPDMA1_CH0_TransferComplete_Callback) != HAL_OK)
//  {
//    return NULL;
//  }
//
//  /* Enable the interruption for GPDMA1_CH0 */
//  HAL_CORTEX_NVIC_SetPriority(GPDMA1_CH0_IRQn, HAL_CORTEX_NVIC_PREEMP_PRIORITY_0, HAL_CORTEX_NVIC_SUB_PRIORITY_0);
//  HAL_CORTEX_NVIC_EnableIRQ(GPDMA1_CH0_IRQn);
//
//  return &hGPDMA1_CH0;
}

/**
  * @brief  Start the gpdma1_ch1 transfert.
  */
hal_status_t mx_gpdma1_ch1_start(uint32_t src_address, uint32_t dest_address, uint32_t data_size)
{
  return HAL_DMA_Start_IT(&handle_GPDMA1_Channel1, src_address, dest_address, data_size * sizeof(uint32_t));
}

/**
  * @brief  DeInitialize the gpdma1_ch1 (configuration 1) through HAL layer.
  */
void mx_gpdma1_ch1_deinit(void)
{
  /* Disable the interruption for GPDMA1_CH1 */
  HAL_NVIC_DisableIRQ(GPDMA1_Channel1_IRQn);

  (void)HAL_DMA_DeInit(&handle_GPDMA1_Channel1);
}

/**
  * @brief  Get the GPDMA1_CH1 object.
  */
hal_dma_handle_t *mx_gpdma1_ch1_gethandle(void)
{
  return &handle_GPDMA1_Channel1;
}

/**
  * @brief  Get the GPDMA1_CH1 transfer complete counter.
  */
volatile uint32_t *mx_gpdma1_ch1_get_pointer_to_xfer_cplt_counter(void)
{
  return &g_gpdma1_ch1_xfer_cplt;
}

/******************************************************************************/
/* GPDMA1 channel 1 interrupt */
/******************************************************************************/
void GPDMA1_CH1_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&handle_GPDMA1_Channel1);
}

void gpdma1ch1_ping_to_bramab_tc_cb(hal_dma_handle_t *hdma)
{
  g_gpdma1_ch1_xfer_cplt++;
}

void gpdma1ch1_error_cb(hal_dma_handle_t *hdma)
{
  while(1);
}