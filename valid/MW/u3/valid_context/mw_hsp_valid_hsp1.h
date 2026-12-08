/**
  ******************************************************************************
  * file           : mw_hsp_valid_hsp1.h
  * brief          : Header for mw_hsp_valid_hsp1.c file.
  ******************************************************************************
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MW_HSP_VAID_HSP1_H
#define MW_HSP_VAID_HSP1_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "mw_hsp_valid_conf.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* DMA functions aliases */
#define hsp_proclist_trgin_dma_init    mx_gpdma1_ch1_init
#define hsp_proclist_trgin_dma_start   mx_gpdma1_ch1_start
#define hsp_proclist_trgin_dma_deinit  mx_gpdma1_ch1_deinit

#define hsp_tsc_init_dma    mx_gpdma1_ch1_init
#define hsp_tsc_start_dma   mx_gpdma1_ch1_start
#define hsp_tsc_deinit_dma  mx_gpdma1_ch1_deinit

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/**
  * @brief mx_hsp1_hal init function
  * This function configures the hardware resources used in this example
  * @retval pointer to handle or NULL in case of failure
  */
hal_hsp_handle_t *mw_hsp_valid_hsp1_hal_init(void);

/**
  * @brief  De-initialize hsp1 instance and return it.
  */
void mw_hsp_valid_hsp1_hal_deinit(void);

/**
  * @brief  Get the HSP1 object.
  * @retval Pointer on the HSP1 Handle
  */
hal_hsp_handle_t *mw_hsp_valid_hsp1_hal_gethandle(void);




/******************************************************************************/
/*                     HSP global non-secure interrupt                        */
/******************************************************************************/
void HSP1_IRQHandler(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MW_HSP_VAID_HSP1_H */
