/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define WIFI_SSID "Ranhuiming"
#define WIFI_PASSWORD "3424230727"

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
__IO uint32_t oledTick = 0;
Sound_Sensor_Typedef sound_sensor;
Vibration_Typedef vibration_sensor;
PIR_Typedef PIR_sensor;
DHT11_Typedef DHT11_sensor;
Flame_Typedef Flame_sensor;

Command command;
uint8_t readBuffer[10];        // 串口接收数组
uint8_t uart_receive_flag = 0; // 0未接收
bool relay_state = false;
bool Alarm_Lamp_state = false;
#if WIFI_ESP_01S
const char *hotspot_ssid = "Ranhuiming";
const char *hotspot_password = "3424230727";
#endif

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HardWare_Init(void);
void OLED_Process(void);
void Uart_Test(void);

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
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HardWare_Init();
  HAL_TIM_Base_Start_IT(&htim2);
  HAL_UARTEx_ReceiveToIdle_IT(&huart1, readBuffer, sizeof(readBuffer));

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    OLED_Process();
    key_scan();
    sound_sensor.Alarm(&sound_sensor);
    vibration_sensor.Alarm(&vibration_sensor);
    PIR_sensor.Alarm(&PIR_sensor);
    Flame_sensor.Alarm(&Flame_sensor);
    DHT11_sensor.Read_Data(&DHT11_sensor);
    Alarm_Process(&Flame_sensor, &PIR_sensor, &sound_sensor, &vibration_sensor);
    // Uart_Test();

    // HAL_Delay(10); //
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

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

// 硬件初始化
void HardWare_Init()
{
  OLED_Init();

  sound_sensor = Create_Sound_Sensor(GPIOA, GPIO_PIN_2);
  sound_sensor.Init(&sound_sensor);

  vibration_sensor = Create_Vibration_Sensor(GPIOA, GPIO_PIN_3);
  vibration_sensor.Init(&vibration_sensor);

  PIR_sensor = Create_PIR_Sensor(GPIOA, GPIO_PIN_4);
  PIR_sensor.Init(&PIR_sensor);

  Flame_sensor = Create_Flame_Sensor(GPIOB, GPIO_PIN_0);
  Flame_sensor.Init(&Flame_sensor);

  DHT11_sensor = Create_DHT11_Sensor(GPIOA, GPIO_PIN_5);
  DHT11_sensor.Init(&DHT11_sensor);

  command = Create_Command_Objection(4, 128);
  command.Init(&command);

  ESP_Init();
  ESP_ConnectWiFi(WIFI_SSID, WIFI_PASSWORD);
  ESP_StartTCPServer();
  ESP_UART_StartReceive();
}

void OLED_Process()
{
  if (uwTick - oledTick < 100)
    return;
  oledTick = uwTick;

  OLED_ShowString(1, 1, "temperature:");
  OLED_ShowNum(1, 13, DHT11_sensor.temperature, 2);
  OLED_ShowString(1, 15, "`C");
  OLED_ShowString(3, 1, "humidity:");
  OLED_ShowNum(3, 10, DHT11_sensor.humidity, 2);
  OLED_ShowChar(3, 12, '%');

  // OLED_ShowSignedNum(4, 1, command.commandLength, 2);
}

// void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
// {
//   if (huart == &huart1)
//   {
//     uart_receive_flag = 1;
//     Command_Write(&command, readBuffer, Size);
//     HAL_UARTEx_ReceiveToIdle_IT(&huart1, readBuffer, sizeof(readBuffer));
//   }
// }

// void Uart_Test()
// {
//   Command_GetCommand(&command);
//   if (command.commandLength != 0 && uart_receive_flag)
//   {
//     uart_receive_flag = 0;
//     HAL_UART_Transmit(&huart1, command.data, command.commandLength, HAL_MAX_DELAY);
//     // Uart_Print("%s\r\n", command.data);
//   }
// }

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  volatile static uint16_t lamp_cnt = 0;
  if (htim->Instance == TIM2)
  {
    lamp_cnt = (lamp_cnt++ < 200) ? lamp_cnt : 0;
    if (!lamp_cnt && Alarm_Lamp_state == true)
    {
      HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0);
    }
  }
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
#ifdef USE_FULL_ASSERT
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
