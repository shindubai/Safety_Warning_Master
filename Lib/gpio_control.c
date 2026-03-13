#include "gpio_control.h"

// LED mapping table
static const NodeLED_t node_leds[7] = {
    {0}, // Index 0 unused
    {GPIOB, GPIO_PIN_1, GPIOB, GPIO_PIN_0}, // Node 1
    {GPIOB, GPIO_PIN_10,  GPIOB, GPIO_PIN_2},  // Node 2
    {GPIOB, GPIO_PIN_12, GPIOB, GPIO_PIN_11},  // Node 3
    {GPIOB, GPIO_PIN_14, GPIOB, GPIO_PIN_13}, // Node 4
    {GPIOA, GPIO_PIN_8,  GPIOB, GPIO_PIN_15},	//node 5
		{GPIOA, GPIO_PIN_10, GPIOA, GPIO_PIN_9},// Node 6
};

void GPIO_Init_All(void) {
    // Already done by CubeMX
}

bool GPIO_ReadButton(uint8_t button_num) {
    GPIO_PinState state;
    
    switch(button_num) {
        case 1: state = HAL_GPIO_ReadPin(BTN1_PORT, BTN1_PIN); break;
        case 2: state = HAL_GPIO_ReadPin(BTN2_PORT, BTN2_PIN); break;
        case 3: state = HAL_GPIO_ReadPin(BTN3_PORT, BTN3_PIN); break;
        case 4: state = HAL_GPIO_ReadPin(BTN4_PORT, BTN4_PIN); break;
        case 5: state = HAL_GPIO_ReadPin(BTN5_PORT, BTN5_PIN); break;
				case 6: state = HAL_GPIO_ReadPin(BTN6_PORT, BTN6_PIN); break; // Thêm dòng này
        default: return false;
    }
    
    return (state == GPIO_PIN_RESET);  // Active LOW
}

void GPIO_SetNodeLED(uint8_t node, bool red, bool green) {
    if(node < 1 || node > 6) return;
    
    HAL_GPIO_WritePin(node_leds[node].red_port, 
                      node_leds[node].red_pin, 
                      red ? GPIO_PIN_SET : GPIO_PIN_RESET);
                      
    HAL_GPIO_WritePin(node_leds[node].green_port, 
                      node_leds[node].green_pin, 
                      green ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void GPIO_SetSOS(bool state) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 
                      state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void GPIO_SetBuzzer(bool state) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 
                      state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
void SetConnectionLED(uint8_t node, bool state) {
    GPIO_TypeDef* port;
    uint16_t pin;
    
    switch(node) {
        case 1: port = CONN_LED1_PORT; pin = CONN_LED1_PIN; break;
        case 2: port = CONN_LED2_PORT; pin = CONN_LED2_PIN; break;
        case 3: port = CONN_LED3_PORT; pin = CONN_LED3_PIN; break;
        case 4: port = CONN_LED4_PORT; pin = CONN_LED4_PIN; break;
        case 5: port = CONN_LED5_PORT; pin = CONN_LED5_PIN; break;
        case 6: port = CONN_LED6_PORT; pin = CONN_LED6_PIN; break;
        default: return;
    }
    
    HAL_GPIO_WritePin(port, pin, state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
