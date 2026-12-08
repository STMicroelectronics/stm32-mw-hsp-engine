/**
  ******************************************************************************
  * @file           : mw_hsp_valid_hsp1.c
  * @brief          : HSP1 Peripheral initialization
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
#include "mw_hsp_valid_hsp1.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/* Exported variables by reference -------------------------------------------*/
extern void Error_Handler(void);

static hal_hsp_handle_t hHSP1;

void HAL_MspInit(void)
{
  __HAL_RCC_PWR_CLK_ENABLE();
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Enable Epod Booster
  *  MSIS must be ready before selecting it as booster clock source.
  */
  if (HAL_RCCEx_EpodBoosterClkConfig(RCC_EPODBOOSTER_SOURCE_MSIS, RCC_EPODBOOSTER_DIV1) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_PWREx_EnableEpodBooster() != HAL_OK)
  {
    Error_Handler();
  }
 
  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Set Flash latency before increasing MSIS
  */
  __HAL_FLASH_SET_LATENCY(FLASH_LATENCY_3);

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSIS;
  RCC_OscInitStruct.MSISState = RCC_MSI_ON;
  RCC_OscInitStruct.MSISSource = RCC_MSI_RC0;
  RCC_OscInitStruct.MSISDiv = RCC_MSI_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSIS;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/******************************************************************************/
/* Exported functions for HSP1 in HAL layer (SW instance MyHSP_1) */
/******************************************************************************/
hal_hsp_handle_t *mw_hsp_valid_hsp1_hal_init(void)
{
  __HAL_RCC_HSP1_CLK_ENABLE();

  hHSP1.Instance = HSP1;
  hHSP1.global_state = HAL_HSP_STATE_RESET;

  if (HAL_HSP_Init(&hHSP1) != HAL_OK)
  {
    return NULL;
  }

  /* Enable HSP interrupt */
  HAL_NVIC_SetPriority(HSP1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(HSP1_IRQn);

  return &hHSP1;
}

void mw_hsp_valid_hsp1_hal_deinit(void)
{
  /* Disable the interruption for HSP */
  HAL_NVIC_DisableIRQ(HSP1_IRQn);

  HAL_HSP_DeInit(&hHSP1);

  __HAL_RCC_HSP1_FORCE_RESET();
  __HAL_RCC_HSP1_RELEASE_RESET();

  __HAL_RCC_HSP1_CLK_DISABLE();
}

hal_hsp_handle_t *mw_hsp_valid_hsp1_hal_gethandle(void)
{
  return &hHSP1;
}

/******************************************************************************/
/*                     HSP global non-secure interrupt                    */
/******************************************************************************/
/**
  * @brief This function handles HSP global interrupt.
  */
void HSP1_IRQHandler(void)
{
  HAL_HSP_IRQHandler(&hHSP1);
}

/**
  * @brief This function handles HSP Error interrupt.
  */
void HSP1_ERR_IRQHandler(void)
{
  HAL_HSP_ERR_IRQHandler(&hHSP1);
}

/**
  * @brief This function handles HSP Event interrupt.
  */
void HSP1_EVT_IRQHandler(void)
{
  HAL_HSP_EVT_IRQHandler(&hHSP1);
}

/**
  * @brief This function handles HSP Firmware Event interrupt.
  */
void HSP1_FWEVT_IRQHandler(void)
{
  HAL_HSP_FWEVT_IRQHandler(&hHSP1);
}

