/* USER CODE BEGIN Header */
/**
******************************************************************************
* @file           : main.c
* @brief          : Main program body
******************************************************************************
* @attention
*
* Copyright (c) 2024 STMicroelectronics.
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
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#if defined(__ICCARM__)
/* New definition from EWARM V9, compatible with EWARM8 */
int iar_fputc(int ch);
#define PUTCHAR_PROTOTYPE int iar_fputc(int ch)

#elif defined (__CC_ARM) || defined(__ARMCC_VERSION)
/* ARM Compiler 5/6 */
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)

#elif defined(__GNUC__)
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#endif /* __ICCARM__ */

#define RxSIZE 255
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint8_t rx_char[2];
uint32_t i = 0;
volatile int32_t rx_datalength = 0;
volatile uint8_t flagUart = 0;
volatile uint8_t from_uart_num = 0;
enum FSM_motorCtrl FSM_motion_status = FSM_INIT;
volatile uint32_t mMCUfreq, mUART7freq, mI2C5freq, mTIM2freq;
extern uint8_t sw1_state, sw2_state, sw3_state, sw4_state;
uint32_t previousMillis = 0;
uint32_t currentMillis = 0;
CUSTOM_MOTION_SENSOR_Axes_t acc, gyro;
extern uint8_t err;
extern uint8_t succ;
extern uint8_t ibc_test;
uint8_t data_buffer[100];
uint8_t recvd_data;
uint32_t count = 0;
uint8_t RxData[RxSIZE];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void LED_Off(LedType_t LED_Color);
void LED_On(LedType_t LED_Color);
void Error_Handler_Led();
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  int32_t retVal = BSP_ERROR_NONE;

  message Rpi;
  Rpi.linearSpeed   = LINEAR_SPEED_INIT;  /* default forward speed */
  Rpi.linearRSpeed  = Rpi.linearSpeed;    /* default forward speed */
  Rpi.linearLSpeed  = Rpi.linearSpeed;    /* default forward speed */
  Rpi.ctrlType      = SINGLE_MOTOR_CTRL;  /* default motor control type */
  Rpi.angularSpeed  = ANGULAR_SPEED_INIT; /* default rotation speed percentage */
  Rpi.curveRadius	= (int16_t)RADIUS_INIT;		  	/* default radius */
  Rpi.state         = 0;
  Rpi.position      = 0;
  Rpi.theta         = 0;
  Rpi.time          = 0;
  Rpi.distance      = 0;
  Rpi.use_ramp	    = FALSE;
  Rpi.write_uart    = FALSE;
  int8_t newRpiMsg  = 0;
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM16_Init();
  MX_TIM17_Init();
  /* USER CODE BEGIN 2 */

  if(HAL_I2C_EnableListen_IT(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /* init IMU sensor */
  retVal = init_imu();
  if (retVal != BSP_ERROR_NONE)
    TRACE_I(TF_GENERIC,"IMU ERR");

  HAL_Delay(500);
  LED_Off(RED);
  LED_Off(GREEN);
  LED_Off(YELLOW);
  init_encoder();
  HAL_TIM_Base_Start_IT(&HTIM_SPEED);
  HAL_UARTEx_ReceiveToIdle_IT(&HUART_MSG, (uint8_t*)RxData, RxSIZE);
  HAL_UARTEx_ReceiveToIdle_IT(&HUART_BT, (uint8_t*)RxData, RxSIZE);
  HAL_TIM_Encoder_Start(&HTIM_ENC_DX, TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&HTIM_ENC_SX, TIM_CHANNEL_ALL);

  /* Enable Motors  */
  enable_motors();

  HAL_Delay(1000);
  resetCommand(&Rpi); /* reset command */
  ROBO_MOTOR_Info_Print();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      if(flagUart)
      {
        /* parsing of new command */
        newRpiMsg = parseUart(&Rpi, (char *) (char *)&RxData);
        if(newRpiMsg)
        {
          memset(RxData, 0, sizeof(RxData));
          executeCommand(&Rpi);
        }
        else
        {
          TRACE_I(TF_GENERIC," WRONG COMMAND: %s\r\n", RxData);
          memset(RxData, 0, sizeof(RxData));
        }
        flagUart = RESET;

      }

      FSM_motion_status = fsm_motion_control(FSM_motion_status, &Rpi); /* perform one pass of the FSM */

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

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV4;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
/**
* @brief  Turn off the specified LED.
* @param  LED_Color: LED identifier (RED, GREEN, YELLOW).
* @retval None
*/
void LED_Off(LedType_t LED_Color)
{
  switch (LED_Color)
  {
  case   RED:
    HAL_GPIO_WritePin(PB15_LED1_GPIO_Port, PB15_LED1_Pin, GPIO_PIN_SET);
    break;
  case GREEN:
    HAL_GPIO_WritePin(PB14_LED2_GPIO_Port, PB14_LED2_Pin, GPIO_PIN_SET);
    break;
  case YELLOW:
    HAL_GPIO_WritePin(PB13_LED3_GPIO_Port, PB13_LED3_Pin, GPIO_PIN_SET);
    break;
  default:
    break;
  }
}

/**
* @brief  Turn on the specified LED.
* @param  LED_Color: LED identifier (RED, GREEN, YELLOW).
* @retval None
*/
void LED_On(LedType_t LED_Color)
{
  switch (LED_Color)
  {
  case   RED:
    HAL_GPIO_WritePin(PB15_LED1_GPIO_Port, PB15_LED1_Pin, GPIO_PIN_RESET);
    break;
  case GREEN:
    HAL_GPIO_WritePin(PB14_LED2_GPIO_Port, PB14_LED2_Pin, GPIO_PIN_RESET);
    break;
  case YELLOW:
    HAL_GPIO_WritePin(PB13_LED3_GPIO_Port, PB13_LED3_Pin, GPIO_PIN_RESET);
    break;
  default:
    break;
  }
}

/**
* @brief  UART receive event callback.
*         Handles UART reception completion and triggers next reception.
* @param  huart: Pointer to UART handle.
* @param  Size: Number of bytes received.
* @retval None
*/
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
  RxData[Size] = '\0';
  HAL_UARTEx_ReceiveToIdle_IT(&HUART_MSG, (uint8_t*)RxData, 30);
  HAL_UARTEx_ReceiveToIdle_IT(&HUART_BT, (uint8_t*)RxData, 30);
  flagUart = 1;
}

/**
* @brief  UART error callback.
*         Handles UART overrun error and restarts reception.
* @param  huart: Pointer to UART handle.
* @retval None
*/
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  if(huart->ErrorCode == HAL_UART_ERROR_ORE)
  {
    if(huart == &HUART_BT)
    {
      __HAL_UART_FLUSH_DRREGISTER(&HUART_BT);
      __HAL_UART_CLEAR_FLAG(&HUART_BT, UART_CLEAR_OREF);
      HAL_UARTEx_ReceiveToIdle_IT(&HUART_BT, (uint8_t*)RxData, 30);
    }
    else if(huart == &HUART_MSG)
    {
      __HAL_UART_FLUSH_DRREGISTER(&HUART_MSG);
      __HAL_UART_CLEAR_FLAG(&HUART_MSG, UART_CLEAR_OREF);
      HAL_UARTEx_ReceiveToIdle_IT(&HUART_MSG, (uint8_t*)RxData, 30);
    }
    flagUart = 1;
  }
}

