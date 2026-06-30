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
#include "../../BMP280/bmp280.h"
#include "../../MPU6050/MPU6050.h"
#include "stdlib.h"
#include "math.h"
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
I2C_HandleTypeDef hi2c1;

RTC_HandleTypeDef hrtc;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
BMP280_HandleTypedef bmp280;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_RTC_Init(void);
static void MX_USART1_UART_Init(void);

/* USER CODE BEGIN PFP */
void run_calib(void);
void apply_calib(void);
void run_launch(void);
void run_recovery(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
typedef enum {
	send_telemetry = 0,
	calibrate = 1,
	launch = 2,
	recover = 3
} commands;

struct telemetry{
	uint8_t state_bits; // u | u | u | u | ground | parachute | motor | calibration
	int16_t altitude; // * 10;
	int16_t pressure; // * 10;
	int16_t temperature; // * 10;
	int16_t angle; // * 10;
	int16_t accel; // * 10;
	int16_t speed; // * 10;
	uint16_t time; // in ms
	int16_t rotation; // * 10;
};

struct mpu{
	float accum_y;
	float accum_z;
	float accum_a;
	float x;
	float y;
	float z;
	float a;
	float cal_x;
	float cal_y;
	float cal_z;
	float cal_a;
	float trsh_x;
	float trsh_y;
	float trsh_z;
	float trsh_a;
};

int32_t base_pressure = 0;
uint32_t t_zero = 0;
struct telemetry telemetry = { .state_bits = 0 };
struct mpu mpu = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

commands command = 0;
uint32_t pressure, humidity;
int32_t temperature;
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
  MX_I2C1_Init();
  MX_RTC_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_UART_Receive_IT(&huart1, &command, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  uint16_t apogee = 0;
  uint32_t prev_time = 0, curr_time, diff;

  float dummy;
  while (1)
  {
	curr_time = HAL_GetTick();
	diff = curr_time - prev_time;
	prev_time = curr_time;
	MPU6050_Read_Gyro(&mpu.x, &mpu.y, &mpu.z);
	MPU6050_Read_Accel(&mpu.a, &dummy, &dummy);
	bmp280_read_fixed(&bmp280, &temperature, &pressure, &humidity);
	apply_calib();
	mpu.accum_y += mpu.y * diff / 1000;
	mpu.accum_z += mpu.z * diff / 1000;
	mpu.accum_a += mpu.a * diff / 1000;

	telemetry.pressure = pressure;
	telemetry.temperature = temperature;
	telemetry.accel = (int16_t) (mpu.a * 10);
	telemetry.rotation = (int16_t) (mpu.x * 10);
	telemetry.speed = (int16_t) (mpu.accum_a * 10);
	telemetry.angle = (int16_t) (acos(cos(mpu.accum_y) * cos(mpu.accum_z)) * 10);
	telemetry.altitude = base_pressure ? (int16_t) (443300 * (1.0 - pow(pressure / base_pressure, 0.1903))): 0;
	telemetry.time = t_zero ? (curr_time - t_zero) / 1000: 0;

	if (!(telemetry.state_bits & (1u << 1)) && command == calibrate) run_calib();
	if ((telemetry.state_bits & 1u) && command == launch) run_launch();
	if ((telemetry.state_bits & (1u << 1)) && command == recover) run_recovery();

	if (telemetry.altitude > apogee) apogee = telemetry.altitude;
	if ((telemetry.state_bits & (1u << 1)) && (telemetry.angle > 450 || apogee - telemetry.altitude > 50)) run_recovery();

	// grounded
	if ((telemetry.state_bits & (1u << 2)) && mpu.x == 0.0f && mpu.y == 0.0f && mpu.z == 0.0f) telemetry.state_bits |= (1u << 3);

	HAL_UART_Transmit(&huart1, (uint8_t *) &telemetry, sizeof(telemetry), 50);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.AsynchPrediv = RTC_AUTO_1_SECOND;
  hrtc.Init.OutPut = RTC_OUTPUTSOURCE_ALARM;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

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
  huart1.Init.BaudRate = 9600;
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
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA1 PA2 PA3 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	HAL_UART_Receive_IT(&huart1, &command, 1);
}

static inline float maxf(float a, float b) { return a > b ? a : b; }

void run_calib(void){
	float dummy;
	telemetry.state_bits |= 1;
	for (uint16_t i = 0; i < 2000; i++){
		MPU6050_Read_Gyro(&mpu.x, &mpu.y, &mpu.z);
		MPU6050_Read_Accel(&mpu.a, &dummy, &dummy);
		mpu.cal_x += mpu.x;
		mpu.cal_y += mpu.y;
		mpu.cal_z += mpu.z;
		mpu.cal_a += mpu.a;
	}
	mpu.cal_x /= 2000;
	mpu.cal_y /= 2000;
	mpu.cal_z /= 2000;
	mpu.cal_a /= 2000;
	mpu.cal_a -= 9.81f;

	for (uint16_t i = 0; i < 500; i++){
		MPU6050_Read_Gyro(&mpu.x, &mpu.y, &mpu.z);
		MPU6050_Read_Accel(&mpu.a, &dummy, &dummy);
		mpu.trsh_x = maxf(fabsf(mpu.x - mpu.cal_x), fabsf(mpu.trsh_x));
		mpu.trsh_y = maxf(fabsf(mpu.y - mpu.cal_y), fabsf(mpu.trsh_y));
		mpu.trsh_z = maxf(fabsf(mpu.x - mpu.cal_z), fabsf(mpu.trsh_z));
		mpu.trsh_a = maxf(fabsf(mpu.a - 9.81f - mpu.cal_a), fabsf(mpu.trsh_a));
	}


	base_pressure = 0;
	for (uint16_t i = 0; i < 1000; i++){
		bmp280_read_fixed(&bmp280, &temperature, &pressure, &humidity);
		base_pressure += pressure;
	}
	base_pressure /= 1000;

	mpu.accum_a = 0;
	mpu.accum_y = 0;
	mpu.accum_z = 0;
	telemetry.altitude = 0;
}

void apply_calib(void){
	if (mpu.x > mpu.trsh_x) mpu.x -= mpu.cal_x;
	else mpu.x = 0;
	if (mpu.y > mpu.trsh_y) mpu.y -= mpu.cal_y;
	else mpu.y = 0;
	if (mpu.z > mpu.trsh_z) mpu.z -= mpu.cal_z;
	else mpu.z = 0;
	if (mpu.a > mpu.trsh_a) mpu.a -= mpu.cal_a;
	else mpu.a = 0;
}

void run_launch(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_SET);
	telemetry.state_bits |= 1u << 1;
	t_zero = HAL_GetTick();
}

void run_recovery(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	telemetry.state_bits |= 1 << 2;
}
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
