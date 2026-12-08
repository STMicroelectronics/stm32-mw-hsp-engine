/**
  ******************************************************************************
  * @file    mw_hsp_valid_init.h
  * @author  GPM Application Team
  * @brief   Header for mw_hsp_valid_init.c module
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MW_HSP_VALID_INIT_H
#define MW_HSP_VALID_INIT_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
uint32_t MW_HSP_E_Test_Init(void);
uint32_t MW_HSP_E_Test_Init_With_Plugin(void);

#endif /* MW_HSP_VALID_INIT_H */
