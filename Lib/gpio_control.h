#ifndef GPIO_CONTROL_H
#define GPIO_CONTROL_H

#include "stm32f1xx_hal.h"
#include <stdbool.h>

/* ================= BUTTON PINS ================= */
#define BTN1_PIN GPIO_PIN_13
#define BTN1_PORT GPIOC

#define BTN2_PIN GPIO_PIN_14
#define BTN2_PORT GPIOC

#define BTN3_PIN GPIO_PIN_11
#define BTN3_PORT GPIOA

#define BTN4_PIN GPIO_PIN_12
#define BTN4_PORT GPIOA

#define BTN5_PIN GPIO_PIN_15
#define BTN5_PORT GPIOA

#define BTN6_PIN GPIO_PIN_3
#define BTN6_PORT GPIOB

#define CONN_LED1_PIN GPIO_PIN_4
#define CONN_LED1_PORT GPIOB

#define CONN_LED2_PIN GPIO_PIN_5
#define CONN_LED2_PORT GPIOB

#define CONN_LED3_PIN GPIO_PIN_6
#define CONN_LED3_PORT GPIOB

#define CONN_LED4_PIN GPIO_PIN_7
#define CONN_LED4_PORT GPIOB

#define CONN_LED5_PIN GPIO_PIN_8
#define CONN_LED5_PORT GPIOB

#define CONN_LED6_PIN GPIO_PIN_9
#define CONN_LED6_PORT GPIOB
/* ================= LED PINS (Node 1-5) ================= */
typedef struct {
    GPIO_TypeDef* red_port;
    uint16_t red_pin;
    GPIO_TypeDef* green_port;
    uint16_t green_pin;
} NodeLED_t;

/* ================= FUNCTIONS ================= */
void GPIO_Init_All(void);
bool GPIO_ReadButton(uint8_t button_num);  // 1-6
void GPIO_SetNodeLED(uint8_t node, bool red, bool green);
void GPIO_SetSOS(bool state);
void GPIO_SetBuzzer(bool state);
void SetConnectionLED(uint8_t node, bool state);
#endif
