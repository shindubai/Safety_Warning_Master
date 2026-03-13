/**
 ******************************************************************************
 * @file           : device_id.c
 * @brief          : Auto device ID generation implementation
 * @author         : Production Scale Solution
 ******************************************************************************
 */

#include "Device_ID.h"
#include <string.h>
#include <stdio.h>

/* ============================================ */
/*           PRIVATE FUNCTIONS                  */
/* ============================================ */

/**
 * @brief  Simple hash function (CRC-like)
 * @note   Used to convert 96-bit UID to smaller ID
 */
static uint32_t Hash32(uint32_t a, uint32_t b, uint32_t c) {
    uint32_t hash = 0x811C9DC5;  // FNV offset basis
    
    // Mix word 0
    hash ^= a;
    hash *= 0x01000193;  // FNV prime
    
    // Mix word 1
    hash ^= b;
    hash *= 0x01000193;
    
    // Mix word 2
    hash ^= c;
    hash *= 0x01000193;
    
    return hash;
}

/* ============================================ */
/*           PUBLIC FUNCTIONS                   */
/* ============================================ */

/**
 * @brief  Ð?c STM32 Unique ID
 */
void DeviceID_ReadUID(STM32_UniqueID_t* uid) {
    if (uid == NULL) {
        return;
    }
    
    // Read 96-bit UID from fixed address
    uint32_t* uid_base = (uint32_t*)STM32_UNIQUE_ID_BASE;
    
    uid->uid_word0 = uid_base[0];
    uid->uid_word1 = uid_base[1];
    uid->uid_word2 = uid_base[2];
}

/**
 * @brief  Generate 8-bit device ID
 */
uint8_t DeviceID_Generate(void) {
    STM32_UniqueID_t uid;
    DeviceID_ReadUID(&uid);
    
    // Hash to 32-bit
    uint32_t hash = Hash32(uid.uid_word0, uid.uid_word1, uid.uid_word2);
    
    // Mix all bytes into one
    uint8_t id = (hash & 0xFF) ^ 
                 ((hash >> 8) & 0xFF) ^ 
                 ((hash >> 16) & 0xFF) ^ 
                 ((hash >> 24) & 0xFF);
    
    // Avoid 0x00 and 0xFF (reserved values)
    if (id == 0x00) id = 0x01;
    if (id == 0xFF) id = 0xFE;
    
    return id;
}

/**
 * @brief  Generate 16-bit device ID
 */
uint16_t DeviceID_Generate16(void) {
    STM32_UniqueID_t uid;
    DeviceID_ReadUID(&uid);
    
    // Hash to 32-bit
    uint32_t hash = Hash32(uid.uid_word0, uid.uid_word1, uid.uid_word2);
    
    // Take 16-bit
    uint16_t id = (hash & 0xFFFF) ^ ((hash >> 16) & 0xFFFF);
    
    // Avoid 0x0000 and 0xFFFF
    if (id == 0x0000) id = 0x0001;
    if (id == 0xFFFF) id = 0xFFFE;
    
    return id;
}

/**
 * @brief  Generate 32-bit device ID (full)
 */
uint32_t DeviceID_Generate32(void) {
    STM32_UniqueID_t uid;
    DeviceID_ReadUID(&uid);
    
    return Hash32(uid.uid_word0, uid.uid_word1, uid.uid_word2);
}

/**
 * @brief  Convert UID to string
 */
uint8_t DeviceID_ToString(char* buffer, uint8_t buffer_size) {
    if (buffer == NULL || buffer_size < 25) {
        return 0;
    }
    
    STM32_UniqueID_t uid;
    DeviceID_ReadUID(&uid);
    
    // Format: XXXXXXXX-XXXXXXXX-XXXXXXXX (24 chars + null)
    return snprintf(buffer, buffer_size, 
                    "%08lX-%08lX-%08lX",
                    uid.uid_word0, 
                    uid.uid_word1, 
                    uid.uid_word2);
}

/**
 * @brief  Compare two UIDs
 */
uint8_t DeviceID_Compare(STM32_UniqueID_t* uid1, STM32_UniqueID_t* uid2) {
    if (uid1 == NULL || uid2 == NULL) {
        return 0;
    }
    
    return (uid1->uid_word0 == uid2->uid_word0) &&
           (uid1->uid_word1 == uid2->uid_word1) &&
           (uid1->uid_word2 == uid2->uid_word2);
}
	