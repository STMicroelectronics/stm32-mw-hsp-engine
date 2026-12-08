/**
  ******************************************************************************
  * @file           : mx_gpdma1_ch1.h
  * @brief          : Header for mx_gpdma1_ch1.c file.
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

/* Define to prevent recursive inclusion ----------------------------------------------------------------------------*/
#ifndef MX_GPDMA1_CH1_H
#define MX_GPDMA1_CH1_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------------------------------------------------*/
#include "mw_hsp_valid_conf.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
/******************************************************************************/
/* Exported functions for DMA in HAL layer */
/******************************************************************************/
/**
  * @brief mx_gpdma1_ch0 init function
  * This function configures the hardware resources used in this example
  * @retval pointer to handle or NULL in case of failure
  */
hal_dma_handle_t *mx_gpdma1_ch1_init(void);

hal_status_t mx_gpdma1_ch1_start(uint32_t src_address, uint32_t dest_address, uint32_t data_size);

/**
  * @brief  De-initialize gpdma1_ch1 instance and return it.
  */
void mx_gpdma1_ch1_deinit(void);

/**
  * @brief  Get the GPDMA1_CH1 object.
  * @retval Pointer on the GPDMA1_CH1 Handle
  */
hal_dma_handle_t *mx_gpdma1_ch1_gethandle(void);

/**
  * @brief  Get the GPDMA1_CH1 transfer complete counter.
  * @retval Pointer on the GPDMA1_CH1 transfer complete counter
  */
volatile uint32_t *mx_gpdma1_ch1_get_pointer_to_xfer_cplt_counter(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MX_GPDMA1_CH1_H */
