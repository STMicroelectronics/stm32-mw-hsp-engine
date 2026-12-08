/**
  ******************************************************************************
  * @file    mw_hsp_valid_bram.c
  * @author  GPM Application Team
  * @brief   This file contains the HSP Engine functional validation functions
  *          for the BRAM management.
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
#include "mw_hsp_valid_bram.h"
#include "mw_hsp_valid_hsp1.h"

#include "hsp_bram.h"
#include "hsp_core.h"

/* Private constants ---------------------------------------------------------*/
#define BRAM_MALLOC_DEFAULT_WORDS        4U
#define BRAM_MALLOC_PERSISTENT_WORDS     3U
#define BRAM_FIR_NB_TAPS                 8U
#define BRAM_FIR_NB_SAMPLES              16U
#define BRAM_FIR_DECIMATE_NB_TAPS        12U
#define BRAM_FIR_DECIMATE_NB_SAMPLES     24U
#define BRAM_FIR_DECIMATE_FACTOR         3U
#define BRAM_BIQUAD_DF1_NB_STAGES        2U
#define BRAM_BIQUAD_DF2T_NB_STAGES       3U
#define BRAM_LMS_NB_TAPS                 10U
#define BRAM_IIR_LATTICE_NB_STAGES       5U
#define BRAM_IIR_DF1_NB_STAGES           3U

/* Private typedef -----------------------------------------------------------*/
typedef enum
{
  MW_HSP_VALID_BRAM_STATE_API_FIR = 0,
  MW_HSP_VALID_BRAM_STATE_API_FIR_DECIMATE,
  MW_HSP_VALID_BRAM_STATE_API_BIQUAD_DF1,
  MW_HSP_VALID_BRAM_STATE_API_BIQUAD_DF2T,
  MW_HSP_VALID_BRAM_STATE_API_LMS,
  MW_HSP_VALID_BRAM_STATE_API_IIR_LATTICE,
  MW_HSP_VALID_BRAM_STATE_API_IIR_DF1,
#if defined(__HSP_DMA__)
  MW_HSP_VALID_BRAM_STATE_API_IIR_4P4Z,
#endif /* __HSP_DMA__ */
  MW_HSP_VALID_BRAM_STATE_API_IIR_3P3Z,
  MW_HSP_VALID_BRAM_STATE_API_IIR_2P2Z
} mw_hsp_valid_bram_state_api_t;

/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_BRAM_InitContext(hsp_engine_context_t *hmw);
static void MW_HSP_VALID_BRAM_DeInitContext(hsp_engine_context_t *hmw);
static uint32_t MW_HSP_VALID_BRAM_TestAllocationApis(void);
static uint32_t MW_HSP_VALID_BRAM_TestAccessControlApis(void);
static uint32_t MW_HSP_VALID_BRAM_TestStateBufferApi(mw_hsp_valid_bram_state_api_t api_to_test);

/* Exported functions --------------------------------------------------------*/
/**
  * @brief Check the BRAM public APIs
  * @par Test Description
  *  - Check the generic BRAM allocation APIs
  *  - Check the filter state allocation APIs
  *  - Check the BRAM conflict counter and arbitration APIs
  *  - Check the default allocation hook behavior
  * @par Required Preconditions
  * None
  * @par Expected Results
  *   The BRAM APIs must return coherent results
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_VALID_Test_BRAM_Malloc(void)
{
  if (MW_HSP_VALID_BRAM_TestAllocationApis() != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_FIR) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_FIR_DECIMATE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_BIQUAD_DF1) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_BIQUAD_DF2T) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_LMS) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_IIR_LATTICE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_IIR_DF1) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

#if defined(__HSP_DMA__)
  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_IIR_4P4Z) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
#endif /* __HSP_DMA__ */

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_IIR_3P3Z) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestStateBufferApi(MW_HSP_VALID_BRAM_STATE_API_IIR_2P2Z) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (MW_HSP_VALID_BRAM_TestAccessControlApis() != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  return VALIDATION_RETURN_TEST_DONE;
}

/* Private functions ---------------------------------------------------------*/
static uint32_t MW_HSP_VALID_BRAM_InitContext(hsp_engine_context_t *hmw)
{
  hal_hsp_handle_t *hhsp;

  hhsp = mw_hsp_valid_hsp1_hal_init();
  if (hhsp == NULL)
  {
    return 1U;
  }

  if (HSP_CORE_Init(hmw, hhsp) != HSP_CORE_OK)
  {
    mw_hsp_valid_hsp1_hal_deinit();
    return 1U;
  }

  return 0U;
}

static void MW_HSP_VALID_BRAM_DeInitContext(hsp_engine_context_t *hmw)
{
  HSP_CORE_DeInit(hmw);
  mw_hsp_valid_hsp1_hal_deinit();
}

