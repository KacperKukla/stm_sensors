/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "can.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
	DOOR_CLOSED = 1,
	DOOR_OPEN = 0
} DoorState_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define REED_PIN                GPIO_PIN_5
#define REED_PORT               GPIOA

#define CAN_ID_DOOR             0x301
#define CAN_ID_SUSPENSION_POT   0x201

#define ADC_MAX_VALUE           4095
#define POT_MAX_MM_X10          750

#define POT_ADC_THRESHOLD       8

#define DEBOUNCE_DELAY_MS       50
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
DoorState_t debouncedDoorState = DOOR_OPEN;
DoorState_t lastRawDoorState = DOOR_OPEN;
uint32_t lastReedChangeTick = 0;
uint8_t lastDoorCanValue = 0xFF;

uint16_t lastPotRaw = 0xFFFF;
uint32_t lastPotTxTick = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
DoorState_t Door_ReadRawState(void);
uint8_t Door_GetCanValue(DoorState_t state);

void CAN_Filter_Config(void);
uint8_t CAN_SendDoorState(uint8_t doorCanValue);
uint8_t CAN_SendPotentiometer(uint16_t adcRaw, uint16_t posMm_x10);

uint16_t ADC2_ReadRaw(void);
uint16_t PotRawToMm_x10(uint16_t adcRaw);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
DoorState_t Door_ReadRawState(void)
{
  GPIO_PinState reedRaw = HAL_GPIO_ReadPin(REED_PORT, REED_PIN);
  if (reedRaw == GPIO_PIN_RESET)
    {
      return DOOR_CLOSED;
    }
    else
    {
      return DOOR_OPEN;
    }
}

