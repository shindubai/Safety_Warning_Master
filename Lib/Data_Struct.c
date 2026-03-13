/**
 ******************************************************************************
 * @file           : Data_Struct.c
 * @brief          : Implementation of data structure functions
 * @author         : Simplified XOR checksum version
 ******************************************************************************
 */

#include "Data_Struct.h"
#include "device_id.h"
#include <stdio.h>
#include <string.h>

/* ============================================ */
/*           PUBLIC FUNCTIONS                   */
/* ============================================ */

/**
 * @brief  Fill DeviceData with STM32 UID
 */
void DeviceData_Fill(DeviceData_t* data, uint8_t battery, uint8_t status) {
    if (data == NULL) {
        return;
    }
    
    // Read STM32 Unique ID
    STM32_UniqueID_t uid;
    DeviceID_ReadUID(&uid);
    
    // Fill structure
    data->uid_word0 = uid.uid_word0;
    data->uid_word1 = uid.uid_word1;
    data->uid_word2 = uid.uid_word2;
    data->battery_percent = battery;
    data->status = status;
    
    // Calculate XOR checksum
    DeviceData_SetChecksum(data);
}

/**
 * @brief  Convert DeviceData to string
 */
uint16_t DeviceData_ToString(DeviceData_t* data, char* buffer, uint16_t buffer_size) {
    if (data == NULL || buffer == NULL || buffer_size < 80) {
        return 0;
    }
    
    return snprintf(buffer, buffer_size,
                    "UID:%08lX-%08lX-%08lX Bat:%d%% Stat:0x%02X Chk:0x%02X",
                    data->uid_word0,
                    data->uid_word1,
                    data->uid_word2,
                    data->battery_percent,
                    data->status,
                    data->checksum);
}

/**
 * @brief  Compare UIDs
 */
uint8_t DeviceData_CompareUID(DeviceData_t* data1, DeviceData_t* data2) {
    if (data1 == NULL || data2 == NULL) {
        return 0;
    }
    
    return (data1->uid_word0 == data2->uid_word0) &&
           (data1->uid_word1 == data2->uid_word1) &&
           (data1->uid_word2 == data2->uid_word2);
}
