/**
 ******************************************************************************
 * @file           : device_id.h
 * @brief          : Auto device ID generation from STM32 Unique ID
 * @author         : Production Scale Solution
 ******************************************************************************
 */

#ifndef DEVICE_ID_H
#define DEVICE_ID_H

#include <stdint.h>
#include "stm32f1xx_hal.h"

/* ============================================ */
/*           STM32 UNIQUE ID ADDRESS            */
/* ============================================ */

/**
 * @brief  STM32L0 Unique ID base address
 * 
 * STM32L0 has 96-bit (12 bytes) unique ID at fixed address
 * This ID is programmed by ST during manufacturing
 * Format: UID[0:31] | UID[32:63] | UID[64:95]
 */
#define STM32_UNIQUE_ID_BASE    0x1FF80050

/**
 * @brief  Unique ID structure
 */
typedef struct {
    uint32_t uid_word0;  // Bits [31:0]
    uint32_t uid_word1;  // Bits [63:32]
    uint32_t uid_word2;  // Bits [95:64]
} STM32_UniqueID_t;

/* ============================================ */
/*           PUBLIC FUNCTIONS                   */
/* ============================================ */

/**
 * @brief  Ð?c STM32 Unique ID
 * @param  uid: Pointer to structure to store UID
 * @retval None
 */
void DeviceID_ReadUID(STM32_UniqueID_t* uid);

/**
 * @brief  Generate device ID (8-bit) t? Unique ID
 * @note   S? d?ng hash algorithm d? convert 96-bit ? 8-bit
 * @retval Device ID (0x01 - 0xFE, tránh 0x00 và 0xFF)
 */
uint8_t DeviceID_Generate(void);

/**
 * @brief  Generate device ID (16-bit) t? Unique ID
 * @note   Cho phép nhi?u device hon (1-65534)
 * @retval Device ID (0x0001 - 0xFFFE)
 */
uint16_t DeviceID_Generate16(void);

/**
 * @brief  Generate device ID (32-bit) - Full range
 * @retval Device ID (full 32-bit)
 */
uint32_t DeviceID_Generate32(void);

/**
 * @brief  Print Unique ID to string
 * @param  buffer: Output buffer (minimum 25 bytes)
 * @retval Length of string
 */
uint8_t DeviceID_ToString(char* buffer, uint8_t buffer_size);

/**
 * @brief  Verify if two devices have same UID (for testing)
 * @param  uid1: First UID
 * @param  uid2: Second UID
 * @retval 1 if same, 0 if different
 */
uint8_t DeviceID_Compare(STM32_UniqueID_t* uid1, STM32_UniqueID_t* uid2);

#endif /* DEVICE_ID_H */
