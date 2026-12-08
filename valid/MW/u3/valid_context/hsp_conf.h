/**
  ******************************************************************************
  * @file    hsp_conf.h
  * @brief   Header file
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

/* Define to prevent recursive inclusion ------------------------------------ */
#ifndef HSP_CONF_H
#define HSP_CONF_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ----------------------------------------------------------------- */
#include <stdio.h>
#include <stdint.h>

/** @addtogroup HSP_ENGINE
  * @{
  */

/** @defgroup HSP_CONF HSP Configuration
  * @{
  */

/** @defgroup HSP_CONF_Exported_Constants HSP Configuration Constants
  * @{
  */
/* ################## HSP Modules Configuration ############### */
/**
  * @brief Set below the peripheral configuration to "1U" to add the support of the module
  */
#define USE_HSP_MODULES_DIRECT_LIB               1U
#define USE_HSP_MODULES_DSP_LIB                  1U
#define USE_HSP_MODULES_CNN_LIB                  1U
#define USE_HSP_MODULES_PROCLIST_COMPLEX         1U
#define USE_HSP_MODULES_PROCLIST_CONDITIONAL     1U
#define USE_HSP_MODULES_PROCLIST_FILTER          1U
#define USE_HSP_MODULES_PROCLIST_MATRIX          1U
#define USE_HSP_MODULES_PROCLIST_SCALAR          1U
#define USE_HSP_MODULES_PROCLIST_TRANSFORM       1U
#define USE_HSP_MODULES_PROCLIST_VECTOR          1U

/**
  * @brief Enable the use of STM32 HSP memcpy
  *        (0U to use the standard lib C memcpy, 1U to use STM32 HSP memcpy)
  */
#define USE_HSP_MEMCPY                1U

/**
  * @brief Enable the use of HSP Engine Processing List feature
  *        (0U disable, 1U Enable)
  */
#define USE_HSP_PROCLIST  1U

/**
  * @brief Enable the Synchronous mode of Direct Command APIs
  *        (0U to disable, 1U to enable)
  */
#define USE_HSP_ACC_DIRECT_COMMAND_SYNCHRONOUS  1U

/* HSP Performance Monitor -------------------------------------------------- */
/**
  * @brief Enable the HSP Performance Monitor at boot step
           (0U to disable, 1U to enable)
  */
#define ENABLE_HSP_PERFORMANCE_MONITOR  1U

/* HSP Timeout -------------------------------------------------------------- */
/**
  * @brief Allow to configure HSP Boot Timeout in millisecond
  */
#define HSP_BOOT_TIMEOUT_MS  500U

/**
  * @brief Allow to configure Timeout in millisecond for all polling functions
  */
#define HSP_TIMEOUT_MS  2000U

#define USE_HSP_ENGINE_STREAM_BUFFER  1U
#define USE_HSP_ENGINE_TIMESTAMPCAPTURE  0U
#define USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT  1U
#define USE_HSP_ENGINE_TCU_IT  1U

/* BRAM --------------------------------------------------------------------- */
/**
  * @brief Define the BRAM Size reserved for CubeAI processing
  */
#define HSP_BRAMAB_BASE_ADDRESS  HSP1_BRAMAB_BASE  /*!< Address generated from json file */

#define HSP_BRAM_AI_SIZE 128U  /*!< Size in word */

/** @defgroup HSP_CONF_Exported_Macros HSP Configuration Macros
  * @{
  */
/* HSP DATA SYNCHRONIZATION --------------------------------------------------*/
/**
  * @brief Macro to synchronize data (uses Data Synchronization Barrier) in BRAM
  * This macro is customizable by the user application.
  * 3 examples of implementation are given below:
  *   1- default implementation using __DSB (Data Synchronization Barrier)
  *   2- implementation to disable the synchronization using __NOP()
  *       #define HSP_DATA_SYNCHRONIZATION()  __NOP()
  *   3- implementation to add application-specific synchronization code.
  *       #define HSP_DATA_SYNCHRONIZATION()    \
  *         do {                                \
  *           ... User synchronization code ... \
  *           ...                               \
  *         } while (0);                        \
  */
#define HSP_DATA_SYNCHRONIZATION()  __NOP()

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

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* HSP_CONF_H */
