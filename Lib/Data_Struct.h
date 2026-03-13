/**
 ******************************************************************************
 * @file           : Data_Struct.h
 * @brief          : Data structures with FULL UID and simple XOR checksum
 * @author         : Production Scale - Simplified Version
 ******************************************************************************
 */

#ifndef DATA_STRUCT_H
#define DATA_STRUCT_H

#include <stdint.h>
#include <stdio.h>
/* ============================================ */
/*           STATUS DEFINITIONS                 */
/* ============================================ */

#define STATUS_CONNECTED            0x01    // Device connected
#define STATUS_DISCONNECTED         0x00    // Device not connected
#define STATUS_LOW_BATTERY          0x02    // Battery < 20%
#define STATUS_CRITICAL_BATTERY     0x03    // Battery < 10%
#define STATUS_ERROR                0xFF    // System error

/* ============================================ */
/*           DEVICE DATA STRUCTURE              */
/* ============================================ */

/**
 * @brief  Device data packet v?i FULL UID và XOR checksum
 * 
 * Total size: 15 bytes
 * - UID: 12 bytes (96-bit unique ID)
 * - Battery: 1 byte
 * - Status: 1 byte
 * - Checksum: 1 byte (XOR t?t c? các byte)
 * 
 * @note Structure is packed to ensure no padding
 */
typedef struct __attribute__((packed)) {
    // Unique ID (96-bit = 12 bytes)
    uint32_t uid_word0;      /**< UID bits [31:0] */
    uint32_t uid_word1;      /**< UID bits [63:32] */
    uint32_t uid_word2;      /**< UID bits [95:64] */
    
    // Device data
    uint8_t battery_percent; /**< Battery percentage (0-100) */
    uint8_t status;          /**< Device status (use STATUS_* defines) */
    
    // Checksum (XOR of all bytes)
    uint8_t checksum;        /**< XOR checksum of all fields above */
} DeviceData_t;

/* ============================================ */
/*           CHECKSUM CALCULATION               */
/* ============================================ */

/**
 * @brief  Calculate XOR checksum
 * @note   XOR all bytes: uid[0..11] ^ battery ^ status
 * @param  data: Pointer to DeviceData_t structure
 * @retval 8-bit XOR checksum
 */
static inline uint8_t DeviceData_CalculateChecksum(DeviceData_t* data) {
    if (data == NULL) {
        return 0;
    }
    
    uint8_t checksum = 0;
    uint8_t* bytes = (uint8_t*)data;
    
    // XOR all bytes except checksum itself
    // Total bytes to XOR: 12 (UID) + 1 (battery) + 1 (status) = 14 bytes
    for (uint8_t i = 0; i < (sizeof(DeviceData_t) - 1); i++) {
        checksum ^= bytes[i];
    }
    
    return checksum;
}

/* ============================================ */
/*           HELPER FUNCTIONS                   */
/* ============================================ */

/**
 * @brief  Set checksum for DeviceData_t
 * @param  data: Pointer to DeviceData_t structure
 * @retval None
 */
static inline void DeviceData_SetChecksum(DeviceData_t* data) {
    if (data == NULL) {
        return;
    }
    
    data->checksum = DeviceData_CalculateChecksum(data);
}

/**
 * @brief  Validate checksum of DeviceData_t
 * @param  data: Pointer to DeviceData_t structure
 * @retval 1 if valid, 0 if invalid
 */
static inline uint8_t DeviceData_ValidateChecksum(DeviceData_t* data) {
    if (data == NULL) {
        return 0;
    }
    
    uint8_t calculated = DeviceData_CalculateChecksum(data);
    return (data->checksum == calculated);
}

/**
 * @brief  Fill DeviceData_t with STM32 UID
 * @param  data: Pointer to DeviceData_t structure
 * @param  battery: Battery percentage
 * @param  status: Device status
 * @retval None
 */
void DeviceData_Fill(DeviceData_t* data, uint8_t battery, uint8_t status);

/**
 * @brief  Print DeviceData_t to string
 * @param  data: Pointer to DeviceData_t
 * @param  buffer: Output buffer
 * @param  buffer_size: Size of buffer
 * @retval Length of string
 */
uint16_t DeviceData_ToString(DeviceData_t* data, char* buffer, uint16_t buffer_size);

/**
 * @brief  Compare two UIDs
 * @param  data1: First DeviceData_t
 * @param  data2: Second DeviceData_t
 * @retval 1 if UIDs match, 0 otherwise
 */
uint8_t DeviceData_CompareUID(DeviceData_t* data1, DeviceData_t* data2);

/* ============================================ */
/*           USAGE EXAMPLE                      */
/* ============================================ */

/*
Example: Create and send device data
-------------------------------------
DeviceData_t device_data;

// Fill with UID + battery + status
DeviceData_Fill(&device_data, 85, STATUS_CONNECTED);

// Checksum is automatically calculated in DeviceData_Fill()

// Send
nrf24_transmit((uint8_t*)&device_data, sizeof(DeviceData_t));


Example: Receive and validate
------------------------------
DeviceData_t received_data;
nrf24_receive((uint8_t*)&received_data, sizeof(DeviceData_t));

if (DeviceData_ValidateChecksum(&received_data)) {
    // Valid!
    printf("UID: %08lX-%08lX-%08lX\r\n",
           received_data.uid_word0,
           received_data.uid_word1,
           received_data.uid_word2);
    printf("Battery: %d%%\r\n", received_data.battery_percent);
} else {
    // Checksum error
    printf("Checksum error!\r\n");
}


Checksum Calculation Detail:
-----------------------------
UID Word 0: 0x00340031  ?  0x00 ^ 0x34 ^ 0x00 ^ 0x31
UID Word 1: 0x35365109  ?  0x35 ^ 0x36 ^ 0x51 ^ 0x09
UID Word 2: 0x32373536  ?  0x32 ^ 0x37 ^ 0x35 ^ 0x36
Battery:    0x5A        ?  0x5A
Status:     0x01        ?  0x01

Checksum = 0x00 ^ 0x34 ^ 0x00 ^ 0x31 ^ 
           0x35 ^ 0x36 ^ 0x51 ^ 0x09 ^ 
           0x32 ^ 0x37 ^ 0x35 ^ 0x36 ^
           0x5A ^ 0x01
*/

#endif /* DATA_STRUCT_H */
