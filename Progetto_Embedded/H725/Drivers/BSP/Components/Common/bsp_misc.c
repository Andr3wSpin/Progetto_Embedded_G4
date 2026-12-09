/**
******************************************************************************
* @file    bsp_misc.c
* @author  SRA Application Team
* @brief   This file provides code for the common on board peripherals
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

/* Includes ------------------------------------------------------------------*/

#include "main.h"
#include "adc.h"
#include "bsp_misc.h"
#include "cmsis_os.h"

/** @addtogroup BSP
* @{
*/

/** @defgroup Components
* @brief
* @{
*/


/* Global variables ----------------------------------------------------------*/
extern UART_HandleTypeDef huart3;
extern TIM_HandleTypeDef htim24;
extern int8_t ble_connection_attempt;
Switch_TypeDef SW_State = SW_NOT_PRESSED;
Buzzer_TypeDef BZ_State = BZ_OFF;

uint32_t previous_time = 0;                              /*previous time in ms*/
uint32_t current_time  = 0;                               /*current time in ms*/
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
#define LEDn                            3U
#define COM_POLL_TIMEOUT                1000U
#define VOLT_FACTOR                     2.6f
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

static GPIO_TypeDef* LED_PORT[LEDn] = { PC8_LED1_RED_GPIO_Port, \
  PC7_LED2_GREEN_GPIO_Port, \
    PG8_LED3_YELLOW_GPIO_Port };
static const uint16_t LED_PIN[LEDn]  = { PC8_LED1_RED_Pin, \
  PC7_LED2_GREEN_Pin, \
    PG8_LED3_YELLOW_Pin };

/* Functions Definition ------------------------------------------------------*/

/******************************************************************************
Handling to Control on board LEDs
******************************************************************************/
/**
* @brief  Turns selected LED On.
* @param  Led: LED to be set on
*              This parameter can be one of the following values:
*              @arg  LED1
*              @arg  LED2
*              @arg  LED3
*              @arg  LED4
* @retval HAL status
*/
int32_t BSP_LED_On(Led_TypeDef Led)
{
  HAL_GPIO_WritePin(LED_PORT [Led], LED_PIN [Led], GPIO_PIN_RESET);

  return BSP_ERROR_NONE;
}

/**
* @brief  Turns selected LED Off.
* @param  Led: LED to be set off
*              This parameter can be one of the following values:
*              @arg  LED1
*              @arg  LED2
*              @arg  LED3
*              @arg  LED4
* @retval HAL status
*/
int32_t BSP_LED_Off(Led_TypeDef Led)
{
  HAL_GPIO_WritePin(LED_PORT [Led], LED_PIN [Led], GPIO_PIN_SET);

  return BSP_ERROR_NONE;
}

/**
* @brief  Toggles the selected LED.
* @param  Led: LED to be toggled
*              This parameter can be one of the following values:
*              @arg  LED1
*              @arg  LED2
*              @arg  LED3
*              @arg  LED4
* @retval HAL status
*/
int32_t BSP_LED_Toggle(Led_TypeDef Led)
{
  HAL_GPIO_TogglePin(LED_PORT[Led], LED_PIN[Led]);

  return BSP_ERROR_NONE;
}

/**
* @brief  Get the status of the LED.
* @param  Led: LED for which get the status
*              This parameter can be one of the following values:
*              @arg  LED1
*              @arg  LED2
*              @arg  LED3
*              @arg  LED4
* @retval HAL status (1=high, 0=low)
*/
int32_t BSP_LED_GetState(Led_TypeDef Led)
{
  return (int32_t)(HAL_GPIO_ReadPin (LED_PORT [Led], LED_PIN [Led]) == GPIO_PIN_RESET);
}

/**
* @brief  Returns the selected button state.
* @param  Button Button to be addressed
*                This parameter can be one of the following values:
*                @arg  BUTTON_USER
* @retval The Button GPIO pin value (GPIO_PIN_RESET = button pressed)
*/
Switch_TypeDef BSP_PB_GetState(void)
{
  Switch_TypeDef SW_Handled;

  SW_Handled = SW_State;
  SW_State = SW_NOT_PRESSED;
  return SW_Handled;
}

/**
* @brief  Callback function for handling external GPIO interrupts.
*         Increments the interrupt count when an interrupt is detected.
* @param  GPIO_Pin    The GPIO pin on which the external interrupt occurred.
* @retval None
*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  /* Check if Interrupt is from Switch 3 */
  if(GPIO_Pin == PG7_SW3_Pin)
  {
    SW_State = SW3_PRESSED;
  }
  /* Check if Interrupt is from Switch 4 */
  else if(GPIO_Pin == PG5_SW4_Pin)
  {
    SW_State = SW4_PRESSED;
  }
  /* Check if Interrupt is from Switch 5 */
  else if(GPIO_Pin == PG4_SW5_Pin)
  {
    SW_State = SW5_PRESSED;
  }
}

/******************************************************************************
Debug Log Print using USART3 available on Debug connector (J1, Pin 13, Pin14)
******************************************************************************/

#if defined(__CC_ARM) /* For arm compiler 5 */
#if !defined(__MICROLIB) /* If not Microlib */

struct __FILE
{
  int dummyVar; /*Just for the sake of redefining __FILE, we won't we using it anyways */
};

FILE __stdout;

