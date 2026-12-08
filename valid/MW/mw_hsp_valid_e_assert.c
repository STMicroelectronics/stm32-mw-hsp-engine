/**
  ******************************************************************************
  * @file    mw_hsp_valid_e_assert.c
  * @author  MDG-GPM application team
  * @brief   This file contains the MW HSP exhaustive assert validation function.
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
#include "mw_hsp_valid.h"
#include "mw_hsp_valid_e_assert.h"
#include "mw_hsp_valid_assert.h"
#include "hsp.h"
#include "hsp_monitoring.h"
#include "hsp_bram_if.h"
#include "hsp_hw_if.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/
// #define VALID_CHECK_RESULT() {                                  \
//   if (AssertFailedCounter != AssertFailedCounterExpected)       \
//   {                                                             \
//     VALIDATION_CHECK_FAIL_GOTO(__LINE__, __goto_end);           \
//   }                                                             \
//   assert_failed_counter_previous = AssertFailedCounterExpected; \
// }

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private function ----------------------------------------------------------*/
static void empty_cb0(void *p_mw_ctx);
static void empty_cb1(void *p_mw_ctx, uint32_t value);
static void empty_cb2(void *p_mw_ctx, uint32_t value1, uint32_t value2);
static void empty_error_cb(void *p_mw_ctx, uint32_t error_status, uint32_t value1, uint32_t value2);

