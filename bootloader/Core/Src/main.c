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

#include "gpio.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bootloader.h"
#include "bsp_flash.h"
#include "bsp_pwr.h"
#include "memory_info.h"
#include "usbd_cdc_if.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define USB_RESPONSE_ACK()  CDC_Transmit_FS((uint8_t *) "ACK", 3)
#define USB_RESPONSE_NACK() CDC_Transmit_FS((uint8_t *) "NACK", 4)
#define REQUEST_APP_1()     CDC_Transmit_FS((uint8_t *) "APP_1", 5)
#define REQUEST_APP_2()     CDC_Transmit_FS((uint8_t *) "APP_2", 5)
#define START_TIMER()       HAL_TIM_Base_Start_IT(&htim15)
#define STOP_TIMER()        HAL_TIM_Base_Stop_IT(&htim15)

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint32_t start_addr = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void bootloader_deinit(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == htim15.Instance)
  {
    g_bootloader_info.current_second++;
    if (g_bootloader_info.status == BOOTLOADER_IDLE && (g_bootloader_info.current_second >= BOOTLOADER_START_TIMEOUT))
    {
      g_bootloader_info.is_timeout = true;
    }
    else if (g_bootloader_info.status == BOOTLOADER_DATA__RECEIVE_PROCESS
             && (g_bootloader_info.current_second >= BOOTLOADER_PROGRESS_TIMEOUT))
    {
      g_bootloader_info.is_timeout = true;
    }
    else if (g_bootloader_info.status == BOOTLOADER_DATA_HANDLE_PROCESS
             && (g_bootloader_info.current_second >= BOOTLOADER_JUMP_NEW_APP_TIMEOUT))
    {
      g_bootloader_info.is_timeout = true;
    }
  }
}

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)

