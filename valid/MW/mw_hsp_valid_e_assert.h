/**
  ******************************************************************************
  * @file    MW_HSP_valid_e_assert.h
  * @author  GPM Application Team
  * @brief   Header for mw_hsp_valid_e_assert.c module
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
#ifndef MW_HSP_VALID_E_ASSERT_H
#define MW_HSP_VALID_E_ASSERT_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
uint32_t MW_HSP_E_Test_AssertDbgParam_core(void);
uint32_t MW_HSP_E_Test_AssertDbgParam_bram(void);
uint32_t MW_HSP_E_Test_AssertDbgParam_seq(void);
uint32_t MW_HSP_E_Test_AssertDbgParam_monitor(void);

uint32_t MW_HSP_E_Test_AssertDbgParam_interfaces(void);

#endif /* MW_HSP_VALID_E_ASSERT_H */
