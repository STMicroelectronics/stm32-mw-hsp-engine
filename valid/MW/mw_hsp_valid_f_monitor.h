/**
  ******************************************************************************
  * @file    mw_hsp_valid_f_monitor.h
  * @author  GPM Application Team
  * @brief   Header for mw_hsp_valid_f_monitor.c module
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
#ifndef MW_HSP_F_MONITOR_H
#define MW_HSP_F_MONITOR_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
uint32_t MW_HSP_F_Test_MonitorTaskExecution(void);
uint32_t MW_HSP_F_Test_MonitorTimestamp_PFCTMode_DMA(void);
uint32_t MW_HSP_F_Test_MonitorTimestamp_TaskMode_DMA(void);
uint32_t MW_HSP_F_Test_MonitorTimestamp_SPEBreak_DMA(void);
uint32_t MW_HSP_MF_Test_MonitorSNOOP(void);

#endif /* MW_HSP_F_MONITOR_H */