/**
* @brief  I2C listen complete callback.
*         Re-enables I2C listen interrupt.
* @param  hi2c: Pointer to I2C handle.
* @retval None
*/
void HAL_I2C_ListenCpltCallback (I2C_HandleTypeDef *hi2c)
{
  HAL_I2C_EnableListen_IT(hi2c);
}

/**
* @brief  I2C address matched callback.
*         Starts I2C slave receive or triggers error if unsupported direction.
* @param  hi2c: Pointer to I2C handle.
* @param  TransferDirection: Direction of transfer (transmit or receive).
* @param  AddrMatchCode: Matched address code.
* @retval None
*/
void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode)
{
  if(TransferDirection == I2C_DIRECTION_TRANSMIT)  /* if the master wants to transmit the data */
  {
    HAL_I2C_Slave_Sequential_Receive_IT(hi2c, RxData, sizeof(RxData), I2C_FIRST_AND_LAST_FRAME);
  }
  else  /* master requesting the data is not supported yet */
  {
    Error_Handler();
  }
}

/**
* @brief  I2C slave receive complete callback.
*         Increments receive count.
* @param  hi2c: Pointer to I2C handle.
* @retval None
*/
void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  count++;
}

/**
* @brief  I2C error callback.
*         Re-enables I2C listen interrupt on error.
* @param  hi2c: Pointer to I2C handle.
* @retval None
*/
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
  HAL_I2C_EnableListen_IT(hi2c);
}