{
  /* USER CODE BEGIN 1 */
  uint32_t total_new_app_size = 0;
  device_info_init();  // Load device info from Flash
  if (g_device_info->is_bootloader_mode != BOOTLOADER_MODE_ENABLE)
  {
    // bootloader_deinit();
    if (g_device_info->current_app != APP_2)
    {
      g_device_info->current_app = APP_1;
      bootloader_jump_to_app(APP_1_START_ADRESS);
    }
    else
    {
      g_device_info->current_app = APP_2;
      bootloader_jump_to_app(APP_2_START_ADRESS);
    }
  }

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
  MX_USART1_UART_Init();
  MX_TIM15_Init();
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */
  if (g_device_info->current_app == APP_1)
  {
    start_addr = APP_2_START_ADRESS;
  }
  // Unknown app, current APP_2 request app 1 to update
  else
  {
    start_addr = APP_1_START_ADRESS;
  }

  // Wait for receiving data
  START_TIMER();
  while (!g_bootloader_info.is_timeout && (g_bootloader_info.status != BOOTLOADER_DATA__RECEIVE_PROCESS))
  {
    HAL_Delay(1);
  }
  STOP_TIMER();

  // Check if timeout before receiving data
  if (g_bootloader_info.status != BOOTLOADER_DATA__RECEIVE_PROCESS)
  {
    g_device_info->is_bootloader_mode = BOOTLOADER_MODE_DISABLE;
    device_info_save();  // Save to Flash before reboot
    bsp_pwr_reboot();
  }
  else
  {
    if (g_device_info->current_app == APP_1)
    {
      REQUEST_APP_2();
    }
    // Unknown app, current APP_2 request app 1 to update
    else
    {
      REQUEST_APP_1();
    }
    bootloader_clean_flash_app_area();
    g_bootloader_info.current_second = 0;
    g_bootloader_info.is_timeout     = false;
  }

  // Wait for receiving info about new application
  START_TIMER();
  while (!g_bootloader_info.is_timeout && (!g_bootloader_info.is_receive_data_info))
  {
    HAL_Delay(1);
  }
  STOP_TIMER();
  // Check if timeout before receiving info
  if (!g_bootloader_info.is_receive_data_info)
  {
    USB_RESPONSE_NACK();
    bsp_pwr_reboot();
  }
  else
  {
    USB_RESPONSE_ACK();
    g_bootloader_info.current_second = 0;
    g_bootloader_info.is_timeout     = false;
    total_new_app_size = (g_device_info->current_app == APP_1) ? g_device_info->app_2_size : g_device_info->app_1_size;
  }

  START_TIMER();
  // Receiving data process
  while (!g_bootloader_info.is_timeout && (g_bootloader_info.status == BOOTLOADER_DATA__RECEIVE_PROCESS))
  {
    if (g_bootloader_info.is_data_received
        && ((g_bootloader_info.curr_data_length >= BOOTLOADER_CHUNK_SIZE_RECEIVE)
            || (g_bootloader_info.total_data_length >= total_new_app_size)))
    {
      uint32_t bytes = bsp_flash_write(start_addr, g_bootloader_info.data_buf, g_bootloader_info.curr_data_length);
      g_bootloader_info.is_data_received = false;
      g_bootloader_info.curr_data_length = 0;
      start_addr += bytes;
      USB_RESPONSE_ACK();
    }
    HAL_Delay(1);
  }
  STOP_TIMER();

  // Check if timeout before handling data
  if (g_bootloader_info.status != BOOTLOADER_DATA_HANDLE_PROCESS)
  {
    g_device_info->is_bootloader_mode = BOOTLOADER_MODE_DISABLE;
    device_info_save();  // Save to Flash before reboot
    bsp_pwr_reboot();
  }
  else
  {
    USB_RESPONSE_ACK();
    g_bootloader_info.current_second = 0;
    g_bootloader_info.is_timeout     = false;
  }

  // Check CRC before updating firmware
  if (g_device_info->current_app == APP_1)
  {
    if (!bootloader_checksum_check(APP_2_START_ADRESS, g_device_info->app_2_size, g_device_info->app_2_crc))
    {
      USB_RESPONSE_NACK();
      bsp_pwr_reboot();
    }
  }
  // Unknown app, current APP_2 request app 1 to update
  else
  {
    if (!bootloader_checksum_check(APP_1_START_ADRESS, g_device_info->app_1_size, g_device_info->app_1_crc))
    {
      USB_RESPONSE_NACK();
      bsp_pwr_reboot();
    }
  }

  START_TIMER();
  // Jump to new application if CRC is correct and request update
  while (!g_bootloader_info.is_timeout && (g_bootloader_info.status == BOOTLOADER_DATA_HANDLE_PROCESS))
  {
    if (g_bootloader_info.is_update_app)
    {
      USB_RESPONSE_ACK();
      if (g_device_info->current_app == APP_1)
      {
        g_device_info->current_app = APP_2;
      }
      // Unknown app, current APP_2 update app 1
      else
      {
        g_device_info->current_app = APP_1;
      }
      g_device_info->is_bootloader_mode = BOOTLOADER_MODE_DISABLE;
      device_info_save();  // Save to Flash before reboot
      bsp_pwr_reboot();
    }
    HAL_Delay(1);
  }
  STOP_TIMER();

  // If timeout, reboot system, no update firmware
  g_device_info->is_bootloader_mode = BOOTLOADER_MODE_DISABLE;
  device_info_save();  // Save to Flash before reboot
  bsp_pwr_reboot();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
  RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

  /** Configure the main internal regulator output voltage
   */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState            = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange       = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM            = 1;
  RCC_OscInitStruct.PLL.PLLN            = 40;
  RCC_OscInitStruct.PLL.PLLP            = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ            = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR            = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void bootloader_deinit(void)
{
  HAL_UART_DeInit(&huart1);
  HAL_TIM_Base_DeInit(&htim15);
  HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9 | GPIO_PIN_10);
  HAL_GPIO_DeInit(GPIOB, GPIO_PIN_14 | GPIO_PIN_15);
}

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

#ifdef USE_FULL_ASSERT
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