static uint32_t MW_HSP_VALID_BRAM_TestAllocationApis(void)
{
  hsp_engine_context_t hmw;
  uint32_t remaining_default_words;
  uint32_t remaining_persistent_words;
  uint32_t free_default_before;
  uint32_t free_persistent_before;
  uint32_t free_default_after_default_alloc;
  uint32_t free_persistent_after_default_alloc;
  uint32_t free_default_after_persistent_alloc;
  uint32_t free_persistent_after_persistent_alloc;
  uint32_t pop_value;
  uint32_t hook_status;
  void *default_addr;
  void *limit_default_addr;
  void *limit_persistent_addr;
  void *persistent_addr;
  uint32_t test_status = 1U;

  pop_value = 0U;
  default_addr = NULL;
  limit_default_addr = NULL;
  limit_persistent_addr = NULL;
  persistent_addr = NULL;

  if (MW_HSP_VALID_BRAM_InitContext(&hmw) != 0U)
  {
    return 1U;
  }

  /* Read the initial free sizes to establish the reference state before any BRAM allocation. */
  free_default_before = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  free_persistent_before = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_PERSISTENT);
  if ((free_default_before == 0U) || (free_persistent_before == 0U))
  {
    goto end;
  }

  /* Allocate in the default BRAM area and verify that only the global free size decreases. */
  default_addr = HSP_BRAM_Malloc(&hmw, BRAM_MALLOC_DEFAULT_WORDS, HSP_BRAM_ALLOCATION_DEFAULT);
  if (default_addr == NULL)
  {
    goto end;
  }

  free_default_after_default_alloc = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  free_persistent_after_default_alloc = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_PERSISTENT);
  if ((free_default_after_default_alloc != (free_default_before - BRAM_MALLOC_DEFAULT_WORDS))
      || (free_persistent_after_default_alloc != free_persistent_before))
  {
    goto end;
  }

  /* Allocate in the persistent BRAM area and verify that both the total and persistent free sizes decrease. */
  persistent_addr = HSP_BRAM_Malloc(&hmw, BRAM_MALLOC_PERSISTENT_WORDS, HSP_BRAM_ALLOCATION_PERSISTENT);
  if (persistent_addr == NULL)
  {
    goto end;
  }

  free_default_after_persistent_alloc = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  free_persistent_after_persistent_alloc = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_PERSISTENT);
  if ((free_default_after_persistent_alloc != (free_default_after_default_alloc - BRAM_MALLOC_PERSISTENT_WORDS))
      || (free_persistent_after_persistent_alloc != (free_persistent_before - BRAM_MALLOC_PERSISTENT_WORDS)))
  {
    goto end;
  }

  /* Program a pointer-of-pointer with the allocated address and verify that the value is written unchanged. */
  if (HSP_BRAM_SetPopAddress(&hmw, &pop_value, (uint32_t)(uintptr_t)persistent_addr) != HSP_CORE_OK)
  {
    goto end;
  }

  if (pop_value != (uint32_t)(uintptr_t)persistent_addr)
  {
    goto end;
  }

  /* Call the weak allocation hook and verify that the default implementation reports no error. */
  hook_status = HSP_BRAM_AllocateHook(&hmw);
  if (hook_status != 0U)
  {
    goto end;
  }

  /* Exhaust the persistent area, then verify that one extra persistent allocation is rejected. */
  remaining_persistent_words = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_PERSISTENT);
  if (remaining_persistent_words > 0U)
  {
    limit_persistent_addr = HSP_BRAM_Malloc(&hmw, remaining_persistent_words, HSP_BRAM_ALLOCATION_PERSISTENT);
    if (limit_persistent_addr == NULL)
    {
      goto end;
    }
  }

  if (HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_PERSISTENT) != 0U)
  {
    goto end;
  }

  if (HSP_BRAM_Malloc(&hmw, 1U, HSP_BRAM_ALLOCATION_PERSISTENT) != NULL)
  {
    goto end;
  }

  /* Exhaust the remaining global BRAM area, then verify that one extra default allocation is rejected. */
  remaining_default_words = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  if (remaining_default_words > 0U)
  {
    limit_default_addr = HSP_BRAM_Malloc(&hmw, remaining_default_words, HSP_BRAM_ALLOCATION_DEFAULT);
    if (limit_default_addr == NULL)
    {
      goto end;
    }
  }

  if (HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT) != 0U)
  {
    goto end;
  }

  if (HSP_BRAM_Malloc(&hmw, 1U, HSP_BRAM_ALLOCATION_DEFAULT) != NULL)
  {
    goto end;
  }

  test_status = 0U;

end:
  MW_HSP_VALID_BRAM_DeInitContext(&hmw);
  return test_status;
}

