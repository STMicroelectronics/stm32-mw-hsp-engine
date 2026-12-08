/**
  ******************************************************************************
  * @file    mw_hsp_valid_stream_buffer.c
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
#include <stdlib.h>

#include "mw_hsp_valid.h"
#include "mw_hsp_valid_hsp1.h"
#include "mw_hsp_valid_f_stream_buffer.h"

#include "hsp_core.h"
#include "hsp_bram.h"
#include "hsp_proclist.h"

/* Private constants ---------------------------------------------------------*/
#define VALID_HSP_TIMEOUT_MS  50U  /* timeout in millisecond */
#define HSP_SEQ_PL_ID_STREAM_RX  HSP_SEQ_EVENT_1
#define HSP_SEQ_PL_ID_STREAM0_TX  HSP_SEQ_EVENT_1
#define HSP_SEQ_PL_ID_STREAM1_TX  HSP_SEQ_EVENT_2
#define HSP_SEQ_PL_ID_STREAM2_TX  HSP_SEQ_EVENT_3
#define HSP_SEQ_PL_ID_STREAM3_TX  HSP_SEQ_EVENT_4


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE  250U
#define HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE  21U
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
const float32_t input_signal_samples[HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE] = {
  -1.0f, -2.0f, -3.0f, -4.0f, -5.0f, -6.0f, -7.0f, -8.0f, -9.0f, -10.0f,
  -11.0f, -12.0f, -13.0f, -14.0f, -15.0f, -16.0f, -17.0f, -18.0f, -19.0f, -20.0f,
  -21.0f, -22.0f, -23.0f, -24.0f, -25.0f, -26.0f, -27.0f, -28.0f, -29.0f, -30.0f,
  -31.0f, -32.0f, -33.0f, -34.0f, -35.0f, -36.0f, -37.0f, -38.0f, -39.0f, -40.0f,
  -41.0f, -42.0f, -43.0f, -44.0f, -45.0f, -46.0f, -47.0f, -48.0f, -49.0f, -50.0f,
  -51.0f, -52.0f, -53.0f, -54.0f, -55.0f, -56.0f, -57.0f, -58.0f, -59.0f, -60.0f,
  -61.0f, -62.0f, -63.0f, -64.0f, -65.0f, -66.0f, -67.0f, -68.0f, -69.0f, -70.0f,
  -71.0f, -72.0f, -73.0f, -74.0f, -75.0f, -76.0f, -77.0f, -78.0f, -79.0f, -80.0f,
  -81.0f, -82.0f, -83.0f, -84.0f, -85.0f, -86.0f, -87.0f, -88.0f, -89.0f, -90.0f,
  -91.0f, -92.0f, -93.0f, -94.0f, -95.0f, -96.0f, -97.0f, -98.0f, -99.0f, -100.0f,
  -101.0f, -102.0f, -103.0f, -104.0f, -105.0f, -106.0f, -107.0f, -108.0f, -109.0f, -110.0f,
  -111.0f, -112.0f, -113.0f, -114.0f, -115.0f, -116.0f, -117.0f, -118.0f, -119.0f, -120.0f,
  -121.0f, -122.0f, -123.0f, -124.0f, -125.0f, -126.0f, -127.0f, -128.0f, -129.0f, -130.0f,
  -131.0f, -132.0f, -133.0f, -134.0f, -135.0f, -136.0f, -137.0f, -138.0f, -139.0f, -140.0f,
  -141.0f, -142.0f, -143.0f, -144.0f, -145.0f, -146.0f, -147.0f, -148.0f, -149.0f, -150.0f,
  -151.0f, -152.0f, -153.0f, -154.0f, -155.0f, -156.0f, -157.0f, -158.0f, -159.0f, -160.0f,
  -161.0f, -162.0f, -163.0f, -164.0f, -165.0f, -166.0f, -167.0f, -168.0f, -169.0f, -170.0f,
  -171.0f, -172.0f, -173.0f, -174.0f, -175.0f, -176.0f, -177.0f, -178.0f, -179.0f, -180.0f,
  -181.0f, -182.0f, -183.0f, -184.0f, -185.0f, -186.0f, -187.0f, -188.0f, -189.0f, -190.0f,
  -191.0f, -192.0f, -193.0f, -194.0f, -195.0f, -196.0f, -197.0f, -198.0f, -199.0f, -200.0f,
  -201.0f, -202.0f, -203.0f, -204.0f, -205.0f, -206.0f, -207.0f, -208.0f, -209.0f, -210.0f,
  -211.0f, -212.0f, -213.0f, -214.0f, -215.0f, -216.0f, -217.0f, -218.0f, -219.0f, -220.0f,
  -221.0f, -222.0f, -223.0f, -224.0f, -225.0f, -226.0f, -227.0f, -228.0f, -229.0f, -230.0f,
  -231.0f, -232.0f, -233.0f, -234.0f, -235.0f, -236.0f, -237.0f, -238.0f, -239.0f, -240.0f,
  -241.0f, -242.0f, -243.0f, -244.0f, -245.0f, -246.0f, -247.0f, -248.0f, -249.0f, -250.0f
};

