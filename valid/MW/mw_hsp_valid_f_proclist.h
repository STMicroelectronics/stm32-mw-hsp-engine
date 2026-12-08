/**
  ******************************************************************************
  * @file    mw_hsp_valid_f_proclist.h
  * @author  GPM Application Team
  * @brief   Header for mw_hsp_valid_f_proclist.c module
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
#ifndef MW_HSP_VALID_PROCLIST_H
#define MW_HSP_VALID_PROCLIST_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
uint32_t MW_HSP_F_Test_ProclistTriggerBySoftware(void);
uint32_t MW_HSP_F_Test_ProclistTriggerOnDMATransferComplete(void);
uint32_t MW_HSP_F_Test_ProclistTriggeringDMATransfer(void);
uint32_t MW_HSP_F_Test_ProclistNotification(void);
uint32_t MW_HSP_F_Test_ProclistSyncPLExecution(void);

#endif /* MW_HSP_VALID_PROCLIST_H */