static uint32_t MW_HSP_VALID_BRAM_TestAccessControlApis(void)
{
  hsp_engine_context_t hmw;
  const hsp_bram_arbitration_t arbitration_modes[] = {
    HSP_BRAM_ARBITRATION_LATENCY_16_CYCLES,
    HSP_BRAM_ARBITRATION_LATENCY_8_CYCLES,
    HSP_BRAM_ARBITRATION_LATENCY_4_CYCLES
  };
  uint32_t counter_value;
  uint32_t index;
  uint32_t test_status = 1U;

  if (MW_HSP_VALID_BRAM_InitContext(&hmw) != 0U)
  {
    return 1U;
  }

  if (HSP_BRAM_EnableConflictAccessCounter(&hmw) != HSP_CORE_OK)
  {
    goto end;
  }

  counter_value = HSP_BRAM_GetConflictAccessCounter(&hmw);
  UNUSED(counter_value);

  if (HSP_BRAM_DisableConflictAccessCounter(&hmw) != HSP_CORE_OK)
  {
    goto end;
  }

  for (index = 0U; index < (sizeof(arbitration_modes) / sizeof(arbitration_modes[0])); index++)
  {
    if (HSP_BRAM_SetBandwidthArbitration(&hmw, arbitration_modes[index]) != HSP_CORE_OK)
    {
      goto end;
    }

    if (HSP_BRAM_GetBandwidthArbitration(&hmw) != arbitration_modes[index])
    {
      goto end;
    }
  }

  test_status = 0U;

end:
  MW_HSP_VALID_BRAM_DeInitContext(&hmw);
  return test_status;
}

static uint32_t MW_HSP_VALID_BRAM_TestStateBufferApi(mw_hsp_valid_bram_state_api_t api_to_test)
{
  hsp_engine_context_t hmw;
  hsp_filter_state_identifier_t state_id = 0U;
  uint32_t free_before;
  uint32_t free_after;
  uint32_t test_status = 1U;

  if (MW_HSP_VALID_BRAM_InitContext(&hmw) != 0U)
  {
    return 1U;
  }

  free_before = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  if (free_before == 0U)
  {
    goto end;
  }

  switch (api_to_test)
  {
    case MW_HSP_VALID_BRAM_STATE_API_FIR:
      state_id = HSP_BRAM_MallocStateBuffer_Fir(&hmw, BRAM_FIR_NB_TAPS, BRAM_FIR_NB_SAMPLES,
                                                HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_FIR_DECIMATE:
      state_id = HSP_BRAM_MallocStateBuffer_FirDecimate(&hmw,
                                                        BRAM_FIR_DECIMATE_NB_TAPS,
                                                        BRAM_FIR_DECIMATE_NB_SAMPLES,
                                                        BRAM_FIR_DECIMATE_FACTOR,
                                                        HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_BIQUAD_DF1:
      state_id = HSP_BRAM_MallocStateBuffer_BiquadCascadeDf1(&hmw,
                                                             BRAM_BIQUAD_DF1_NB_STAGES,
                                                             HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_BIQUAD_DF2T:
      state_id = HSP_BRAM_MallocStateBuffer_BiquadCascadeDf2t(&hmw,
                                                              BRAM_BIQUAD_DF2T_NB_STAGES,
                                                              HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_LMS:
      state_id = HSP_BRAM_MallocStateBuffer_Lms(&hmw, BRAM_LMS_NB_TAPS, HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_IIR_LATTICE:
      state_id = HSP_BRAM_MallocStateBuffer_IirLattice(&hmw,
                                                       BRAM_IIR_LATTICE_NB_STAGES,
                                                       HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_IIR_DF1:
      state_id = HSP_BRAM_MallocStateBuffer_IirDf1(&hmw, BRAM_IIR_DF1_NB_STAGES, HSP_BRAM_ALLOCATION_DEFAULT);
      break;

#if defined(__HSP_DMA__)
    case MW_HSP_VALID_BRAM_STATE_API_IIR_4P4Z:
      state_id = HSP_BRAM_MallocStateBuffer_Iir4p4z(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
      break;
#endif /* __HSP_DMA__ */

    case MW_HSP_VALID_BRAM_STATE_API_IIR_3P3Z:
      state_id = HSP_BRAM_MallocStateBuffer_Iir3p3z(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    case MW_HSP_VALID_BRAM_STATE_API_IIR_2P2Z:
      state_id = HSP_BRAM_MallocStateBuffer_Iir2p2z(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
      break;

    default:
      goto end;
  }

  free_after = HSP_BRAM_GetFreeSize(&hmw, HSP_BRAM_ALLOCATION_DEFAULT);
  if ((state_id == 0U) || (free_after >= free_before))
  {
    goto end;
  }

  test_status = 0U;

end:
  MW_HSP_VALID_BRAM_DeInitContext(&hmw);
  return test_status;
}