uint32_t a_output_data[HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE] = {0xFFFFU};

uint32_t *p_hsp_bram_rsrc_plcall;
float32_t *p_hsp_bram_rsrc_buff_out;
uint32_t *p_hsp_bram_rsrc_pop_out;

uint32_t volatile stream_buffer_cplt;


/* Private function prototypes -----------------------------------------------*/
static uint32_t MW_HSP_VALID_StreamBuffer_BRAM_Allocate(hsp_engine_context_t *hmw);
static uint32_t MW_HSP_VALID_Record_PL_StreamRX(hsp_engine_context_t *hmw);
static uint32_t MW_HSP_VALID_Record_PL_StreamTX(hsp_engine_context_t *hmw, uint32_t pl_id);

typedef struct
{
  uint32_t pl_id;
  uint32_t stream_buffer_id;
  uint32_t trgo_id;
} MW_HSP_VALID_StreamTX_DMA_Config_t;

//static uint32_t MW_HSP_VALID_StreamTX_DMA_RunCase(hsp_engine_context_t *hmw,
//                                                  const MW_HSP_VALID_StreamTX_DMA_Config_t *p_config);

void stream_write_cplt_cb(void *p_mw_ctx, uint32_t value);
void stream_read_cplt_cb(void *p_mw_ctx, uint32_t value);
#if defined(STM32U3C5xx) || defined(STM32U3B5xx)
void hsp_error_cb(void *p_mw_ctx, uint32_t value1, uint32_t value2, uint32_t value3);
#else
void hsp_error_cb(void *p_mw_ctx, uint32_t error_status, uint32_t value1, uint32_t value2);
#endif /* STM32U3C5, STM32U3B5, ... */


