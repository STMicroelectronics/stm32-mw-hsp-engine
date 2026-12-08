/**
  ******************************************************************************
  * @file    mw_hsp_valid_init.c
  * @author  GPM Application Team
  * @brief   This file contains the HAL HSP functional validation functions.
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
#include "mw_hsp_valid_e_stmemcpy.h"
#include "hsp_memcpy.h"

/* Private constants ---------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define BUFFER_SIZE  32U
#define ALIGNED_COPY_SIZE  (BUFFER_SIZE - 2U)
#define SAME_OFFSET_COPY_SIZE  (BUFFER_SIZE - 3U)
#define DIFFERENT_OFFSET_COPY_SIZE  (BUFFER_SIZE - 4U)
#define SMALL_COPY_DST_OFFSET  2U
#define SMALL_COPY_SRC_OFFSET  1U
#define OVERLAP_COPY_OFFSET  4U
#define OVERLAP_COPY_SIZE  16U
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static uint32_t compare_buffers(const uint8_t *buf1, const uint8_t *buf2, uint32_t size);
static void fill_buffer(uint8_t *buffer, uint32_t size, uint8_t seed);
static uint32_t check_copy_result(const uint8_t *dst,
                                  const uint8_t *dst_init,
                                  uint32_t dst_offset,
                                  const uint8_t *src,
                                  uint32_t src_offset,
                                  uint32_t copy_size,
                                  uint32_t buffer_size);

/* Exported functions --------------------------------------------------------*/
/**
  * @brief HSP Engine stm32_hsp_memcpy test.
  * @par Test Description
  *  The main objective of this test is to check that stm32_hsp_memcpy correctly handles
  *  aligned copies, unaligned copies, small sizes, no-op cases and overlapping buffers.
  * @par Required Preconditions
  *  None
  * @par Expected Results
  *  The copy operations must reproduce the expected source data and preserve the untouched
  *  buffer areas for all tested cases.
  * @par SRS Requirement IDs
  *  None
  * @par Configuration Reference
  *  CF1, CF2
  * @par Called functions
  *  stm32_hsp_memcpy, fill_buffer, compare_buffers, check_copy_result
  * @retval
  *  0: Test passed
  *  Value different from 0: Test failed
  */
