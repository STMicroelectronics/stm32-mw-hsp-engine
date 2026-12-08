/**
  ******************************************************************************
  * file           : mw_hsp_valid_system.h
  * brief          : Header for mw_hsp_valid_system.c file.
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
#ifndef MW_HSP_VALID_SYSTEM_H
#define MW_HSP_VALID_SYSTEM_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "stm32u3xx_hal.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define  SYSTEM_CLOCK_OK  0U
#define  SYSTEM_CLOCK_ERROR  1U

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
uint32_t SystemClock_Config(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MW_HSP_VALID_SYSTEM_H */