#endif /* If not Microlib */
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050) /* For arm compiler 6 */
#if !defined(__MICROLIB) /* If not Microlib */
FILE __stdout;
#endif /* If not Microlib */
#endif /* For arm compiler 5 */
#if defined(__ICCARM__) /* For IAR */
size_t __write(int Handle, const unsigned char *Buf, size_t Bufsize)
{
  int i;

  for(i=0; i<Bufsize; i++)
  {
    (void)HAL_UART_Transmit(&huart3, (uint8_t *)&Buf[i], 1, COM_POLL_TIMEOUT);
  }

  return Bufsize;
}
#elif defined(__CC_ARM) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) /* For ARM Compiler 5 and 6 */
int fputc (int ch, FILE *f)
{
  (void)HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, COM_POLL_TIMEOUT);
  return ch;
}
#else /* For GCC Toolchains */
int __io_putchar (int ch)
{
  (void)HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, COM_POLL_TIMEOUT);
  return ch;
}
#endif /* For IAR */
/************************* Debug Log Print Code End Here **********************/
/**
* @brief  Function to set the buzzer frequency for starting
* @param  void
* @retval void
*/
void BSP_Buzzer_SetBuzzerFrequency(uint32_t frequency)
{
  uint32_t F_TIM = 1000000;             /*FREQ_TIM is timer clock frequency*/
  /*Calculate the period (in timer ticks) for the desired frequency*/
  uint32_t period = F_TIM / frequency - 1;
  /*Set the period (and prescaler if necessary) for the timer controlling the buzzer*/
  __HAL_TIM_SET_AUTORELOAD(&htim24, period);
  __HAL_TIM_SET_COMPARE(&htim24, TIM_CHANNEL_2, period / 2); /*50% duty cycle*/
}
/**
* @brief  Function to play a single tone
* @param  void
* @retval void
*/
void BSP_Buzzer_PlayTone(uint32_t frequency, uint32_t duration)
{
  BSP_Buzzer_SetBuzzerFrequency(frequency);
  BSP_Buzzer_Ctrl(BZ_ON);
  HAL_Delay(duration);
  BSP_Buzzer_Ctrl(BZ_OFF);
  HAL_Delay(DELAY_MS_50);
}
/**
* @brief  Controls the Buzzer
* @param  Buzzer beep control input
* @retval void
*/
void BSP_Buzzer_Ctrl(Buzzer_TypeDef bz_ctrl)
{
  switch(bz_ctrl)
  {
    /* Case to switch on the Buzzer */
  case BZ_ON:
    HAL_TIM_PWM_Start(&htim24, TIM_CHANNEL_2);
    TIM24->CCR2 = 125;
    break;
    /* Case to switch off the Buzzer */
  case BZ_OFF:
    HAL_TIM_PWM_Stop(&htim24, TIM_CHANNEL_2);
    TIM24->CCR2 = 0;
    break;
    /* Case to toggle the Buzzer */
  case BZ_TOGGLE:
    break;
    /* Case to play starting tone of the Buzzer */
  case BZ_START_TONE:
    BSP_Buzzer_PlayTone(START_TONE_FREQ, DELAY_MS_500);
    BSP_Buzzer_PlayTone(MID_TONE_FREQ,   DELAY_MS_100);
    BSP_Buzzer_PlayTone(END_TONE_FREQ,   DELAY_MS_500);
    break;
  default:
    break;
  }
}
/**
* @brief  Function to reset the motor control board: STEVAL-ROBKIT1-2
* @param  void
* @retval void
*/
void BSP_MotorBrd_Reset(void)
{
  /* Assert the reset signal by setting the pin low */
  HAL_GPIO_WritePin(PE15_MTR_BRD_GPIO_RST_GPIO_Port, PE15_MTR_BRD_GPIO_RST_Pin, GPIO_PIN_RESET);

  /* Deassert the reset signal by setting the pin high */
  HAL_GPIO_WritePin(PE15_MTR_BRD_GPIO_RST_GPIO_Port, PE15_MTR_BRD_GPIO_RST_Pin, GPIO_PIN_SET);
}

/**
* @brief  To indicate the state of the Battery
* @param  None
* @retval None
*/
float BSP_Battery_State(void)
{
  uint32_t adc_dout;
  float_t batt_volt;
  HAL_StatusTypeDef ADC_status = HAL_OK;

  ADC_status = HAL_ADC_Start(&hadc3);
  if (ADC_status == HAL_OK)
  {
    ADC_status = HAL_ADC_PollForConversion(&hadc3, DELAY_MS_500);

    if (ADC_status == HAL_OK)
    {
      adc_dout = HAL_ADC_GetValue(&hadc3);
      batt_volt = adc_dout * (3.3f / 256.0f);

      /* To calculate the Battery voltage from the Voltage divider circuit */
      /* VOLT_FACTOR= (Voutput = (R1/(R1+R2)*Vinput))*/
      batt_volt = (batt_volt) * VOLT_FACTOR;
    }
    else
    {
      TRACE_I(TF_GENERIC, "ADC Error: Conversion Error\n\r");
    }
  }
  else
  {
    TRACE_I(TF_GENERIC, "ADC Error: Conversion Error\n\r");
  }
  return batt_volt;
}
/**
* @brief  Controls the Debug Pun
* @param  State of the pin
* @retval void
*/
void BSP_Debug_Pin_Ctrl(GPIO_PinState Pin_ctrl)
{
    HAL_GPIO_WritePin(PE8_GPIO40_IO37_GPIO_Port, PE8_GPIO40_IO37_Pin, Pin_ctrl);
}
/**
* @}
*/

/**
* @}
*/