uint32_t MW_HSP_E_Test_ST_Memcpy(void)
{
  uint8_t ref_buffer[BUFFER_SIZE] = {
    0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF1,
    0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0x10,
    0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE, 0x21,
    0x43, 0x65, 0x87, 0xA9, 0xCB, 0xED, 0x1F, 0x3E
  };
  uint8_t dst[BUFFER_SIZE];
  uint8_t dst_init[BUFFER_SIZE];
  uint8_t overlap_buffer[BUFFER_SIZE];
  uint8_t expected_overlap_buffer[BUFFER_SIZE];
  void *p_ret;
  uint32_t size;

  /*-- Test aligned 32-bit -------------------------------------------------------------------------------------------*/
  /*  - Verify the standard aligned path.                                                                             */
  /*  - The copied range must match the source and the trailing bytes must remain unchanged.                          */
  /*------------------------------------------------------------------------------------------------------------------*/
  /* Initialize the destination with a known pattern to detect unexpected writes outside the copied range. */
  fill_buffer(dst, BUFFER_SIZE, 0xA5U);
  /* Keep a reference image of the initial destination state for unchanged-area checks. */
  fill_buffer(dst_init, BUFFER_SIZE, 0xA5U);
  /* Copy an aligned block; only the first ALIGNED_COPY_SIZE bytes of dst must be updated from ref_buffer. */
  p_ret = stm32_hsp_memcpy(dst, ref_buffer, ALIGNED_COPY_SIZE);
  if (p_ret != dst)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  if (check_copy_result(dst, dst_init, 0U, ref_buffer, 0U, ALIGNED_COPY_SIZE, BUFFER_SIZE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /*-- Test unaligned buffers with the same offset -------------------------------------------------------------------*/
  /*  - Verify the optimized path when source and destination are both unaligned but share the same 32-bit offset.    */
  /*------------------------------------------------------------------------------------------------------------------*/
  /* Initialize the destination with a known pattern to detect writes before or after the copied range. */
  fill_buffer(dst, BUFFER_SIZE, 0x5AU);
  /* Keep the initial destination pattern to verify that untouched bytes remain unchanged. */
  fill_buffer(dst_init, BUFFER_SIZE, 0x5AU);
  /* Copy from ref_buffer + 1 to dst + 1; the SAME_OFFSET_COPY_SIZE bytes must be reproduced exactly. */
  stm32_hsp_memcpy(dst + 1, ref_buffer + 1, SAME_OFFSET_COPY_SIZE);
  if (check_copy_result(dst, dst_init, 1U, ref_buffer, 1U, SAME_OFFSET_COPY_SIZE, BUFFER_SIZE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /*-- Test unaligned buffers with different offsets -----------------------------------------------------------------*/
  /*  - Verify the fallback path when source and destination are unaligned with different offsets.                    */
  /*------------------------------------------------------------------------------------------------------------------*/
  /* Initialize the destination with a known pattern to catch any corruption outside the target slice. */
  fill_buffer(dst, BUFFER_SIZE, 0x3CU);
  /* Keep the initial destination state to compare the non-copied prefix and suffix. */
  fill_buffer(dst_init, BUFFER_SIZE, 0x3CU);
  /* Copy from ref_buffer + 2 to dst + 1; the DIFFERENT_OFFSET_COPY_SIZE bytes must be copied without touching the rest. */
  stm32_hsp_memcpy(dst + 1, ref_buffer + 2, DIFFERENT_OFFSET_COPY_SIZE);
  if (check_copy_result(dst, dst_init, 1U, ref_buffer, 2U, DIFFERENT_OFFSET_COPY_SIZE, BUFFER_SIZE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /*-- Test small sizes handled byte per byte ------------------------------------------------------------------------*/
  /*  - Verify the byte-per-byte path used for sizes smaller than 4 bytes.                                            */
  /*  - Each iteration must only update the requested number of bytes.                                                */
  /*------------------------------------------------------------------------------------------------------------------*/
  for (size = 1U; size < 4U; size++)
  {
    /* Initialize the destination with a known pattern before each short copy attempt. */
    fill_buffer(dst, BUFFER_SIZE, (uint8_t)(0x30U + size));
    /* Keep the initial destination pattern for unchanged-area verification after the short copy. */
    fill_buffer(dst_init, BUFFER_SIZE, (uint8_t)(0x30U + size));
    /* Copy size bytes from ref_buffer + 1 to dst + 2; only this narrow range must be modified. */
    p_ret = stm32_hsp_memcpy(dst + SMALL_COPY_DST_OFFSET, ref_buffer + SMALL_COPY_SRC_OFFSET, size);
    if (p_ret != (void *)(dst + SMALL_COPY_DST_OFFSET))
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
    if (check_copy_result(dst,
                          dst_init,
                          SMALL_COPY_DST_OFFSET,
                          ref_buffer,
                          SMALL_COPY_SRC_OFFSET,
                          size,
                          BUFFER_SIZE) != 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

  /*-- Test zero-size copy -------------------------------------------------------------------------------------------*/
  /*  - Verify the zero-length no-op case. The destination buffer must remain strictly identical.                     */
  /*------------------------------------------------------------------------------------------------------------------*/
  /* Initialize the destination with a known pattern to prove that a zero-length copy performs no write. */
  fill_buffer(dst, BUFFER_SIZE, 0xC3U);
  /* Keep the initial destination state as the expected full-buffer result after the no-op call. */
  fill_buffer(dst_init, BUFFER_SIZE, 0xC3U);
  /* Request a zero-byte copy; dst must remain unchanged even though source and destination pointers are valid. */
  p_ret = stm32_hsp_memcpy(dst + 1, ref_buffer + 2, 0U);
  if (p_ret != (void *)(dst + 1))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  if (compare_buffers(dst, dst_init, BUFFER_SIZE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /*-- Test copy with identical source and destination ---------------------------------------------------------------*/
  /*  - Verify the self-copy no-op case. When source and destination are identical, the buffer must remain unchanged. */
  /*------------------------------------------------------------------------------------------------------------------*/
  /* Initialize the destination with a known pattern before exercising the self-copy path. */
  fill_buffer(dst, BUFFER_SIZE, 0x96U);
  /* Keep the initial destination state as the expected result because self-copy must not alter the buffer. */
  fill_buffer(dst_init, BUFFER_SIZE, 0x96U);
  /* Copy from dst + 4 to the same dst + 4 address; the call must behave as a no-op. */
  p_ret = stm32_hsp_memcpy(dst + 4, dst + 4, OVERLAP_COPY_SIZE);
  if (p_ret != (void *)(dst + 4))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  if (compare_buffers(dst, dst_init, BUFFER_SIZE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /*-- Test overlapping buffers when destination is inside the source range ------------------------------------------*/
  /*  - Verify the overlap-safe backward copy path. When destination lies inside the source range,                    */
  /*    the copied data must match a memmove-like result.                                                             */
  /*  - Source is overlap_buffer[0..15] and destination is overlap_buffer[4..19]. The test checks that bytes 4..19    */
  /*    receive the original bytes 0..15, without corrupting data because of the overlap.                             */
  /*------------------------------------------------------------------------------------------------------------------*/
  /* Initialize the overlapping buffer with a known pattern before the in-place overlapping copy. */
  fill_buffer(overlap_buffer, BUFFER_SIZE, 0x11U);
  for (size = 0U; size < BUFFER_SIZE; size++)
  {
    expected_overlap_buffer[size] = overlap_buffer[size];
  }

  for (size = 0U; size < OVERLAP_COPY_SIZE; size++)
  {
    expected_overlap_buffer[OVERLAP_COPY_OFFSET + size] = overlap_buffer[size];
  }

  /* Copy 16 bytes from overlap_buffer[0..15] to overlap_buffer[4..19]; the result must be identical to a memmove. */
  p_ret = stm32_hsp_memcpy(overlap_buffer + OVERLAP_COPY_OFFSET, overlap_buffer, OVERLAP_COPY_SIZE);
  if (p_ret != (void *)(overlap_buffer + OVERLAP_COPY_OFFSET))
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  if (compare_buffers(overlap_buffer, expected_overlap_buffer, BUFFER_SIZE) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

static uint32_t compare_buffers(const uint8_t *buf1, const uint8_t *buf2, uint32_t size)
{
  uint32_t i;

  for (i = 0U; i < size; i++)
  {
    if (buf1[i] != buf2[i])
    {
      return 1U;
    }
  }

  return 0U;
}

static void fill_buffer(uint8_t *buffer, uint32_t size, uint8_t seed)
{
  uint32_t i;
  uint8_t value = seed;

  for (i = 0U; i < size; i++)
  {
    buffer[i] = value;
    value = (uint8_t)(value + 0x13U);
  }
}

static uint32_t check_copy_result(const uint8_t *dst,
                                  const uint8_t *dst_init,
                                  uint32_t dst_offset,
                                  const uint8_t *src,
                                  uint32_t src_offset,
                                  uint32_t copy_size,
                                  uint32_t buffer_size)
{
  uint32_t tail_size;

  if (compare_buffers(dst + dst_offset, src + src_offset, copy_size) != 0U)
  {
    return 1U;
  }

  if ((dst_offset > 0U) && (compare_buffers(dst, dst_init, dst_offset) != 0U))
  {
    return 1U;
  }

  tail_size = buffer_size - (dst_offset + copy_size);
  if ((tail_size > 0U)
      && (compare_buffers(dst + dst_offset + copy_size,
                          dst_init + dst_offset + copy_size,
                          tail_size) != 0U))
  {
    return 1U;
  }

  return 0U;
}