/* Exported functions --------------------------------------------------------*/
/**
  * @brief Check the enable/disable of STREAM Buffer Integer 2 Float conversion
  * @par Test Description
  *   - Check the MW enable/disable as expected the Int2Float feature of HSP STREAM
  * @par Expected Results
  *   HSP_SEQ_STREAM_EnableIntToFloat must enable the feature as expected
  *   HSP_SEQ_STREAM_DisableIntToFloat must disable the feature as expected
  * @par Required Preconditions
  *  None
  * @par Test Hardware Connection
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_15
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_Stream_Int2Float(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the Int2Float conversion */
  if (HSP_SEQ_STREAM_EnableIntToFloat(&hhspmw) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
#if defined(USE_HAL_HSP_CUBE1_LEGACY)
    HSP_TypeDef *hsp_instance = (HSP_TypeDef *)(hhsp->Instance);
#else
  HSP_TypeDef *hsp_instance = (HSP_TypeDef *)(hhsp->instance);
#endif /* USE_HAL_HSP_CUBE1_LEGACY */
  if (STM32_IS_BIT_SET(hsp_instance->BUFFCFGR, HSP_BUFFCFGR_I2FEN) == 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Disable the Int2Float conversion */
  if (HSP_SEQ_STREAM_DisableIntToFloat(&hhspmw) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (STM32_IS_BIT_SET(hsp_instance->BUFFCFGR, HSP_BUFFCFGR_I2FEN) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief Check the STREAM Buffer in RX mode
  * @par Test Description
  *  - Check the STREAM Buffer receive path in a nominal MW processing scenario
  *  - Check that the input samples are transferred to HSP and processed through the recorded RX processing list
  * @par Expected Results
  *  The MW initialization and STREAM RX execution must complete successfully
  *  The output buffer must contain the expected processed samples
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_06, REQ_HSP_PROCLIST_07, REQ_HSP_PROCLIST_08, REQ_HSP_NOTIF_04
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_Stream_RX(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Allocate resources in HSP BRAMAB */
  if (MW_HSP_VALID_StreamBuffer_BRAM_Allocate(&hhspmw) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Record the Processing List triggered by the STREAM Buffer */
  if (MW_HSP_VALID_Record_PL_StreamRX(&hhspmw) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Stream Buffer Write Complete Callback */
  if (HSP_SEQ_RegisterStreamBufferWriteCpltCallback(&hhspmw, stream_write_cplt_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Reset the counters */
  *p_hsp_bram_rsrc_plcall = 0U; 
  stream_buffer_cplt = 0U;

  /* Set the Pointer of Pointer to the Buffer Output */
  *p_hsp_bram_rsrc_pop_out = (uint32_t) p_hsp_bram_rsrc_buff_out;
  memset(p_hsp_bram_rsrc_buff_out, 0U, HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE * sizeof(float32_t));
  if (HSP_SEQ_STREAM_Buffer_Start(&hhspmw, HSP_SEQ_STREAM_BUFFER_0, (int32_t *)input_signal_samples, HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE) != HSP_CORE_OK)
  {
    return 1;
  }

  /* Enable the HSP Event linked to the PL Buffer capabilities */
  /* The enable should be done after Start_IT to allow to start all StreamBuffers at the same time */
  if (HSP_SEQ_EVENT_Enable(&hhspmw, HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_STREAM_RX)) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the HSP Stream Buffer capabilities */
  /* The enable should be done after Start_IT to allow to start all StreamBuffers at the same time */
  if (HSP_SEQ_STREAM_Enable(&hhspmw) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Wait until all samples are transfer to HSP with the STREAM Buffer Interface */
  while(stream_buffer_cplt == 0U);

  /* Disable the HSP Stream Buffer capabilities to avoid any OVR/UDR error */
  if (HSP_SEQ_STREAM_Disable(&hhspmw) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* ----- Check the results -----*/
  uint32_t error = 0U;
  for (uint32_t idx = 0; idx < HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE; idx++)
  {
    if (p_hsp_bram_rsrc_buff_out[idx] != fabs(input_signal_samples[idx]))
    {
      error++;
    }
  }

  if (error > 0)
  {
    return 1;
  }

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief Check the STREAM Buffer in TX mode
  * @par Test Description
  *  - Check the STREAM Buffer transmit path in a nominal MW processing scenario
  *  - Check that the processed samples are transferred back from HSP through the TX buffer
  * @par Expected Results
  *  The MW initialization and STREAM TX execution must complete successfully
  *  The transmitted output samples must match the expected processed data
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_06, REQ_HSP_PROCLIST_07, REQ_HSP_PROCLIST_08, REQ_HSP_NOTIF_02, REQ_HSP_NOTIF_05
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_Stream_TX(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
#if defined(USE_HSP_ENGINE_TIMESTAMPCAPTURE) && (USE_HSP_ENGINE_TIMESTAMPCAPTURE == 1)
  hsp_engine_hw_ctx.hdma_tsc = hsp_tsc_get_dma_handle();
#endif /* USE_HSP_ENGINE_TIMESTAMPCAPTURE */
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Allocate resources in HSP BRAMAB */
  if (MW_HSP_VALID_StreamBuffer_BRAM_Allocate(&hhspmw) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Record the Processing List triggered by the STREAM Buffer */
  if (MW_HSP_VALID_Record_PL_StreamTX(&hhspmw, HSP_SEQ_PL_ID_STREAM1_TX) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  if (HSP_CORE_RegisterErrorCallback(&hhspmw, hsp_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Register the Stream Buffer Write Complete Callback */
  if (HSP_SEQ_RegisterStreamBufferReadCpltCallback(&hhspmw, stream_read_cplt_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Reset the counters */
  *p_hsp_bram_rsrc_plcall = 0U;
  stream_buffer_cplt = 0U;

  if (HSP_SEQ_STREAM_Buffer_Start(&hhspmw, HSP_SEQ_STREAM_BUFFER_1, (int32_t *)a_output_data, HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE) != HSP_CORE_OK)
  {
    return 1;
  }

  /* Enable the HSP Event linked to the PL Buffer capabilities */
  /* The enable should be done after Start_IT to allow to start all StreamBuffers at the same time */
  if (HSP_SEQ_EVENT_Enable(&hhspmw, HSP_SEQ_EVENT_ID_TO_BITMASK(HSP_SEQ_PL_ID_STREAM1_TX)) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Enable the HSP Stream Buffer capabilities */
  /* The enable should be done after Start_IT to allow to start all StreamBuffers at the same time */
  if (HSP_SEQ_STREAM_Enable(&hhspmw) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Run the Processing List to fill the STREAM Buffer TX */
//  for(uint32_t idx = 0U; idx < (HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE + 1); idx++)
  {
    if (HSP_SEQ_RunTask(&hhspmw, HSP_SEQ_PL_ID_STREAM1_TX, VALID_HSP_TIMEOUT_MS) != HSP_CORE_OK)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
    
    
  }

  /* Wait until the result buffer is full */
  while(stream_buffer_cplt == 0U);

  /* Disable the HSP Stream Buffer capabilities to avoid any OVR/UDR error */
  if (HSP_SEQ_STREAM_Disable(&hhspmw) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* ----- Check the results -----*/
  uint32_t error = 0U;
  for (uint32_t idx = 0; idx < HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE; idx++)
  {
    if (p_hsp_bram_rsrc_buff_out[idx] != (idx + 1))
    {
      error++;
    }
  }

  if (error > 0)
  {
    return 1;
  }

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

/**
  * @brief Check the STREAM Buffer in TX mode with a DMA trigger by TRGO
  * @par Test Description
  *  - Check the STREAM Buffer transmit path in a nominal MW processing scenario
  *  - Check that the processed samples are transferred back from HSP through the TX buffer
  * @par Expected Results
  *  The MW initialization and STREAM TX execution must complete successfully
  *  The transmitted output samples must match the expected processed data
  * @par Required Preconditions
  *  None
  * @par SRS Requirement IDs
  *  REQ_HSP_PROCLIST_05, REQ_HSP_PROCLIST_06, REQ_HSP_PROCLIST_07, REQ_HSP_PROCLIST_08, REQ_HSP_NOTIF_02
  * @par Configuration Reference
  *  CF1, CF2
  * @retval
  * 0: Test passed
  * Value different from 0: Test failed
  */
uint32_t MW_HSP_F_Test_Stream_TX_DMA(void)
{
  hsp_core_status_t ret_mw = HSP_CORE_ERROR;

  static const MW_HSP_VALID_StreamTX_DMA_Config_t stream_tx_dma_configs[] =
  {
    { HSP_SEQ_PL_ID_STREAM0_TX, HSP_SEQ_STREAM_BUFFER_0, HSP_CORE_TRGO_0 },
    { HSP_SEQ_PL_ID_STREAM1_TX, HSP_SEQ_STREAM_BUFFER_1, HSP_CORE_TRGO_1 },
    { HSP_SEQ_PL_ID_STREAM2_TX, HSP_SEQ_STREAM_BUFFER_2, HSP_CORE_TRGO_2 },
    { HSP_SEQ_PL_ID_STREAM3_TX, HSP_SEQ_STREAM_BUFFER_3, HSP_CORE_TRGO_3 }
  };

  hal_hsp_handle_t *hhsp = mw_hsp_valid_hsp1_hal_gethandle();
  hsp_engine_context_t hhspmw;

  /* Init the HAL HSP */
  mw_hsp_valid_hsp1_hal_init();

  /* Init the MW HSP Engine */
  hsp_engine_hw_context_t hsp_engine_hw_ctx;
  hsp_engine_hw_ctx.hhsp_driver = hhsp;
  ret_mw = HSP_CORE_Init(&hhspmw, &hsp_engine_hw_ctx);
  if (ret_mw != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Allocate resources in HSP BRAMAB */
  if (MW_HSP_VALID_StreamBuffer_BRAM_Allocate(&hhspmw) != 0U)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }
  if (HSP_CORE_RegisterErrorCallback(&hhspmw, hsp_error_cb) != HSP_CORE_OK)
  {
    VALIDATION_CHECK_FAIL(__LINE__);
  }

  /* Configure the GPDMA channel to store STREAM data into the application buffer */
  for (uint32_t idx = 0U; idx < (sizeof(stream_tx_dma_configs) / sizeof(stream_tx_dma_configs[0])); idx++)
  {
//    if (MW_HSP_VALID_StreamTX_DMA_RunCase(&hhspmw, &stream_tx_dma_configs[idx]) != 0U)
    {
      VALIDATION_CHECK_FAIL(__LINE__);
    }
  }

  /* DeInit the MW HSP Engine */
  HSP_CORE_DeInit(&hhspmw);

  /* Deinit the HAL HSP */
  mw_hsp_valid_hsp1_hal_deinit();

  /* Test end */
  return VALIDATION_RETURN_TEST_DONE;
}

#if defined(MW_HSP_VALID_STREAM_TX_DMA_ENABLE)
/**
 * @brief Run one STREAM TX DMA validation case.
 * @param hmw               Pointer to a @ref hsp_engine_context_t.
 * @param pl_id             Processing List identifier.
 * @param stream_buffer_id  Stream Buffer identifier.
 * @param trgo_id           TRGO identifier used to trigger the DMA.
 * @retval 0  Test passed.
 * @retval 1  Test failed.
 */
static uint32_t MW_HSP_VALID_StreamTX_DMA_RunCase(hsp_engine_context_t *hmw,
                                                  const MW_HSP_VALID_StreamTX_DMA_Config_t *p_config)
{
  hal_status_t ret_hal;
  hsp_core_status_t ret_mw;
  uint32_t error = 0U;

  /* Configure the DMA trigger source to match the selected TRGO. */
  if (hsp_stream_tx_init_dma(p_config->trgo_id) == NULL)
  {
    return 1U;
  }

  if (MW_HSP_VALID_Record_PL_StreamTX(hmw, p_config->pl_id) != 0U)
  {
    return 1U;
  }

  ret_mw = HSP_CORE_OUTPUT_SetConfig(hmw, p_config->trgo_id, HSP_CORE_TRGO_SOURCE_STREAM);
  if (ret_mw != HSP_CORE_OK)
  {
    return 1U;
  }

  ret_mw = HSP_CORE_OUTPUT_Enable(hmw);
  if (ret_mw != HSP_CORE_OK)
  {
    return 1U;
  }

  memset(a_output_data, 0U, HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE * sizeof(uint32_t));

  ret_hal = hsp_stream_tx_start_dma((uint32_t)HSP_SEQ_STREAM_GetBufferAddress(hmw, p_config->stream_buffer_id),
                                    (uint32_t)a_output_data,
                                    HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE * sizeof(uint32_t));
  if (ret_hal != HAL_OK)
  {
    (void)HSP_CORE_OUTPUT_Disable(hmw);
    return 1U;
  }

  *p_hsp_bram_rsrc_plcall = 0U;
  stream_buffer_cplt = 0U;

  ret_mw = HSP_SEQ_STREAM_Buffer_Start(hmw, p_config->stream_buffer_id, NULL, 0U);
  if (ret_mw != HSP_CORE_OK)
  {
    (void)HSP_SEQ_EVENT_Disable(hmw, HSP_SEQ_EVENT_ID_TO_BITMASK(p_config->pl_id));
    (void)HSP_CORE_OUTPUT_Disable(hmw);
    return 1U;
  }

  ret_mw = HSP_SEQ_EVENT_Enable(hmw, HSP_SEQ_EVENT_ID_TO_BITMASK(p_config->pl_id));
  if (ret_mw != HSP_CORE_OK)
  {
    (void)HSP_CORE_OUTPUT_Disable(hmw);
    return 1U;
  }

  ret_mw = HSP_SEQ_STREAM_Enable(hmw);
  if (ret_mw != HSP_CORE_OK)
  {
    (void)HSP_SEQ_EVENT_Disable(hmw, HSP_SEQ_EVENT_ID_TO_BITMASK(p_config->pl_id));
    (void)HSP_CORE_OUTPUT_Disable(hmw);
    return 1U;
  }

  while (stream_buffer_cplt == 0U)
  {
    /* Wait for the DMA/stream completion callback. */
  }

  if (HSP_SEQ_STREAM_Disable(hmw) != HSP_CORE_OK)
  {
    error++;
  }

  if (HSP_SEQ_EVENT_Disable(hmw, HSP_SEQ_EVENT_ID_TO_BITMASK(p_config->pl_id)) != HSP_CORE_OK)
  {
    error++;
  }

  if (HSP_CORE_OUTPUT_Disable(hmw) != HSP_CORE_OK)
  {
    error++;
  }

  hsp_stream_tx_deinit_dma();

  for (uint32_t idx = 0U; idx < HSP_OUTPUT_DATA_FOR_STREAM_TX_SIZE; idx++)
  {
    if (p_hsp_bram_rsrc_buff_out[idx] != (idx + 1U))
    {
      error++;
    }
  }

  return (error == 0U) ? 0U : 1U;
}
#endif /* MW_HSP_VALID_STREAM_TX_DMA_ENABLE */

/**
 * @brief Record FIR Processing list
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_StreamBuffer_BRAM_Allocate(hsp_engine_context_t *hmw)
{
  uint32_t error = 0U;

  p_hsp_bram_rsrc_plcall = (uint32_t *) HSP_BRAM_Malloc(hmw, 1, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_hsp_bram_rsrc_plcall == NULL) error++;

  p_hsp_bram_rsrc_buff_out = (float32_t *)HSP_BRAM_Malloc(hmw, HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_hsp_bram_rsrc_buff_out == NULL) error++;

  p_hsp_bram_rsrc_pop_out = (uint32_t *) HSP_BRAM_Malloc(hmw, 1, HSP_BRAM_ALLOCATION_DEFAULT);
  if (p_hsp_bram_rsrc_pop_out == NULL) error++;

  return error;
}

/**
 * @brief Record FIR Processing list
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_StreamRX(hsp_engine_context_t *hmw)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, HSP_SEQ_PL_ID_STREAM_RX);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_hsp_bram_rsrc_plcall, p_hsp_bram_rsrc_plcall, HSP_SEQ_IOTYPE_DEFAULT);
  if (mw_status != HSP_CORE_OK) error++;

  /* Read the sample stored in the STREAM Buffer to perform a HSP processing */
  volatile uint32_t *p_stream_buffer0 = HSP_SEQ_STREAM_GetBufferAddress(hmw, HSP_SEQ_STREAM_BUFFER_0);

  mw_status = HSP_SEQ_ScaAbs_f32(hmw, (float *)p_stream_buffer0, (float32_t *)p_hsp_bram_rsrc_pop_out, (HSP_SEQ_IOTYPE_RXTX_0 | HSP_SEQ_IOTYPE_POP_1));
  if (mw_status != HSP_CORE_OK) error++;

  /* Inc the output pointer for next process */
  mw_status = HSP_SEQ_ScaIModAdd_u32(hmw, p_hsp_bram_rsrc_pop_out, (1U), (uint32_t) p_hsp_bram_rsrc_buff_out, (2*HSP_BRAM_RSRC_INPUT_SIGNAL_SAMPLES_SIZE), HSP_SEQ_IOTYPE_DEFAULT);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  /* Configure the Event with STREAM_Buffer RX as trigger */
  hsp_seq_event_stream_buffer_config_t event_cfg;
  event_cfg.instance = HSP_SEQ_STREAM_BUFFER_0;
  event_cfg.direction = HSP_SEQ_STREAM_BUFFER_RX;
  event_cfg.sync = HSP_SEQ_STREAM_BUFFER_SYNC_DISABLE;
  event_cfg.evt_sync = HSP_SEQ_EVENT_SYNC_TCU_DISABLED;

  mw_status = HSP_SEQ_EVENT_SetConfig_StreamBuffer(hmw, HSP_SEQ_PL_ID_STREAM_RX, &event_cfg);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

/**
 * @brief Record a Processing list storing data into a Stream Buffer TX
 * @param hsp_engine_context_t
 * @retval uint32_t
 */
static uint32_t MW_HSP_VALID_Record_PL_StreamTX(hsp_engine_context_t *hmw, uint32_t pl_id)
{
  uint32_t error = 0UL;
  hsp_core_status_t mw_status;

  mw_status = HSP_SEQ_StartRecordPL(hmw, pl_id);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_ScaInc_u32(hmw, p_hsp_bram_rsrc_plcall, p_hsp_bram_rsrc_plcall, HSP_SEQ_IOTYPE_DEFAULT);
  if (mw_status != HSP_CORE_OK) error++;

  /* Read the sample stored in the STREAM Buffer to perform a HSP processing */
  volatile uint32_t *p_stream_buffer1 =  HSP_SEQ_STREAM_GetBufferAddressFromPLID(hmw, pl_id);
//  volatile uint32_t *p_stream_buffer1 = HSP_SEQ_STREAM_GetBufferAddress(hmw, HSP_SEQ_STREAM_BUFFER_1);

  mw_status = HSP_SEQ_ScaSet_u32(hmw, p_hsp_bram_rsrc_plcall, (uint32_t *)p_stream_buffer1, HSP_SEQ_IOTYPE_RXTX_1);
  if (mw_status != HSP_CORE_OK) error++;

  mw_status = HSP_SEQ_StopRecordPL(hmw);
  if (mw_status != HSP_CORE_OK) error++;

  /* Configure the Event with STREAM_Buffer RX as trigger */
  hsp_seq_event_stream_buffer_config_t event_cfg;
  event_cfg.instance = HSP_SEQ_STREAM_BUFFER_1; /* to remove when new instance management wil be in place */
  event_cfg.direction = HSP_SEQ_STREAM_BUFFER_TX;
  event_cfg.sync = HSP_SEQ_STREAM_BUFFER_SYNC_DISABLE;
  event_cfg.evt_sync = HSP_SEQ_EVENT_SYNC_TCU_DISABLED;

  mw_status = HSP_SEQ_EVENT_SetConfig_StreamBuffer(hmw, pl_id, &event_cfg);
  if (mw_status != HSP_CORE_OK) error++;

  return error;
}

void stream_write_cplt_cb(void *p_mw_ctx, uint32_t value)
{
  stream_buffer_cplt = value;
}

void stream_read_cplt_cb(void *p_mw_ctx, uint32_t value)
{
  stream_buffer_cplt = value;
}

#if defined(STM32U3C5xx) || defined(STM32U3B5xx)
void hsp_error_cb(void *p_mw_ctx, uint32_t value1, uint32_t value2, uint32_t value3)
{
  stream_buffer_cplt = 0xBAD00BAD;
}
#else
void hsp_error_cb(void *p_mw_ctx, uint32_t error_status, uint32_t value1, uint32_t value2)
{
  stream_buffer_cplt = 0xBAD00BAD;
}
#endif /* STM32U3C5xx, STM32U3B5xx */