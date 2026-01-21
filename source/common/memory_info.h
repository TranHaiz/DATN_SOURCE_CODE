/**
 * @file       memory_info.h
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
#ifndef _FLASH_INFORMATION_H_
#define _FLASH_INFORMATION_H_
/* Includes ----------------------------------------------------------- */
#include "stm32l4xx_hal.h"

#include <stdbool.h>
#include <stdint.h>

/* Public defines ----------------------------------------------------- */
#define PAGE_SIZE_FLASH               (2 * 1024)    // 2KB for page size flash memory
#define FULL_SIZE_FLASH               (512 * 1024)  // 256KB for full size flash memory

#define BOOTLOADER_START_ADRESS       (0x8000000)  // Default start address MCU
#define BOOT_LOADER_SIZE              (0x8000)     // 32KB for bootloader
#define APP_INFORMATION_START_ADDRESS (BOOTLOADER_START_ADRESS + BOOT_LOADER_SIZE)
#define APP_INFORMATION_SIZE          (PAGE_SIZE_FLASH)  // 2KB for application information
#define APP_SIZE                      ((FULL_SIZE_FLASH - BOOT_LOADER_SIZE - APP_INFORMATION_SIZE) / 2)  // 239KB
#define APP_INF_START_ADRRESS         (BOOTLOADER_START_ADRESS + BOOT_LOADER_SIZE)
#define APP_1_START_ADRESS            (APP_INF_START_ADRRESS + APP_INFORMATION_SIZE)
#define APP_2_START_ADRESS            (APP_1_START_ADRESS + APP_SIZE)

/* Public enumerate/structure ----------------------------------------- */
typedef enum
{
  APP_1 = 0,
  APP_2 = 1,
} app_t;

typedef struct
{
  bool     is_bootloader_mode;
  app_t    current_app;  // 0: app1, 1: app2
  uint32_t app_1_size;
  uint32_t app_2_size;
  uint32_t app_1_crc;
  uint32_t app_2_crc;
} app_information_t;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
extern app_information_t *g_device_info;
extern app_information_t  g_new_device_info;

/* Public function prototypes ----------------------------------------- */
void memory_info_init(void);
void memory_info_update_app_info(void);

#endif /*End file _FLASH_INFORMATION_H_*/

/* End of file -------------------------------------------------------- */