/**
* @brief  GPIO EXTI rising edge callback.
*         Handles button press events with debounce and triggers actions accordingly.
* @param  GPIO_Pin: GPIO pin number that triggered the interrupt.
* @retval None
*/
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
  currentMillis = HAL_GetTick();

    if((GPIO_Pin == PC7_SW4_EXTI7_Pin) && (currentMillis - previousMillis > DEB_FACTOR))
    {
      char str1[] = "start_forward_distance 60";
      /* copying str1 to RxData */
      strcpy((char*)RxData, str1);
      flagUart = 1;
    }
    else if ((GPIO_Pin == PB0_SW3_EXTI0_Pin) && (currentMillis - previousMillis > DEB_FACTOR))
    {
      char str1[] = "angle_control -90";
      /* copying str1 to RxData */
      strcpy((char*)RxData, str1);
      flagUart = 1;
    }
    else if ((GPIO_Pin == PA6_SW2_EXTI6_Pin) && (currentMillis - previousMillis > DEB_FACTOR))
    {
      char str1[] = "angle_control 90";
      /* copying str1 to RxData */
      strcpy((char*)RxData, str1);
      flagUart = 1;
    }
    else if ((GPIO_Pin == PA5_SW1_EXTI5_Pin) && (currentMillis - previousMillis > DEB_FACTOR))
    {
    }
}

/**
* @brief  Timer period elapsed callback.
*         Called when timer interrupt occurs, updates encoder values if timer matches.
* @param  htim: Pointer to timer handle.
* @retval None
*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim == &HTIM_SPEED)
    update_encoders();
}

/**
* @brief  Error handler that toggles LED indefinitely to indicate error state.
* @retval None
*/
void Error_Handler_Led(void)
{
  while (1)
  {
    HAL_Delay(200);
    HAL_GPIO_TogglePin(PB14_LED2_GPIO_Port, PB14_LED2_Pin);
  }
}

#if defined(__ICCARM__)
size_t __write(int Handle, const unsigned char *Buf, size_t Bufsize)
{
  int i;

  for(i=0; i<Bufsize; i++)
  {
    (void)HAL_UART_Transmit(&huart2, (uint8_t *)&Buf[i], 1, HAL_MAX_DELAY);
  }

  return Bufsize;
}
#elif defined (__CC_ARM) || defined(__ARMCC_VERSION)
#include <stdio.h>
FILE __stdout;
FILE __stdin;
int fputc(int ch, FILE *f)
{
    (void) HAL_UART_Transmit(&huart2, (uint8_t *) &ch, 1, HAL_MAX_DELAY);

  return 1;
}

#elif defined(__GNUC__)
int __io_putchar(int ch)
{
  (void) HAL_UART_Transmit(&huart2, (uint8_t *) &ch, 1, HAL_MAX_DELAY);
  return ch;
}
#endif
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
