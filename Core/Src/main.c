/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "NRF24.h"
#include "NRF24_conf.h"
#include "NRF24_reg_addresses.h"
#include "Data_Struct.h"
#include "gpio_control.h"
#include "Device_ID.h"
#include <stdarg.h>

#define TIMEOUT_MS 10000
#define STARTUP_WAIT_MS 30000
#define PLD_S 15

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// --- DANH SÁCH UID CUA 6 SLAVE (Can thay bang UID thuc te) ---
const STM32_UniqueID_t SLAVE_UIDS[7] = {
    {0, 0, 0}, 
    {0x14473932, 0x32363539, 0x00000000}, // UID Slave 1
    {0x0C473134, 0x31323732, 0x00000000}, // UID Slave 2
    {0x11473932, 0x32363630, 0x00000000}, // UID Slave 3
    {0x18473035, 0x32363831, 0x00000000}, // UID Slave 4
    {0x13473130, 0x31313738, 0x00000000}, // UID Slave 5
    {0x13475130, 0x35413738, 0x00000000}  // UID Slave 6
};
// --- BIEN TRANG THAI CUA HE THONG ---
uint32_t lastRecv[7] = {0};
uint8_t  lastPercent[7] = {0};
bool     nodeEnabled[7] = {0};
bool     nodeWaiting[7] = {0};
uint32_t nodeStartTime[7] = {0};
bool     lowBatLock[7] = {0};
bool     printedError[7] = {0};

uint8_t slave_addr[5] = {0xA8, 0xA8, 0xA8, 0xA8, 0xA8};  // Slave address
uint8_t master_addr[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7};  // Master (cho ACK meu can)
uint8_t rx_ack_pld[PLD_S] = {"OK"};  // ACK "OK"
volatile uint8_t irq = 0;
// ham print 
void mPrint(const char* format,...){
	uint8_t buff[64];
	va_list args;
	va_start(args,format);
	uint8_t len = vsnprintf((char*)buff,sizeof(buff),format,args);
	va_end(args);
	if (len > 0) {
			HAL_UART_Transmit(&huart1, buff, len, 100); 
	}
}
typedef enum {
    NRF24_MODE_TX, // Slave
    NRF24_MODE_RX  // Master
} NRF24_Mode_t;

