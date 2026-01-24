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
// clang-format off
/*
 * ====================== FLASH MEMORY MAP ============================
 *
 *  Flash size: FULL_SIZE_FLASH = 512KB (0x80000)
 *
 *  0x08000000  ----------------------------------------------
 *  |                  Bootloader (32KB)                     |
 *  |  BOOTLOADER_START_ADRESS                              |
 *  |  Size: BOOT_LOADER_SIZE = 0x8000                      |
 *  0x08008000  ----------------------------------------------
 *  |                Application 1 (APP_1)                   |
 *  |  Start: APP_1_START_ADRESS                            |
 *  |  Size : APP_SIZE = (FULL_SIZE_FLASH - BOOT_LOADER_SIZE)
 *  |                       / 2  (≈ 240KB)                   |
 *  ---------------------------------------------------------
 *  |                Application 2 (APP_2)                   |
 *  |  Start: APP_2_START_ADRESS = APP_1_START_ADRESS        |
 *  |                       + APP_SIZE                       |
 *  |  Size : APP_SIZE                                       |
 *  ---------------------------------------------------------  End of flash
 *
 * ======================== SRAM MEMORY MAP ===========================
 *
 *  SRAM size: SRAM_FULL_SIZE = 128KB (0x20000)
 *
 *  0x20000000  ----------------------------------------------
 *  |            Application code/data in SRAM               |
 *  |  Start: SRAM_START_ADDRESS                            |
 *  |  Size : CODE_SRAM_SIZE = 0x1FE00                      |
 *  0x2001FE00  ----------------------------------------------
 *  |          Application information structure             |
 *  |  Start: APP_INFORMATION_START_ADDRESS                  |
 *  |  Size : APP_INFORMATION_SIZE = SRAM_FULL_SIZE          |
 *  |                              - CODE_SRAM_SIZE          |
 *  |                              = 512 bytes (0x200)       |
 *  0x20020000  ----------------------------------------------  End of SRAM
 */
// clang-format on

#define SRAM_START_ADDRESS            (0x20000000)  // Start address of SRAM
#define SRAM_FULL_SIZE                (0x20000)     // Full size SRAM
#define CODE_SRAM_SIZE                (0x1FE00)

#define PAGE_SIZE_FLASH               (2 * 1024)    // 2KB for page size flash memory
#define FULL_SIZE_FLASH               (512 * 1024)  // 256KB for full size flash memory

#define BOOT_LOADER_SIZE              (0x8000)     // 32KB for bootloader
#define BOOTLOADER_START_ADRESS       (0x8000000)  // Default start address MCU

#define APP_INFORMATION_SIZE          (SRAM_FULL_SIZE - CODE_SRAM_SIZE)  // 512B for application information
#define APP_INFORMATION_START_ADDRESS (SRAM_START_ADDRESS + CODE_SRAM_SIZE)

#define APP_SIZE                      ((FULL_SIZE_FLASH - BOOT_LOADER_SIZE) / 2)  // 240KB
#define APP_1_START_ADRESS            (BOOTLOADER_START_ADRESS + BOOT_LOADER_SIZE)
#define APP_2_START_ADRESS            (APP_1_START_ADRESS + APP_SIZE)

/* Public enumerate/structure ----------------------------------------- */
typedef enum
{
  BOOTLOADER_MODE_ENABLE  = 3,
  BOOTLOADER_MODE_DISABLE = 0,
} bootloader_mode_t;

typedef enum
{
  APP_UNKNOWN = 0,
  APP_1       = 1,
  APP_2       = 2,
} app_select_t;

typedef struct
{
  bootloader_mode_t is_bootloader_mode;
  app_select_t      current_app;  // 1: app1, 2: app2
  uint32_t          app_1_size;
  uint32_t          app_2_size;
  uint32_t          app_1_crc;
  uint32_t          app_2_crc;
} app_information_t;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
extern app_information_t *g_device_info;

/* Public function prototypes ----------------------------------------- */
/**
 * @brief      Initialize RAM memory information from flash, reset to default
 *
 * @note     This function just for testing and develop, can be removed in production
 */
void ram_memory_info_init(void);

#endif /*End file _FLASH_INFORMATION_H_*/

/* End of file -------------------------------------------------------- */
