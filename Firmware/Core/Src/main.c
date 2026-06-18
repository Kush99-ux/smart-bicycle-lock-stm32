/* USER CODE BEGIN Header */
/**
  * SMART LOCK: GPGGA THEFT TRACKING MODE
  * - GPS: Filters only $GPGGA sentences
  * - Normal Locked: GPS is SILENT (no streaming)
  * - Theft Detected: Streams GPGGA continuously until unlocked
  * - 2 second grace period after locking to prevent false alarms
  */
/* USER CODE END Header */

#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- HANDLES --- */
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1; // Bluetooth
UART_HandleTypeDef huart2; // PC
UART_HandleTypeDef huart4; // GPS

/* --- VARIABLES --- */
volatile int lock_state = 0;
volatile int theft_mode = 0;  // NEW: Track if we're in theft mode
int baseline_x = 0;
int THRESHOLD = 150;

uint8_t bt_byte;     // Bluetooth Input
uint8_t gps_byte;    // GPS Input

// GPS Buffer for GPGGA filtering
char gps_buffer[100];
int gps_index = 0;

uint32_t lock_timestamp = 0;  // NEW: Track when we locked
#define GRACE_PERIOD_MS 2000   // 2 second grace period

/* PROTOTYPES */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_ADC1_Init(void);
static void MX_UART4_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_USART1_UART_Init(void);

/* USER CODE BEGIN 0 */

// Helper to print debug messages to Bluetooth
void debug_print(char* msg) {
    HAL_UART_Transmit(&huart1, (uint8_t*)msg, strlen(msg), 100);
}

// --- INTERRUPT CALLBACK ---
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {

    // 1. Bluetooth Command Logic
    if (huart->Instance == USART1) {
        if (bt_byte == 'L' || bt_byte == 'l') lock_state = 1;
        if (bt_byte == 'U' || bt_byte == 'u') {
            lock_state = 0;
            theft_mode = 0;  // Exit theft mode when unlocked
        }
        // Listen for next Bluetooth byte
        HAL_UART_Receive_IT(&huart1, &bt_byte, 1);
    }

    // 2. GPS Logic: GPGGA FILTERING
    if (huart->Instance == UART4) {

        // Only process GPS if we're in THEFT MODE
        if (theft_mode == 1) {

            // Add character to buffer
            if (gps_byte == '\n' || gps_byte == '\r') {
                gps_buffer[gps_index] = '\0';  // Null terminate

                // Check if this is a GPGGA sentence
                if (strncmp(gps_buffer, "$GPGGA", 6) == 0) {
                    // Send the complete GPGGA sentence to Bluetooth
                    HAL_UART_Transmit(&huart1, (uint8_t*)gps_buffer, strlen(gps_buffer), 50);
                    HAL_UART_Transmit(&huart1, (uint8_t*)"\r\n", 2, 10);
                }

                // Reset buffer for next sentence
                gps_index = 0;

            } else {
                // Add character to buffer (with overflow protection)
                if (gps_index < sizeof(gps_buffer) - 1) {
                    gps_buffer[gps_index++] = gps_byte;
                }
            }
        }

        // Always listen for next GPS byte (we just don't send it if not in theft mode)
        HAL_UART_Receive_IT(&huart4, &gps_byte, 1);
    }
}