void NRF24_Config(NRF24_Mode_t mode, uint8_t *self_addr, uint8_t *target_addr) {
    // 1. khoi tao co ban 
    ce_low();
    nrf24_init();
    
    // 2. cau hinh dung chung de dam bao 2 ben thay nhau 
    nrf24_set_channel(76);               // Kenh 125
    nrf24_data_rate(_250kbps);           // toc do thap de truyen xa
    nrf24_set_addr_width(5);
    nrf24_set_crc(no_crc, _1byte);
    nrf24_tx_pwr(_0dbm);
    
    // 3. B?t DPL v? ACK Payload (T?nh nang y?u c?u)
    nrf24_dpl(enable);                   // Bat dynamic payload toan cuc 
    nrf24_en_ack_pld(enable);            // cho phep dinh kem du lieu vao ack 
		nrf24_auto_retr_delay(15);
		nrf24_auto_retr_limit(15);
    // 4. C?u h?nh theo ch? d?
    if (mode == NRF24_MODE_TX) {
        // CH? ?? PH?T (SLAVE)
        nrf24_stop_listen();
        nrf24_open_tx_pipe(target_addr);  // G?i t?i Master
        nrf24_open_rx_pipe(0, self_addr); // Nh?n ph?n h?i t?i d?a ch? ch?nh m?nh
        nrf24_set_rx_dpl(0, enable);
        nrf24_auto_ack(0, enable);
        ce_low();
    } 
    else {
        // CHE DO THU (MASTER)
        nrf24_open_rx_pipe(0, self_addr); 
        nrf24_set_rx_dpl(0, enable);
        nrf24_auto_ack(0, enable);
        
        // C?u h?nh TX Pipe d? Master c? th? g?i ACK v? d?ng Slave
        nrf24_open_tx_pipe(target_addr);
        
        // N?p s?n g?i ACK ph?n h?i d?u ti?n
        uint8_t ack_msg[] = "OK";
        nrf24_transmit_rx_ack_pld(0, ack_msg, 2); 

        nrf24_listen();
        ce_high();
    }
    
    // 5. L?m s?ch c?c thanh ghi tr?ng th?i
    nrf24_clear_rx_dr();
    nrf24_clear_tx_ds();
    nrf24_clear_max_rt();
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	__HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_AFIO_REMAP_SWJ_NOJTAG();
	NRF24_Config(NRF24_MODE_RX, master_addr, slave_addr);
	nrf24_transmit_rx_ack_pld(0, (uint8_t*)"OK", 2);
	mPrint("STM32 MASTER\r\n");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1){
		uint32_t now = HAL_GetTick();
		
		// ============================================
		// TASK 1: READ BUTTONS
		// ============================================
		for (int i = 1; i <= 6; i++) {
				bool isPressed = GPIO_ReadButton(i);
				
				if (isPressed && !nodeEnabled[i]) {
						// Just enabled
						nodeEnabled[i] = true;
						nodeWaiting[i] = true;
						nodeStartTime[i] = now;
						printedError[i] = false;
						nrf24_flush_tx();
						nrf24_transmit_rx_ack_pld(0,(uint8_t*)"OK",2);
						mPrint("NODE %d | ENABLE | WAIT 30s\r\n", i);
						
				} else if (!isPressed && nodeEnabled[i]) {
						// Just disabled
						nodeEnabled[i] = false;
						nodeWaiting[i] = false;
						nrf24_flush_tx();
						mPrint("NODE %d | DISABLE\r\n", i);
				}
		}
		
		// ============================================
		// TASK 2: PROCESS NRF24 PACKETS
		// ============================================
		uint8_t stat = nrf24_r_status();
		if(stat & (1 << RX_DR)){
				DeviceData_t rx_data;
				nrf24_receive((uint8_t*)&rx_data, sizeof(DeviceData_t));
				
				if (DeviceData_ValidateChecksum(&rx_data)) {
						// Find node by UID
						int found_id = -1;
						for (int i = 1; i <= 6; i++) {
								if (rx_data.uid_word0 == SLAVE_UIDS[i].uid_word0 &&
										rx_data.uid_word1 == SLAVE_UIDS[i].uid_word1 &&
										rx_data.uid_word2 == SLAVE_UIDS[i].uid_word2) {
										found_id = i;
										break;
								}
						}
						
						// Update state if node is enabled
						if (found_id != -1 && nodeEnabled[found_id]) {
								nrf24_transmit_rx_ack_pld(0, (uint8_t*)"OK", 2);
								lastRecv[found_id] = now;
								lastPercent[found_id] = rx_data.battery_percent;
								nodeWaiting[found_id] = false;
								printedError[found_id] = false;
								
								// Battery lock (hysteresis)
								if (rx_data.battery_percent < 10) {
										lowBatLock[found_id] = true;
								} else if (rx_data.battery_percent > 20) {
										lowBatLock[found_id] = false;
								}
								
								// ? DEBUG LOG
								mPrint("NODE %d | UID: %08lX-****-**** | BAT: %d%% | LOCK: %d\r\n",
											 found_id, 
											 rx_data.uid_word0, 
											 rx_data.battery_percent,
											 lowBatLock[found_id]);
						} else if (found_id == -1 && !nodeEnabled[found_id]) {
								// ? UNKNOWN UID WARNING
								mPrint("[WARN] Unknown UID: %08lX-%08lX-%08lX\r\n",
											 rx_data.uid_word0, 
											 rx_data.uid_word1, 
											 rx_data.uid_word2);
						}
						
				} else {
						// ? CHECKSUM ERROR
						mPrint("[WARN] Checksum failed! UID: %08lX\r\n", 
									 rx_data.uid_word0);
				}
		}   
		
		// ============================================
		// TASK 3: UPDATE LEDs & ALARM
		// ============================================
		bool any_alarm = false;
		bool blink = (now / 200) % 2;
		
		for (int i = 1; i <= 6; i++) {
				if (!nodeEnabled[i]) {
						GPIO_SetNodeLED(i, false, false);
						SetConnectionLED(i, false);
						printedError[i] = false;
						continue;
				}
				
				if (now - lastRecv[i] < TIMEOUT_MS) {
						// CONNECTED
						printedError[i] = false;
						SetConnectionLED(i, true); // bat den bao ket noi
						if (lastPercent[i] >= 20) {
								GPIO_SetNodeLED(i, false, true);   // Green
						} else if (lastPercent[i] >= 10) {
								GPIO_SetNodeLED(i, true, false);   // Red
						} else {
								GPIO_SetNodeLED(i, blink, false);  // Red blink
						}
						
				} else {
						// TIMEOUT
						if (nodeWaiting[i] && (now - nodeStartTime[i] < STARTUP_WAIT_MS)) {
								// Waiting for first connection
								GPIO_SetNodeLED(i, false, blink);  // Green blink
								SetConnectionLED(i, false);
								
						} else {
								// Connection lost
								
								GPIO_SetNodeLED(i, false, false);
								SetConnectionLED(i, false);
								// ? PRINT ERROR (once)
								if (!printedError[i]) {
										printedError[i] = true;
										if (nodeWaiting[i]) {
												mPrint("NODE %d | ERROR | NO CONNECT\r\n", i);
										} else {
												mPrint("NODE %d | ERROR | LOST CONNECT\r\n", i);
										}
								}
								any_alarm = true;
						}
				}
		}
		
		// Activate alarm
		GPIO_SetSOS(any_alarm ? blink : false);
		GPIO_SetBuzzer(any_alarm ? blink : false);
		
		HAL_Delay(10);
 }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LED_SOS_Pin|nRF24_CE_Pin|nRF24_CSn_Pin|LED_R5_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LED_GR1_Pin|LED_R1_Pin|LED_GR2_Pin|LED_R2_Pin
                          |LED_GR3_Pin|LED_R3_Pin|LED_GR4_Pin|LED_R4_Pin
                          |LED_GR15_Pin|SIGNAL1_Pin|SIGNAL2_Pin|SIGNAL3_Pin
                          |SIGNAL4_Pin|SIGNAL5_Pin|SIGNAL6_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : BT1_Pin BT2_Pin */
  GPIO_InitStruct.Pin = BT1_Pin|BT2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_SOS_Pin nRF24_CE_Pin nRF24_CSn_Pin LED_R5_Pin */
  GPIO_InitStruct.Pin = LED_SOS_Pin|nRF24_CE_Pin|nRF24_CSn_Pin|LED_R5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BUZZER_Pin */
  GPIO_InitStruct.Pin = BUZZER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  HAL_GPIO_Init(BUZZER_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : nRF24_IRQ_Pin */
  GPIO_InitStruct.Pin = nRF24_IRQ_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(nRF24_IRQ_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_GR1_Pin LED_R1_Pin LED_GR2_Pin LED_R2_Pin
                           LED_GR3_Pin LED_R3_Pin LED_GR4_Pin LED_R4_Pin
                           LED_GR15_Pin SIGNAL1_Pin SIGNAL2_Pin SIGNAL3_Pin
                           SIGNAL4_Pin SIGNAL5_Pin SIGNAL6_Pin */
  GPIO_InitStruct.Pin = LED_GR1_Pin|LED_R1_Pin|LED_GR2_Pin|LED_R2_Pin
                          |LED_GR3_Pin|LED_R3_Pin|LED_GR4_Pin|LED_R4_Pin
                          |LED_GR15_Pin|SIGNAL1_Pin|SIGNAL2_Pin|SIGNAL3_Pin
                          |SIGNAL4_Pin|SIGNAL5_Pin|SIGNAL6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : BT3_Pin BT4_Pin BT5_Pin */
  GPIO_InitStruct.Pin = BT3_Pin|BT4_Pin|BT5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BT6_Pin */
  GPIO_InitStruct.Pin = BT6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BT6_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
