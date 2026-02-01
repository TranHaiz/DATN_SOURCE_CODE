/**
 * @file       bsp_uart_boootloader.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2012-08-12
 * @author     Hai Tran
 *
 * @brief      This board suppor package for uart peripheral for stm32l411 bootloader.
 *             Hanlde bootloader uart communication.
 *             Include: write and read use DMA and IDLE interrupt
 */

/* Includes ----------------------------------------------------------- */
#include "bsp_uart_bootloader.h"

/* Private defines ---------------------------------------------------- */
#define UART_DMA_IDLE_BUFFER_SIZE (1024)  // 1KB buffer size

/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Private variables -------------------------------------------------- */
uint8_t buffer_uart1[UART_DMA_IDLE_BUFFER_SIZE];

/* Public variables --------------------------------------------------- */
extern UART_HandleTypeDef huart1;
// clang-format off
uart_handle_t uart1_handle = {
	.is_data_ready = false,
	.data_position = 0,
	.buffer        = buffer_uart1,
	.handle        = &huart1
};
// clang-format on

/* Private function prototypes ---------------------------------------- */
uart_boot_cb uart_boot_callback = NULL;

/* Function definitions ----------------------------------------------- */
status_function_t bsp_uart_booot_init(uart_handle_t *huart, uart_boot_cb callback)
{
  if (huart == NULL)
  {
    return STATUS_ERROR;
  }

  status_function_t ret;
  uart_boot_callback = callback;
  ret                = (status_function_t) HAL_UART_Receive_DMA(huart->handle, huart->buffer, sizeof(huart->buffer));
  __HAL_UART_ENABLE_IT(huart->handle, UART_IT_IDLE);

  return ret;
}

status_function_t bsp_uart_booot_deinit(uart_handle_t *huart)
{
  status_function_t ret;
  ret = (status_function_t) HAL_UART_DMAStop(huart->handle);
  __HAL_UART_DISABLE_IT(huart->handle, UART_IT_IDLE);

  return ret;
}

/* Private definitions ----------------------------------------------- */
void HAL_UART_IdleCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    // Call callback function if available
    if (uart_boot_callback != NULL)
    {
      uart_boot_callback();
    }
  }
}

/* End of file -------------------------------------------------------- */
