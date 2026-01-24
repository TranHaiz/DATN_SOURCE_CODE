/**
 * @file       bootloader.c
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2026-01-17
 * @author     Hai Tran
 *
 * @brief      Bootloader C source file
 *
 */

/* Includes ----------------------------------------------------------- */
#include "bootloader.h"
#include "bsp_flash.h"
#include "sys.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
bootloader_info_t g_bootloader_info = { 0 };

/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */
void bootloader_jump_to_app(uint32_t address)
{
  const JumpStruct *vector = (const JumpStruct *) address;

  if ((vector->stack_addr & 0x2FFE0000) != 0x20000000)
    return;

  __disable_irq();

  SysTick->CTRL = 0;
  SysTick->LOAD = 0;
  SysTick->VAL  = 0;

  for (uint32_t i = 0; i < 8; i++) NVIC->ICER[i] = 0xFFFFFFFF;

  SCB->VTOR = address;

  __set_MSP(vector->stack_addr);

  void (*app_reset)(void);
  app_reset = (void (*)(void)) vector->reset_handler;

  __enable_irq();

  app_reset();
}

void  bootloader_clean_flash_app_area(void)
{
  if (g_device_info->current_app == APP_1)
  {
    uint32_t start_page = APP_2_START_ADRESS / FLASH_PAGE_SIZE;
    bsp_flash_erase(start_page, APP_SIZE / FLASH_PAGE_SIZE);
  }
  else
  {
    uint32_t start_page = APP_1_START_ADRESS / FLASH_PAGE_SIZE;
    bsp_flash_erase(start_page, APP_SIZE / FLASH_PAGE_SIZE);
  }
}

/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
