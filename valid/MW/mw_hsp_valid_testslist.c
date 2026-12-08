/**
  ******************************************************************************
  * @file mw_hsp_valid_testslist.c
  * @author MCD Application Team
  * @brief This file provides all the MW HSP validation tests list.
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
#include <stdio.h>
#include "hsp_conf.h"

#include "mw_hsp_valid_testlist.h"
#include "mw_hsp_valid_e_assert.h"
#include "mw_hsp_valid_e_param.h"
#include "mw_hsp_valid_e_init.h"
#include "mw_hsp_valid_e_stmemcpy.h"
#include "mw_hsp_valid_e_bram.h"
#include "mw_hsp_valid_e_direct_cmd.h"
#include "mw_hsp_valid_e_dsp.h"
#include "mw_hsp_valid_e_cnn.h"
#include "mw_hsp_valid_f_stream_buffer.h"
#include "mw_hsp_valid_f_proclist.h"
#include "mw_hsp_valid_f_monitor.h"
#include "mw_hsp_valid_f_adcin.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define VALIDATION_TESTS_LIST  mw_hsp_test_t a_valid_testlist[]
/* Private macros ------------------------------------------------------------*/
#define VALIDATION_ADD_GROUP(name) {1, (name), 0U, 0U, NULL, "", 0U}
#define VALIDATION_ADD_TEST(name, test, desc) {0, (name), 0U, 0U, (test), (desc), 0U}

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

VALIDATION_TESTS_LIST =
{
  VALIDATION_ADD_GROUP("Assertions"),
    VALIDATION_ADD_TEST("Assertions for Core API", MW_HSP_E_Test_AssertDbgParam_core, "Test CORE APIs Assertions"),
    VALIDATION_ADD_TEST("Assertions for BRAM API", MW_HSP_E_Test_AssertDbgParam_bram, "Test BRAM APIs Assertions"),
    VALIDATION_ADD_TEST("Assertions for SEQ API", MW_HSP_E_Test_AssertDbgParam_seq, "Test SEQ APIs Assertions"),
#if !defined(MW_VALID_U3)
    VALIDATION_ADD_TEST("Assertions for MONITOR API", MW_HSP_E_Test_AssertDbgParam_monitor, "Test MONITOR APIs Assertions"),
#endif /* !MW_VALID_U3 */
    VALIDATION_ADD_TEST("Assertions for interfaces", MW_HSP_E_Test_AssertDbgParam_interfaces, "Test Interfaces Assertions"),
    VALIDATION_ADD_TEST("Assertions for interfaces", MW_HSP_E_Test_AssertDbgParam_interfaces, "Test Interfaces Assertions"),
    VALIDATION_ADD_TEST("CheckParam",                MW_HSP_E_Test_CheckParam,             "Check function returned value"),

  VALIDATION_ADD_GROUP("Init/DeInit"),
    VALIDATION_ADD_TEST("Init", MW_HSP_E_Test_Init, "Load FW + Boot"),
#if !defined(MW_VALID_U3)
    VALIDATION_ADD_TEST("Init with Plugin", MW_HSP_E_Test_Init_With_Plugin, "Load FW + Plugin + Boot"),
#endif /* MW_VALID_U3 */

  VALIDATION_ADD_GROUP("BRAM"),
    VALIDATION_ADD_TEST("Malloc", MW_HSP_E_Test_BRAM_Malloc, "Check allocation in HSP BRAMAB with HSP_BRAM APIs"),

  VALIDATION_ADD_GROUP("Utilities"),
    VALIDATION_ADD_TEST("stm32_hsp_memcpy", MW_HSP_E_Test_ST_Memcpy, "Check aligned, unaligned, trivial and overlap copies"),

  VALIDATION_ADD_GROUP("Processing Functions (Accelerator mode)"),
    VALIDATION_ADD_TEST("Direct CMD", MW_HSP_E_Test_DIRECTCMD, "Smoke tests for each Direct Command"),
    VALIDATION_ADD_TEST("CNN", MW_HSP_E_Test_CNN, "Smoke tests for each CNN function"),
    VALIDATION_ADD_TEST("DSP Like", MW_HSP_E_Test_DSP, "Smoke test for each DSP Like function"),

  VALIDATION_ADD_GROUP("STREAM Buffers"),
    VALIDATION_ADD_TEST("STREAM Int2Float", MW_HSP_F_Test_Stream_Int2Float, "Enable/Disable Int2Float conversion"),
    VALIDATION_ADD_TEST("STREAM RX", MW_HSP_F_Test_Stream_RX, "Run a Process with STREAM Buffer in RX"),
    VALIDATION_ADD_TEST("STREAM TX", MW_HSP_F_Test_Stream_TX, "Run a Process with STREAM Buffer in TX"),

#if !defined(MW_VALID_U3)
  VALIDATION_ADD_GROUP("Processing Lists (Sequencer mode)"),
    VALIDATION_ADD_TEST("Trig by SW", MW_HSP_F_Test_ProclistTriggerBySoftware, "Processing List SW Trigger"),
    VALIDATION_ADD_TEST("Trig by DMA TC", MW_HSP_F_Test_ProclistTriggerOnDMATransferComplete, "Processing List DMA TC Trigger"),
    VALIDATION_ADD_TEST("PL Notification", MW_HSP_F_Test_ProclistNotification, "Processing List Notifications"),
    VALIDATION_ADD_TEST("Sync PL execution", MW_HSP_F_Test_ProclistSyncPLExecution, "Sync the execution of a PL on the end of another Task execution using a Task Comparator Unit as synchronization source"),
#endif /* !MW_VALID_U3 */

#if !defined(MW_VALID_U3)
  VALIDATION_ADD_GROUP("Monitoring"),
    VALIDATION_ADD_TEST("Task Comparator", MW_HSP_F_Test_MonitorTaskExecution, "Monitoring the start and end of a task execution"),
    VALIDATION_ADD_TEST("TimeStamp at each Task change (DMA)", MW_HSP_F_Test_MonitorTimestamp_TaskMode_DMA, "Capture the timestamp at each Task change (TSC mode 2, FreeCounter 1)"),
    VALIDATION_ADD_TEST("TimeStamp at each PFCT change (DMA)", MW_HSP_F_Test_MonitorTimestamp_PFCTMode_DMA, "Capture the timestamp at each Processing Functions change (TSC mode 3)"),
    VALIDATION_ADD_TEST("TimeStamp on SPE break (DMA)", MW_HSP_F_Test_MonitorTimestamp_SPEBreak_DMA, "Capture the timestamp at each Task change (TSC mode 2, FreeCounter 1)"),
#endif /* !MW_VALID_U3 */

#if defined(USE_HSP_ADCIN)
  VALIDATION_ADD_GROUP("ADCIN"),
    VALIDATION_ADD_TEST("ADC data from all channels", MW_HSP_F_Test_ADCIN_AllChannels, "Processing List triggered on RX ADC data"),
    VALIDATION_ADD_TEST("ADC data with channel filtering", MW_HSP_F_Test_ADCIN_ChannelFiltering, "Processing List triggered on RX ADC filtered data"),
    VALIDATION_ADD_TEST("Combine ADC channels", MW_HSP_F_Test_ADCIN_CombineChannels, "Processing List triggered on RX multiple ADC data"),
#endif /* USE_HSP_ADCIN */

};

const uint32_t a_valid_testlist_count = sizeof(a_valid_testlist) / sizeof(a_valid_testlist[0]);