uint8_t Door_GetCanValue(DoorState_t state)
{
  if (state == DOOR_CLOSED)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

void CAN_Filter_Config(void)
{
  CAN_FilterTypeDef canFilter;

  canFilter.FilterBank = 0;
  canFilter.FilterMode = CAN_FILTERMODE_IDMASK;
  canFilter.FilterScale = CAN_FILTERSCALE_32BIT;
  canFilter.FilterIdHigh = 0x0000;
  canFilter.FilterIdLow = 0x0000;
  canFilter.FilterMaskIdHigh = 0x0000;
  canFilter.FilterMaskIdLow = 0x0000;
  canFilter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
  canFilter.FilterActivation = ENABLE;

#if defined(CAN_FILTER_BANK_CAN2_START)
  canFilter.SlaveStartFilterBank = 14;
#endif

  if (HAL_CAN_ConfigFilter(&hcan, &canFilter) != HAL_OK)
  {
    Error_Handler();
  }
}

uint8_t CAN_SendDoorState(uint8_t doorCanValue)
{
  CAN_TxHeaderTypeDef txHeader;
  uint32_t txMailbox;
  uint8_t txData[8] = {0};

  txHeader.StdId = CAN_ID_DOOR;
  txHeader.ExtId = 0x00;
  txHeader.IDE = CAN_ID_STD;
  txHeader.RTR = CAN_RTR_DATA;
  txHeader.DLC = 1;
  txHeader.TransmitGlobalTime = DISABLE;

  txData[0] = doorCanValue;

  if (HAL_CAN_AddTxMessage(&hcan, &txHeader, txData, &txMailbox) != HAL_OK)
  {
    return 0;
  }

  return 1;
}

uint8_t CAN_SendPotentiometer(uint16_t adcRaw, uint16_t posMm_x10)
{
  CAN_TxHeaderTypeDef txHeader;
  uint32_t txMailbox;
  uint8_t txData[8] = {0};

  txHeader.StdId = CAN_ID_SUSPENSION_POT;
  txHeader.ExtId = 0x00;
  txHeader.IDE = CAN_ID_STD;
  txHeader.RTR = CAN_RTR_DATA;
  txHeader.DLC = 4;
  txHeader.TransmitGlobalTime = DISABLE;

  txData[0] = (uint8_t)(adcRaw & 0xFF);
  txData[1] = (uint8_t)((adcRaw >> 8) & 0xFF);

  txData[2] = (uint8_t)(posMm_x10 & 0xFF);
  txData[3] = (uint8_t)((posMm_x10 >> 8) & 0xFF);

  if (HAL_CAN_AddTxMessage(&hcan, &txHeader, txData, &txMailbox) != HAL_OK)
  {
    return 0;
  }

  return 1;
}

uint16_t ADC2_ReadRaw(void)
{
  uint32_t adcValue = 0;

  if (HAL_ADC_Start(&hadc2) != HAL_OK)
  {
    return 0;
  }

  if (HAL_ADC_PollForConversion(&hadc2, 10) != HAL_OK)
  {
    HAL_ADC_Stop(&hadc2);
    return 0;
  }

  adcValue = HAL_ADC_GetValue(&hadc2);

  if (HAL_ADC_Stop(&hadc2) != HAL_OK)
  {
    return 0;
  }

  return (uint16_t)adcValue;
}

uint16_t PotRawToMm_x10(uint16_t adcRaw)
{
  uint32_t posMm_x10 = ((uint32_t)adcRaw * POT_MAX_MM_X10) / ADC_MAX_VALUE;

  if (posMm_x10 > POT_MAX_MM_X10)
  {
    posMm_x10 = POT_MAX_MM_X10;
  }

  return (uint16_t)posMm_x10;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
	uint16_t potRaw;
	uint16_t potPosMm_x10;
	uint8_t currentDoorCanValue;
	DoorState_t currentRawState;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_CAN_Init();
  MX_ADC2_Init();
  /* USER CODE BEGIN 2 */
  CAN_Filter_Config();

  #if defined(STM32F3)
    if (HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED) != HAL_OK)
    {
      Error_Handler();
    }
  #endif

    if (HAL_CAN_Start(&hcan) != HAL_OK)
    {
      Error_Handler();
    }

    lastDoorCanValue = 0xFF;
    lastPotRaw = 0xFFFF;
    lastPotTxTick = HAL_GetTick();

    lastRawDoorState = Door_ReadRawState();
    debouncedDoorState = lastRawDoorState;
    lastReedChangeTick = HAL_GetTick();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  currentRawState = Door_ReadRawState();
	  if (currentRawState != lastRawDoorState)
	      {
	        lastReedChangeTick = HAL_GetTick();
	        lastRawDoorState = currentRawState;
	      }

	  if ((HAL_GetTick() - lastReedChangeTick) >= DEBOUNCE_DELAY_MS)
	  	  {
	        debouncedDoorState = currentRawState;
	      }

	  currentDoorCanValue = Door_GetCanValue(debouncedDoorState);

	  if (currentDoorCanValue != lastDoorCanValue)
	      {
	        if (CAN_SendDoorState(currentDoorCanValue))
	        {
	          lastDoorCanValue = currentDoorCanValue;
	        }
	      }

	  potRaw = ADC2_ReadRaw();

	  if (((lastPotRaw == 0xFFFF) ||
	          ((potRaw > lastPotRaw) && ((potRaw - lastPotRaw) >= POT_ADC_THRESHOLD)) ||
	          ((potRaw < lastPotRaw) && ((lastPotRaw - potRaw) >= POT_ADC_THRESHOLD))) ||
	          ((HAL_GetTick() - lastPotTxTick) >= 100))
	      {
	        // Przeliczamy pozycję TYLKO wtedy, gdy musimy ją wysłać - oszczędność czasu procesora
	        potPosMm_x10 = PotRawToMm_x10(potRaw);

	        if (CAN_SendPotentiometer(potRaw, potPosMm_x10))
	        {
	          lastPotRaw = potRaw;
	          lastPotTxTick = HAL_GetTick();
	        }
	      }

	  HAL_Delay(10);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC12;
  PeriphClkInit.Adc12ClockSelection = RCC_ADC12PLLCLK_DIV1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
