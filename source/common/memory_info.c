/**
 * @file       memory_info.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2026-01-21
 * @author     Hai Tran
 *
 * @brief      Flash memory information
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */

/* Includes ----------------------------------------------------------- */
/* Includes ----------------------------------------------------------- */
#include "memory_info.h"

#include "bsp_flash.h"
#include "stm32l4xx_hal.h"

#include <stdbool.h>
#include <stdint.h>

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
app_information_t *g_device_info     = (app_information_t *) APP_INFORMATION_START_ADDRESS;
app_information_t  g_new_device_info = { 0 };

/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */
void memory_info_init(void)
{
  g_new_device_info = *g_device_info;
}
void memory_info_update_app_info(void)
{
  bsp_flash_erase(APP_INFORMATION_START_ADDRESS / PAGE_SIZE_FLASH, APP_INFORMATION_SIZE);
  bsp_flash_write(APP_INFORMATION_START_ADDRESS, &g_new_device_info, sizeof(app_information_t));
}
/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
