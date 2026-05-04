/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : USART LED Remote Control
  ******************************************************************************
  * Лабораторна робота: USART interface
  *
  * Завдання:
  * Реалізувати віддалене керування світлодіодами на платі STM32F407
  * за допомогою USART інтерфейсу.
  *
  * PC Master -> STM32F407 Slave
  *
  * USART settings:
  * Baud Rate: 19200
  * Word Length: 8 bits
  * Parity: None
  * Stop Bits: 1
  * Hardware Flow Control: None
  *
  * Команди:
  * g - перемкнути GREEN LED
  * o - перемкнути ORANGE LED
  * r - перемкнути RED LED
  * b - перемкнути BLUE LED
  * a - увімкнути всі LED
  * x - вимкнути всі LED
  * h - показати меню
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"

/* USER CODE BEGIN Includes */
#include <string.h>
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */

/* Змінна для прийому одного символу з PuTTY */
uint8_t rxData;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART3_UART_Init(void);

/* USER CODE BEGIN PFP */
void UART_SendText(char *text);
void PrintMenu(void);
void ProcessCommand(uint8_t command);
/* USER CODE END PFP */

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART3_UART_Init();

  /* USER CODE BEGIN 2 */

  /* На старті вимикаємо всі світлодіоди */
  HAL_GPIO_WritePin(
      GPIOD,
      GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
      GPIO_PIN_RESET
  );

  UART_SendText("\r\n========================================\r\n");
  UART_SendText("STM32F407 UART LED CONTROL\r\n");
  UART_SendText("USART3: 19200 baud, 8N1\r\n");
  UART_SendText("PC Master -> STM32F407 Slave\r\n");
  UART_SendText("========================================\r\n");

  PrintMenu();

  /* USER CODE END 2 */

  while (1)
  {
    /* Приймаємо 1 символ з PuTTY */
    if (HAL_UART_Receive(&huart3, &rxData, 1, HAL_MAX_DELAY) == HAL_OK)
    {
      ProcessCommand(rxData);
    }
  }
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType =
      RCC_CLOCKTYPE_HCLK |
      RCC_CLOCKTYPE_SYSCLK |
      RCC_CLOCKTYPE_PCLK1 |
      RCC_CLOCKTYPE_PCLK2;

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
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 19200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;

  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Увімкнення тактування порту D */
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /* Початково вимикаємо всі LED */
  HAL_GPIO_WritePin(
      GPIOD,
      GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
      GPIO_PIN_RESET
  );

  /* PD12, PD13, PD14, PD15 як виходи для світлодіодів */
  GPIO_InitStruct.Pin =
      GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;

  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */

/**
  * @brief Відправлення тексту у PuTTY
  */
void UART_SendText(char *text)
{
  HAL_UART_Transmit(
      &huart3,
      (uint8_t *)text,
      strlen(text),
      HAL_MAX_DELAY
  );
}

/**
  * @brief Виведення меню команд у PuTTY
  */
void PrintMenu(void)
{
  UART_SendText("\r\nCommands:\r\n");
  UART_SendText("g - toggle GREEN LED\r\n");
  UART_SendText("o - toggle ORANGE LED\r\n");
  UART_SendText("r - toggle RED LED\r\n");
  UART_SendText("b - toggle BLUE LED\r\n");
  UART_SendText("a - turn ON all LEDs\r\n");
  UART_SendText("x - turn OFF all LEDs\r\n");
  UART_SendText("h - show help menu\r\n");
  UART_SendText("----------------------------------------\r\n");
}

/**
  * @brief Обробка символу, отриманого з PuTTY
  */
void ProcessCommand(uint8_t command)
{
  switch (command)
  {
    case 'g':
    case 'G':
      HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
      UART_SendText("GREEN LED toggled\r\n");
      break;

    case 'o':
    case 'O':
      HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
      UART_SendText("ORANGE LED toggled\r\n");
      break;

    case 'r':
    case 'R':
      HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
      UART_SendText("RED LED toggled\r\n");
      break;

    case 'b':
    case 'B':
      HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_15);
      UART_SendText("BLUE LED toggled\r\n");
      break;

    case 'a':
    case 'A':
      HAL_GPIO_WritePin(
          GPIOD,
          GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
          GPIO_PIN_SET
      );
      UART_SendText("ALL LEDs ON\r\n");
      break;

    case 'x':
    case 'X':
      HAL_GPIO_WritePin(
          GPIOD,
          GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
          GPIO_PIN_RESET
      );
      UART_SendText("ALL LEDs OFF\r\n");
      break;

    case 'h':
    case 'H':
      PrintMenu();
      break;

    case '\r':
    case '\n':
      break;

    default:
      UART_SendText("Unknown command. Press h for help.\r\n");
      break;
  }
}

/* USER CODE END 4 */

/**
  * @brief Error Handler
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();

  while (1)
  {
    /* Якщо сталася помилка — швидко блимає червоний LED */
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
    HAL_Delay(200);
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
