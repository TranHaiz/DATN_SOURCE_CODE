/**
 * @file       bootloader.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2026-01-17
 * @author     Hai Tran
 *
 * @brief      Bootloader header file
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef _BOOTLOADER_H_
#define _BOOTLOADER_H_
/* Includes ----------------------------------------------------------- */
#include "stm32l4xx_hal.h"

#include <stdbool.h>
#include <stdint.h>

/* Public defines ----------------------------------------------------- */
#define BOOTLOADER_START_ADRESS (0x8000000)   // Default start address MCU
#define BOOT_LOADER_SIZE        (0x8000)      // 32KB for bootloader
#define APP_INFORMATION_SIZE    (0x200)       // 512B for application information
#define APP_SIZE                (240 * 1024)  // 240KB for application
#define APP_INF_START_ADRRESS   (BOOTLOADER_START_ADRESS + BOOT_LOADER_SIZE)
#define APP_1_START_ADRESS      (APP_INF_START_ADRRESS + APP_INFORMATION_SIZE)
#define APP_2_START_ADRESS      (APP_1_START_ADRESS + APP_SIZE)

/* Public enumerate/structure ----------------------------------------- */
typedef struct
{
  uint32_t stack_addr;
  uint32_t reset_handler;
} JumpStruct;

/* Public macros ------------------------------------------------------ */
/* Public variables --------------------------------------------------- */
/* Public function prototypes ----------------------------------------- */
void bootloader_jump_to_app(uint32_t address);

#endif /*End file _BOOTLOADER_H_*/

/* End of file -------------------------------------------------------- */