/**
  * @brief Exhaustive test: Check HSP_CORE_xxxx functions assert parameters
  * @par Test Description
  *  Check MW driver functions assert parameters.
  *  Test done by passing wrong parameters values to functions and verifying assert macro fail callback.
  *  Note: Functions calls with correct parameters values are tested in other tests.
  * @par Expected Results
  *  Assert macro fail callback count corresponding to functions calls with wrong parameters count
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_ROBU_02, REQ_HSP_ROBU_04
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_AssertDbgParam_core(void)
{
#if defined(USE_HSP_ASSERT_DBG_PARAM)
  uint32_t assert_failed_counter_previous = 0U;
  hsp_engine_context_t hmw;

  ValidCheckRunning = VALID_ASSERT_PARAM;

  AssertFailedCounterExpected = 0U;
  AssertFailedCounter = 0U;

  /***** HSP_CORE_Xxxx ************************************************************************************************/
  /* Tested : HAL_HSP_Init -------------------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_Init(NULL, (void *)0xFFFFFFFFU); /* Wrong context address */
  }
  VALID_CHECK_RESULT();

    VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;

    HSP_CORE_Init(&hmw, NULL); /* Wrong driver address */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_DeInit ----------------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_DeInit(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_OUTPUT_SetConfig ------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_OUTPUT_SetConfig(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_OUTPUT_Enable ---------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_OUTPUT_Enable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_OUTPUT_Disable --------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_OUTPUT_Disable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_OUTPUT_IsEnabled ------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_OUTPUT_IsEnabled(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_EnableSmartClocking ---------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_EnableSmartClocking(NULL, HSP_CORE_SMART_CLOCKING_SPE); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_DisableSmartClocking --------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_DisableSmartClocking(NULL, HSP_CORE_SMART_CLOCKING_SPE); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_GetSmartClockingStatus ------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_GetSmartClockingStatus(NULL, HSP_CORE_SMART_CLOCKING_SPE); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_Lock --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_Lock(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_GetState -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_GetState(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if !defined(STM32U3C5xx) && !defined(STM32U3A6xx)
  /* Tested : HSP_CORE_GetBRAMResources ------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_GetBRAMResources(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* STM32U3C5xx, STM32U3A6xx */

  /* Tested : HSP_CORE_RegisterErrorCallback ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
    HSP_CORE_RegisterErrorCallback(NULL, empty_error_cb); /* NULL handle */
#else
    HSP_CORE_RegisterErrorCallback(NULL, empty_error_cb); /* NULL handle */
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_LEGACY_NAMES) && (USE_HSP_ENGINE_LEGACY_NAMES == 1)
  /* Tested : HSP_CORE_RegisterStreamBufferWriteCpltCallback -------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_RegisterStreamBufferWriteCpltCallback(NULL, empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_CORE_RegisterStreamBufferReadCpltCallback --------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_CORE_RegisterStreamBufferReadCpltCallback(NULL, empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_LEGACY_NAMES */

__goto_end:
  ValidCheckRunning = VALID_DEFAULT_CHECK;

#else
  VALIDATION_TEST_UNTESTABLE_RUNTIME("USE_HSP_ASSERT_DBG_PARAM is Disabled");
  return VALIDATION_RETURN_TEST_SKIPPED;

#endif /* USE_HSP_ASSERT_DBG_PARAM */

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief Exhaustive test: Check HSP_BRAM_xxxx functions assert parameters
  * @par Test Description
  *  Check MW driver functions assert parameters.
  *  Test done by passing wrong parameters values to functions and verifying assert macro fail callback.
  *  Note: Functions calls with correct parameters values are tested in other tests.
  * @par Expected Results
  *  Assert macro fail callback count corresponding to functions calls with wrong parameters count
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_ROBU_02, REQ_HSP_ROBU_04
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_AssertDbgParam_bram(void)
{
#if defined(USE_HSP_ASSERT_DBG_PARAM)
  uint32_t assert_failed_counter_previous = 0U;
  hsp_engine_context_t hmw;

  ValidCheckRunning = VALID_ASSERT_PARAM;

  AssertFailedCounterExpected = 0U;
  AssertFailedCounter = 0U;

  /***** HSP_BRAM_Xxxx ************************************************************************************************/
  /* Tested : HSP_BRAM_Malloc ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_Malloc(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_GetFreeSize ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_GetFreeSize(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_SetPopAddress ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_SetPopAddress(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_Fir ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Fir(NULL, 0U, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_FirDecimate ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_FirDecimate(NULL, 0U, 0U, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_BiquadCascadeDf1 --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_BiquadCascadeDf1(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_BiquadCascadeDf2t --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_BiquadCascadeDf2t(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_Lms --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Lms(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_IirLattice --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_IirLattice(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_IirDf1 -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_IirDf1(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();
  
#if defined(__HSP_DMA__)
  /* Tested : HSP_BRAM_MallocStateBuffer_Iir4p4z -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Iir4p4z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* __HSP_DMA__ */

  /* Tested : HSP_BRAM_MallocStateBuffer_Iir3p3z -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Iir3p3z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_Iir2p2z -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Iir2p2z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_EnableConflictAccessCounter -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_EnableConflictAccessCounter(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_DisableConflictAccessCounter ----------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_DisableConflictAccessCounter(NULL); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_GetConflictAccessCounter --------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_GetConflictAccessCounter(NULL); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_SetBandwidthArbitration ---------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_SetBandwidthArbitration(NULL, HSP_BRAM_ARBITRATION_LATENCY_16_CYCLES); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_GetBandwidthArbitration ---------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_GetBandwidthArbitration(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();


__goto_end:
  ValidCheckRunning = VALID_DEFAULT_CHECK;

#else
  VALIDATION_TEST_UNTESTABLE_RUNTIME("USE_HSP_ASSERT_DBG_PARAM is Disabled");
  return VALIDATION_RETURN_TEST_SKIPPED;

#endif /* USE_HSP_ASSERT_DBG_PARAM */

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief Exhaustive test: Check HSP_SEQ_xxx functions assert parameters
  * @par Test Description
  *  Check MW driver functions assert parameters.
  *  Test done by passing wrong parameters values to functions and verifying assert macro fail callback.
  *  Note: Functions calls with correct parameters values are tested in other tests.
  * @par Expected Results
  *  Assert macro fail callback count corresponding to functions calls with wrong parameters count
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_ROBU_02, REQ_HSP_ROBU_04
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_AssertDbgParam_seq(void)
{
#if defined(USE_HSP_ASSERT_DBG_PARAM)
  uint32_t assert_failed_counter_previous = 0U;
  hsp_engine_context_t hmw;

  ValidCheckRunning = VALID_ASSERT_PARAM;

  AssertFailedCounterExpected = 0U;
  AssertFailedCounter = 0U;

  /***** HSP_SEQ_Xxxx *************************************************************************************************/
  /* Tested : HSP_SEQ_StartRecordPL ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_StartRecordPL(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_StopRecordPL ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_StopRecordPL(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_RunTask ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_RunTask(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_ResetPL ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_ResetPL(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_SetConfig_StreamBuffer ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    hsp_seq_event_stream_buffer_config_t cfg;
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_SetConfig_StreamBuffer(NULL, HSP_SEQ_EVENT_1, &cfg); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_SetConfig_StreamBuffer(&hmw, HSP_SEQ_EVENT_1, NULL); /* NULL config */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_STREAM_GetBufferAddress --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_GetBufferAddress(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_STREAM_Buffer_Start ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    int32_t buffer[2U];
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_Buffer_Start(NULL, 0U, buffer, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_Buffer_Start(&hmw, 0U, NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_STREAM_EnableIntToFloat ------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_EnableIntToFloat(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_STREAM_DisableIntToFloat -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_DisableIntToFloat(NULL); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_STREAM_Enable -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_Enable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_STREAM_Disable ------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_STREAM_Disable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_SetConfig_Trigger ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    hsp_seq_event_trigger_config_t cfg;
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_SetConfig_Trigger(NULL, HSP_SEQ_EVENT_1, &cfg); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_SetConfig_Trigger(&hmw, HSP_SEQ_EVENT_1, NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_SetConfig_CSEG -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_SetConfig_CSEG(NULL, HSP_SEQ_EVENT_1, HSP_SEQ_EVENT_SYNC_TCU_DISABLED); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_SetConfig_SPE --------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_SetConfig_SPE(NULL, HSP_SEQ_EVENT_1, HSP_SEQ_EVENT_SYNC_TCU_DISABLED); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_Enable ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_Enable(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_Disable ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_Disable(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_GetStatus ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_GetStatus(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_Trig_CSEG -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_Trig_CSEG(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_SEQ_EVENT_PollForPending ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_EVENT_PollForPending(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION == 1U)
  /* Tested : HSP_SEQ_RegisterProcListEventsCallback ------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_SEQ_RegisterProcListEventsCallback(NULL, empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION */

__goto_end:
  ValidCheckRunning = VALID_DEFAULT_CHECK;

#else
  VALIDATION_TEST_UNTESTABLE_RUNTIME("USE_HSP_ASSERT_DBG_PARAM is Disabled");
  return VALIDATION_RETURN_TEST_SKIPPED;

#endif /* USE_HSP_ASSERT_DBG_PARAM */

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

#if !defined(MW_VALID_U3)
/**
  * @brief Exhaustive test: Check HSP_MONITOR_xxxx functions assert parameters
  * @par Test Description
  *  Check MW driver functions assert parameters.
  *  Test done by passing wrong parameters values to functions and verifying assert macro fail callback.
  *  Note: Functions calls with correct parameters values are tested in other tests.
  * @par Expected Results
  *  Assert macro fail callback count corresponding to functions calls with wrong parameters count
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_ROBU_02, REQ_HSP_ROBU_04
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_AssertDbgParam_monitor(void)
{
#if !defined(MW_VALID_U3)
  uint32_t assert_failed_counter_previous = 0U;
  hsp_engine_context_t hmw;

  ValidCheckRunning = VALID_ASSERT_PARAM;

  AssertFailedCounterExpected = 0U;
  AssertFailedCounter = 0U;

  /***** HSP_MONITOR_Xxxx ********************************************************************************************/
  /* Tested : HSP_MONITOR_StartTaskComparator -------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_StartTaskComparator(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_MONITOR_StopTaskComparator --------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_StopTaskComparator(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
  /* Tested : HSP_MONITOR_SetConfigTimestampCapture -------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    hsp_monitor_tsc_config_t cfg;
    AssertFailedCounterExpected++;
    HSP_MONITOR_SetConfigTimestampCapture(NULL, &cfg); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_SetConfigTimestampCapture(&hmw, NULL); /* NULL config */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_MONITOR_StartTimestampCapture ------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    uint32_t buffer;
    AssertFailedCounterExpected++;
    HSP_MONITOR_StartTimestampCapture(NULL, HSP_MONITOR_TSC_SPE_BREAK, &buffer, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_MONITOR_StopTimestampCapture ------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_StopTimestampCapture(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

  /* Tested : HSP_MONITOR_GetPerformanceCounter ------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_GetPerformanceCounter(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_MONITOR_SetBreakMultiOutput -------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    uint32_t config_array[2U] = {0U, 0U};
    AssertFailedCounterExpected++;
    HSP_MONITOR_SetBreakMultiOutput(NULL, config_array, 2U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_SetBreakMultiOutput(&hmw, NULL, 0U); /* NULL config array */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_MONITOR_RegisterTCU_TaskStartedCallback --------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_RegisterTCU_TaskStartedCallback(NULL, empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_MONITOR_RegisterTCU_TaskEndedCallback ----------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_RegisterTCU_TaskEndedCallback(NULL, empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
  /* Tested : HSP_MONITOR_RegisterTSC_CompleteCallback ------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_RegisterTSC_CompleteCallback(NULL, empty_cb0); /* NULL handle */
  }
  VALID_CHECK_RESULT();
  /* Tested : HSP_MONITOR_RegisterTSC_ErrorCallback ------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_MONITOR_RegisterTSC_ErrorCallback(NULL, empty_cb0); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

__goto_end:
  ValidCheckRunning = VALID_DEFAULT_CHECK;

#else
  return VALIDATION_RETURN_TEST_SKIPPED;

#endif /* USE_HSP_ASSERT_DBG_PARAM */

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}
#endif /* !MW_VALID_U3 */

/**
  * @brief Exhaustive test: Check HSP_BRAM_IF and HSP_HW_IF Interfaces functions assert parameters
  * @par Test Description
  *  Check MW interface functions assert parameters.
  *  Test done by passing wrong parameters values to functions and verifying assert macro fail callback.
  *  Note: Functions calls with correct parameters values are tested in other tests.
  * @par Expected Results
  *  Assert macro fail callback count corresponding to functions calls with wrong parameters count
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_GEN_01, REQ_HSP_GEN_02, REQ_HSP_GEN_03, REQ_HSP_ROBU_02, REQ_HSP_ROBU_04
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_AssertDbgParam_interfaces(void)
{
#if defined(USE_HSP_ASSERT_DBG_PARAM)
  uint32_t assert_failed_counter_previous = 0U;
  hsp_bram_handle_t hbram;
  hsp_hw_if_ctx_t hw_if_ctx;

  ValidCheckRunning = VALID_ASSERT_PARAM;

  AssertFailedCounterExpected = 0U;
  AssertFailedCounter = 0U;

  /***** HSP_BRAM_IF_Xxx **********************************************************************************************/
  /* Tested : HSP_BRAM_IF_GetFreeSize --------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_GetFreeSize(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* Wrong context address */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_Init ----------------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_Init(NULL, (void *)0xDEADDEAD); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_Init(&hbram, NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_DeInit -----------------------------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_DeInit(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_Malloc ------------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_Malloc(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_SetPopAddress ------------------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_SetPopAddress(NULL, (void *)0xDEADDEAD, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_SetPopAddress(&hbram, NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_Fir ---------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_Fir(NULL, 0U, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_FirDecimate ---------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_FirDecimate(NULL, 0U, 0U, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_BiquadCascadeDf1 ------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_BiquadCascadeDf1(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_BiquadCascadeDf2t ------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_BiquadCascadeDf2t(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_Lms --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_Lms(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_IirLattice -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_IirLattice(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_IirDf1 ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_IirDf1(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if defined(__HSP_DMA__)
  /* Tested : HSP_BRAM_IF_MallocStateBuffer_Iir4p4z ---------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_Iir4p4z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* __HSP_DMA__ */

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_Iir3p3z -------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_Iir3p3z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_IF_MallocStateBuffer_Iir2p2z ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_IF_MallocStateBuffer_Iir2p2z(NULL,HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_GetFreeSize ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_GetFreeSize(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_SetPopAddress ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_SetPopAddress(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_Fir ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Fir(NULL, 0U, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_FirDecimate ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_FirDecimate(NULL, 0U, 0U, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_BiquadCascadeDf1 --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_BiquadCascadeDf1(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_BiquadCascadeDf2t --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_BiquadCascadeDf2t(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_Lms --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Lms(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_IirLattice --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_IirLattice(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_IirDf1 -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_IirDf1(NULL, 0U, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();
  
#if defined(__HSP_DMA__)
  /* Tested : HSP_BRAM_MallocStateBuffer_Iir4p4z -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Iir4p4z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* __HSP_DMA__ */

  /* Tested : HSP_BRAM_MallocStateBuffer_Iir3p3z -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Iir3p3z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_BRAM_MallocStateBuffer_Iir2p2z -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_BRAM_MallocStateBuffer_Iir2p2z(NULL, HSP_BRAM_ALLOCATION_DEFAULT); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /***** HSP_HW_IF_Xxx ************************************************************************************************/
  /* Tested : HSP_HW_IF_Init -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    uint32_t driver;
    uint32_t user_data;
    AssertFailedCounterExpected++;
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
    HSP_HW_IF_Init(NULL, (void *)&driver, (void *)&user_data, 0U); /* NULL handle */
#else
    HSP_HW_IF_Init(NULL, (void *)&driver, (void *)&user_data); /* NULL handle */
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    hsp_hw_if_ctx_t if_ctx;
    uint32_t user_data;
    AssertFailedCounterExpected++;
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
    HSP_HW_IF_Init(&if_ctx, NULL, (void *)&user_data, 0U); /* NULL handle */
#else
    HSP_HW_IF_Init(&if_ctx, NULL, (void *)&user_data); /* NULL driver handle */
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_DeInit -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_DeInit(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_GetDCMDHWInfo -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    volatile uint32_t *p_dcmd_id;
    volatile uint32_t *p_dcmd_data_ptr;
    volatile uint32_t *p_dcmd_param_data;
    AssertFailedCounterExpected++;
    HSP_HW_IF_GetDCMDHWInfo(NULL, &p_dcmd_id, &p_dcmd_data_ptr, &p_dcmd_param_data); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    volatile uint32_t *p_dcmd_data_ptr;
    volatile uint32_t *p_dcmd_param_data;
    AssertFailedCounterExpected++;
    HSP_HW_IF_GetDCMDHWInfo(&hw_if_ctx, NULL, &p_dcmd_data_ptr, &p_dcmd_param_data); /* NULL command pointer */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    volatile uint32_t *p_dcmd_id;
    volatile uint32_t *p_dcmd_param_data;
    AssertFailedCounterExpected++;
    HSP_HW_IF_GetDCMDHWInfo(&hw_if_ctx, &p_dcmd_id, NULL, &p_dcmd_param_data); /* NULL data pointer */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    volatile uint32_t *p_dcmd_id;
    volatile uint32_t *p_dcmd_data_ptr;
    AssertFailedCounterExpected++;
    HSP_HW_IF_GetDCMDHWInfo(&hw_if_ctx, &p_dcmd_id, &p_dcmd_data_ptr, NULL); /* NULL parameter pointer */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_LoadFW ----------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_LoadFW(NULL, (void *)0xDEADDEAD, (void *)0xDEADDEAD); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_LoadFW((void *)0xDEADDEAD, NULL, (void *)0xDEADDEAD); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_LoadFW((void *)0xDEADDEAD, (void *)0xDEADDEAD, NULL); /* Wrong handle */
  }
  VALID_CHECK_RESULT();
  
  /* Tested : HSP_HW_IF_LoadPlugin ------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_LoadPlugin(NULL, (void *)0xDEADDEAD, 0U); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_LoadPlugin((void *)0xDEADDEAD, NULL, 0U); /* Wrong handle */
  }
  VALID_CHECK_RESULT();
  
  /* Tested : HSP_HW_IF_Boot ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_Boot(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_EnableSmartClocking ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_EnableSmartClocking(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_DisableSmartClocking ---------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_DisableSmartClocking(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_STI_SetPortAddress ------------------------------------------------------------------------------- */
#if defined(USE_HSP_STI_AP_PORT) && (USE_HSP_STI_AP_PORT == 1)
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_STI_SetPortAddress(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_STI_AP_PORT */

  /* Tested : HSP_HW_IF_OUTPUT_SetConfig ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_OUTPUT_SetConfig(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_OUTPUT_Enable ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_OUTPUT_Enable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_OUTPUT_Disable -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_OUTPUT_Disable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_OUTPUT_IsEnabled ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_OUTPUT_IsEnabled(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SendCommand --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SendCommand(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_WriteParameter ------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_WriteParameter(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_ReadParameter --------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_ReadParameter(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_ClearFWERR ------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_ClearFWERR(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_StartRecord -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_StartRecord(NULL, 0U); /* Wrong handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_StopRecord -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_StopRecord(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_ResetPL ------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_ResetPL(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_RunTask ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_RunTask(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_SetConfig_StreamBuffer -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_SetConfig_StreamBuffer(NULL, 0U, 0U, 0U, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_STREAM_EnableIntToFloat --------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_EnableIntToFloat(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_STREAM_DisableIntToFloat ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_DisableIntToFloat(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_STREAM_Enable ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_Enable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_STREAM_Disable ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_Disable(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_STREAM_GetBufferAddress -------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_GetBufferAddress(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_STREAM_Buffer_Start ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_Buffer_Start(NULL, 0U, (int32_t *)0xDEADDEAD, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_STREAM_Buffer_Start((void *)0xDEADDEAD, 0U, NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_SetConfig_Trigger ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_SetConfig_Trigger(NULL, 0U, 0U, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_SetConfig_CSEG ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_SetConfig_CSEG(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_SetConfig_SPE ----------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_SetConfig_SPE(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_Enable ------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_Enable(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_Disable --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_Disable(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_Trig_CSEG --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_Trig_CSEG(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_SEQ_EVENT_PollForPending ------------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_SEQ_EVENT_PollForPending(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BRAM_EnableConflictAccessCounter ----------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BRAM_EnableConflictAccessCounter(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BRAM_DisableConflictAccessCounter ------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BRAM_DisableConflictAccessCounter(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BRAM_GetConflictAccessCounter ------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BRAM_GetConflictAccessCounter(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BRAM_SetBandwidthArbitration --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BRAM_SetBandwidthArbitration(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BRAM_GetBandwidthArbitration -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BRAM_GetBandwidthArbitration(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_Lock -------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_Lock(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT) && (USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT == 1U)
  /* Tested : HSP_HW_IF_RegisterProcessingEventCallback ------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterProcessingEventCallback(NULL, &empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterProcessingEventCallback(&hw_if_ctx, NULL); /* NULL callback */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT */

#if !defined(MW_VALID_U3)
  /* Tested : HSP_HW_IF_StartTaskComparator ----------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_StartTaskComparator(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_StopTaskComparator ------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_StopTaskComparator(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* !MW_VALID_U3 */

  /* Tested : HSP_HW_IF_EnableTaskComparator_IT ------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_StartTaskComparator_IT(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
  /* Tested : HSP_HW_IF_TSC_SetConfig ----------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_TSC_SetConfig(NULL, 0U, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_TSC_Start --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_TSC_Start(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_TSC_Stop -------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_TSC_Stop(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */

  /* Tested : HSP_HW_IF_GetFirmwareError ------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_GetFirmwareError(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_WaitAndReleaseSemaphore ---------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_WaitAndReleaseSemaphore(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

    /* Tested : HSP_HW_IF_WaitSemaphore ------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_WaitSemaphore(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_ReleaseSemaphore ------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_ReleaseSemaphore(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_CNN_Begin ---------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_CNN_Begin(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_CNN_StartOfProcess --------------------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_CNN_StartOfProcess(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_CNN_WaitEndOfProcess --------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_CNN_WaitEndOfProcess(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_CNN_End --------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_CNN_End(NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BREAK_SetMultiOutput --------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    uint32_t config_array[2U] = {0U, 0U};
    AssertFailedCounterExpected++;
    HSP_HW_IF_BREAK_SetMultiOutput(NULL, config_array, 2U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BREAK_SetMultiOutput(&hw_if_ctx, NULL, 1U); /* NULL config array */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    uint32_t config_array[2U] = {0U, 0U};
    AssertFailedCounterExpected++;
    HSP_HW_IF_BREAK_SetMultiOutput(&hw_if_ctx, config_array, 0U); /* Empty config array */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_BREAK_SetDebugEvents --------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_BREAK_SetDebugEvents(NULL, 0U); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_RegisterErrorCallback ------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
#if defined (USE_HAL_HSP_CUBE1_LEGACY)
    HSP_HW_IF_RegisterErrorCallback(NULL, &empty_error_cb); /* NULL handle */
#else
    HSP_HW_IF_RegisterErrorCallback(NULL, &empty_error_cb); /* NULL handle */
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterErrorCallback((void *)0xDEADDEAD, NULL); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_RegisterStreamBufferWriteCpltCallback ---------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterStreamBufferWriteCpltCallback(NULL, &empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterStreamBufferWriteCpltCallback((void *)0xDEADDEAD, NULL); /* Wrong event id */
  }
  VALID_CHECK_RESULT();

  /* Tested : HSP_HW_IF_RegisterStreamBufferReadCpltCallback -------------------------------------------------------------------- */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterStreamBufferReadCpltCallback(NULL, &empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterStreamBufferReadCpltCallback((void *)0xDEADDEAD, NULL); /* Wrong event id */
  }
  VALID_CHECK_RESULT();

#if !defined(MW_VALID_U3)
  /* Tested : HSP_HW_IF_RegisterTCU_TaskStartedCallback ------------------------------------------------------------------------------------------ */
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTCU_TaskStartedCallback(NULL, &empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTCU_TaskStartedCallback((void *)0xDEADDEAD, NULL); /* Wrong event id */
  }
  VALID_CHECK_RESULT();

#if defined(USE_HSP_ENGINE_TCU_IT) && (USE_HSP_ENGINE_TCU_IT == 1U)

  /* Tested : HSP_HW_IF_RegisterTCU_TaskEndedCallback ----------------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTCU_TaskEndedCallback(NULL, &empty_cb1); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTCU_TaskEndedCallback((void *)0xDEADDEAD, NULL); /* Wrong event id */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_TCU_IT */

#endif /* !MW_VALID_U3 */

#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1U)
  /* Tested : HSP_HW_IF_RegisterTSC_TimestampBufferFullCallback ------------------------------------------------------*/
  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTSC_CompleteCallback(NULL, &empty_cb0); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTSC_CompleteCallback(&hw_if_ctx, NULL); /* NULL callback */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTSC_ErrorCallback(NULL, &empty_cb0); /* NULL handle */
  }
  VALID_CHECK_RESULT();

  VALID_STORE_CONTEXT(context);
  if (AssertFailedCounterExpected == assert_failed_counter_previous)
  {
    AssertFailedCounterExpected++;
    HSP_HW_IF_RegisterTSC_ErrorCallback(&hw_if_ctx, NULL); /* NULL callback */
  }
  VALID_CHECK_RESULT();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
{
  if (AssertFailedCounter != AssertFailedCounterExpected)
  {
    VALIDATION_CHECK_FAIL_GOTO(__LINE__, __goto_end);
  }
  assert_failed_counter_previous = AssertFailedCounterExpected;
}

__goto_end:
  ValidCheckRunning = VALID_DEFAULT_CHECK;

#else
  VALIDATION_TEST_UNTESTABLE_RUNTIME("USE_HSP_ASSERT_DBG_PARAM is Disabled");
  return VALIDATION_RETURN_TEST_SKIPPED;

#endif /* USE_HSP_ASSERT_DBG_PARAM */

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

static void empty_cb0(void *p_mw_ctx)
{}

static void empty_cb1(void *p_mw_ctx, uint32_t value)
{}

static void empty_cb2(void *p_mw_ctx, uint32_t value1, uint32_t value2)
{}

#if defined(STM32U3C5xx) || defined(STM32U3B5xx)
static void empty_error_cb(void *p_mw_ctx, uint32_t value1, uint32_t value2, uint32_t value3)
{}
#else
static void empty_error_cb(void *p_mw_ctx, uint32_t error_status, uint32_t value1, uint32_t value2)
{}
#endif /* STM32U3C5xx, STM32U3B5xx */