// Servo Helper
void move_servo(int angle) {
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    int pulse = 1000 + (angle * 1000 / 180);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse);
    HAL_Delay(1000);
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
}
/* USER CODE END 0 */

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM2_Init();
    MX_ADC1_Init();
    MX_UART4_Init();
    MX_USART2_UART_Init();
    MX_USART1_UART_Init();

    // Start Listening
    HAL_UART_Receive_IT(&huart1, &bt_byte, 1);
    HAL_UART_Receive_IT(&huart4, &gps_byte, 1);

    debug_print("\r\n=== SMART LOCK READY ===\r\n");
    debug_print("GPGGA streams only during theft\r\n");

    // Initial Sensor Calibration
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 100);
    baseline_x = HAL_ADC_GetValue(&hadc1);

    int last_state = -1;

    while (1)
    {
        // 1. STATE MACHINE
        if (lock_state == 1) {
            // LOCKED
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET); // Status LED ON

            // Check if grace period has passed
            uint32_t time_since_lock = HAL_GetTick() - lock_timestamp;

            if (time_since_lock > GRACE_PERIOD_MS) {
                // Grace period over - check for theft
                HAL_ADC_Start(&hadc1);
                HAL_ADC_PollForConversion(&hadc1, 100);
                int val = HAL_ADC_GetValue(&hadc1);

                // THEFT DETECTED
                if (abs(val - baseline_x) > THRESHOLD && theft_mode == 0) {
                    // Enter theft mode
                    theft_mode = 1;

                    debug_print("\r\n!!! THEFT DETECTED !!!\r\n");
                    debug_print("Streaming GPGGA...\r\n");

                    // Alarm Sequence
                    for (int i = 0; i < 10; i++) {
                        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);   // Buzzer
                        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_SET);  // Alarm LED
                        HAL_Delay(100);
                        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
                        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
                        HAL_Delay(100);
                    }
                    // Don't reset baseline - stay in theft mode
                }

                // If already in theft mode, keep alarm LED flashing
                if (theft_mode == 1) {
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_SET);
                    HAL_Delay(50);
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
                }
            }
        }
        else {
            // UNLOCKED
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
        }

        // 2. HANDLE LOCK/UNLOCK COMMANDS
        if (lock_state != last_state) {
            if (lock_state == 1) {
                debug_print("\r\nLOCKING...\r\n");
                move_servo(180);

                // Record lock time for grace period
                lock_timestamp = HAL_GetTick();

                // Update baseline after servo moves AND grace period
                HAL_Delay(GRACE_PERIOD_MS);
                HAL_ADC_Start(&hadc1);
                HAL_ADC_PollForConversion(&hadc1, 100);
                baseline_x = HAL_ADC_GetValue(&hadc1);

                debug_print("Grace period complete. Monitoring...\r\n");

            } else {
                debug_print("\r\nUNLOCKING...\r\n");
                move_servo(0);
                theft_mode = 0;  // Exit theft mode
                gps_index = 0;   // Clear GPS buffer
                debug_print("GPS streaming stopped.\r\n");
            }
            last_state = lock_state;
        }

        HAL_Delay(100);
    }
}

/* CONFIGURATION (Standard for your board) */
void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1);
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1|RCC_PERIPHCLK_USART2|RCC_PERIPHCLK_UART4|RCC_PERIPHCLK_TIM2|RCC_PERIPHCLK_ADC12;
    PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
    PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
    PeriphClkInit.Uart4ClockSelection = RCC_UART4CLKSOURCE_PCLK1;
    PeriphClkInit.Adc12ClockSelection = RCC_ADC12PLLCLK_DIV1;
    PeriphClkInit.Tim2ClockSelection = RCC_TIM2CLK_HCLK;
    HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);
}
static void MX_USART1_UART_Init(void) {
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 38400;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&huart1);
}
static void MX_USART2_UART_Init(void) {
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    HAL_UART_Init(&huart2);
}
static void MX_UART4_Init(void) {
    huart4.Instance = UART4;
    huart4.Init.BaudRate = 9600;
    huart4.Init.WordLength = UART_WORDLENGTH_8B;
    huart4.Init.StopBits = UART_STOPBITS_1;
    huart4.Init.Parity = UART_PARITY_NONE;
    huart4.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&huart4);
}
static void MX_ADC1_Init(void) {
    ADC_MultiModeTypeDef multimode = {0};
    ADC_ChannelConfTypeDef sConfig = {0};
    hadc1.Instance = ADC1;
    hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;
    hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    HAL_ADC_Init(&hadc1);
    multimode.Mode = ADC_MODE_INDEPENDENT;
    HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode);
    sConfig.Channel = ADC_CHANNEL_2;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SingleDiff = ADC_SINGLE_ENDED;
    sConfig.SamplingTime = ADC_SAMPLETIME_601CYCLES_5;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
}
static void MX_TIM2_Init(void) {
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    TIM_OC_InitTypeDef sConfigOC = {0};
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 71;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 19999;
    HAL_TIM_PWM_Init(&htim2);
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig);
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1);
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}
static void MX_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
void Error_Handler(void) { __disable_irq(); while (1) {} }
