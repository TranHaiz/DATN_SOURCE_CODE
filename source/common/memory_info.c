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
app_information_t *g_device_info = (app_information_t *) APP_INFORMATION_START_ADDRESS;

/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */
void ram_memory_info_init(void)
{
  if (g_device_info->current_app != APP_1 && g_device_info->current_app != APP_2)
  {
    g_device_info->is_bootloader_mode = BOOTLOADER_MODE_DISABLE;
    g_device_info->current_app        = APP_1;
    g_device_info->app_1_size         = 0;
    g_device_info->app_2_size         = 0;
    g_device_info->app_1_crc          = 0;
    g_device_info->app_2_crc          = 0;
  }
}

/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
