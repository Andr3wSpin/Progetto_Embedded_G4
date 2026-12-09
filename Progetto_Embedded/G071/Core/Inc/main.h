/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdint.h>
#include "imu.h"
#include "encoder.h"
#include "message.h"
#include "command.h"
#include "motion_control.h"
#include "trace.h"
#include "appli_robo_motor.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim16;
extern TIM_HandleTypeDef htim17;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart1;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
typedef enum
{
  RED,
  GREEN,
  YELLOW
}LedType_t;
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define PC13_INTERRUPT_Pin GPIO_PIN_13
#define PC13_INTERRUPT_GPIO_Port GPIOC
#define PC13_INTERRUPT_EXTI_IRQn EXTI4_15_IRQn
#define MCU_MOTOR_A_ENCODER_A_Pin GPIO_PIN_0
#define MCU_MOTOR_A_ENCODER_A_GPIO_Port GPIOA
#define PA2_USART2_TX_Pin GPIO_PIN_2
#define PA2_USART2_TX_GPIO_Port GPIOA
#define PA3_USART2_RX_Pin GPIO_PIN_3
#define PA3_USART2_RX_GPIO_Port GPIOA
#define PA5_SW1_EXTI5_Pin GPIO_PIN_5
#define PA5_SW1_EXTI5_GPIO_Port GPIOA
#define PA5_SW1_EXTI5_EXTI_IRQn EXTI4_15_IRQn
#define PA6_SW2_EXTI6_Pin GPIO_PIN_6
#define PA6_SW2_EXTI6_GPIO_Port GPIOA
#define PA6_SW2_EXTI6_EXTI_IRQn EXTI4_15_IRQn
#define PB0_SW3_EXTI10_Pin GPIO_PIN_0
#define PB0_SW3_EXTI10_GPIO_Port GPIOB
#define PB0_SW3_EXTI10_EXTI_IRQn EXTI0_1_IRQn
#define LSM6DSR_INT1_Pin GPIO_PIN_1
#define LSM6DSR_INT1_GPIO_Port GPIOB
#define LSM6DSR_INT1_EXTI_IRQn EXTI0_1_IRQn
#define LSM6DSR_INT2_Pin GPIO_PIN_2
#define LSM6DSR_INT2_GPIO_Port GPIOB
#define LSM6DSR_INT2_EXTI_IRQn EXTI2_3_IRQn
#define PB10_PHASE_A_Pin GPIO_PIN_10
#define PB10_PHASE_A_GPIO_Port GPIOB
#define PB11_PHASE_B_Pin GPIO_PIN_11
#define PB11_PHASE_B_GPIO_Port GPIOB
#define PB13_LED3_Pin GPIO_PIN_13
#define PB13_LED3_GPIO_Port GPIOB
#define PB14_LED2_Pin GPIO_PIN_14
#define PB14_LED2_GPIO_Port GPIOB
#define PB15_LED1_Pin GPIO_PIN_15
#define PB15_LED1_GPIO_Port GPIOB
#define MCU_MOTOR_B_ENCODER_B_Pin GPIO_PIN_6
#define MCU_MOTOR_B_ENCODER_B_GPIO_Port GPIOC
#define PC7_SW4_EXTI7_Pin GPIO_PIN_7
#define PC7_SW4_EXTI7_GPIO_Port GPIOC
#define PC7_SW4_EXTI7_EXTI_IRQn EXTI4_15_IRQn
#define I2C2_SCL_Pin GPIO_PIN_11
#define I2C2_SCL_GPIO_Port GPIOA
#define I2C2_SDA_Pin GPIO_PIN_12
#define I2C2_SDA_GPIO_Port GPIOA
#define PA13_SYS_SWDIO_Pin GPIO_PIN_13
#define PA13_SYS_SWDIO_GPIO_Port GPIOA
#define PA14_SYS_SWCLK_Pin GPIO_PIN_14
#define PA14_SYS_SWCLK_GPIO_Port GPIOA
#define PA15_EN_FAULT_Pin GPIO_PIN_15
#define PA15_EN_FAULT_GPIO_Port GPIOA
#define PD1_PWM_REF_Pin GPIO_PIN_1
#define PD1_PWM_REF_GPIO_Port GPIOD
#define STBY_RESET_Pin GPIO_PIN_2
#define STBY_RESET_GPIO_Port GPIOD
#define MCU_MOTOR_A_ENCODER_B_Pin GPIO_PIN_3
#define MCU_MOTOR_A_ENCODER_B_GPIO_Port GPIOB
#define MCU_MOTOR_B_ENCODER_A_Pin GPIO_PIN_5
#define MCU_MOTOR_B_ENCODER_A_GPIO_Port GPIOB
#define PB6_USART1_TX_Pin GPIO_PIN_6
#define PB6_USART1_TX_GPIO_Port GPIOB
#define PB7_USART1_RX_Pin GPIO_PIN_7
#define PB7_USART1_RX_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define FW_VER                 "2.0.0"           /* current fw version */
#define REAL_MAX_ENGINE        1.0              /* real max engine power, hardcoded, between 0 and 1 */

#define SINGLE_MOTOR_CTRL      0                /* Both motor are controlled simultaneously */
#define DUAL_MOTOR_CTRL        1                /* Both motor are controlled independently */
#define LINEAR_SPEED_INIT      10               /* cm/s */
#define ANGULAR_SPEED_INIT     7                /* in % */
#define RADIUS_INIT            (11.5/2)         /* radius to be run during curve command */
#define DEB_FACTOR             300


#define MIN(x,y)             	( ((x)<(y)) ? (x) : (y) )
#define MAX(x,y)             	( ((x)>(y)) ? (x) : (y) )
#define SIGN(x)              	(((x)>0) ? 1 : -1)
#define CLAMP(x, min, max)   	MIN(MAX(x,min), max)
#define FALSE 0
#define TRUE 1


#define MAXFLOAT    3.40282347e+38F

#define M_E	        2.7182818284590452354
#define M_LOG2E     1.4426950408889634074
#define M_LOG10E    0.43429448190325182765
#define M_LN2       _M_LN2
#define M_LN10      2.30258509299404568402
#define M_PI        3.14159265358979323846
#define M_PI_2      1.57079632679489661923
#define M_PI_4      0.78539816339744830962
#define M_1_PI      0.31830988618379067154
#define M_2_PI      0.63661977236758134308
#define M_2_SQRTPI  1.12837916709551257390
#define M_SQRT2     1.41421356237309504880
#define M_SQRT1_2   0.70710678118654752440


#define A_DX_Pin GPIO_PIN_0
#define A_DX_GPIO_Port GPIOA
#define A_DX_EXTI_IRQn EXTI0_1_IRQn

#define A_SX_Pin GPIO_PIN_6
#define A_SX_GPIO_Port GPIOC
#define A_SX_EXTI_IRQn EXTI4_15_IRQn

#define B_DX_Pin GPIO_PIN_3
#define B_DX_GPIO_Port GPIOB

#define B_SX_Pin GPIO_PIN_5
#define B_SX_GPIO_Port GPIOB
#define B_SX_EXTI_IRQn EXTI4_15_IRQn

#define MOTOR_SX TIM_CHANNEL_1
#define MOTOR_DX TIM_CHANNEL_2


#define PH_B_Pin PB11_PHASE_B_Pin
#define PH_B_GPIO_Port PB11_PHASE_B_GPIO_Port

#define PH_A_Pin PB10_PHASE_A_Pin
#define PH_A_GPIO_Port PB10_PHASE_A_GPIO_Port

#define EN_B_Pin GPIO_PIN_7
#define EN_B_GPIO_Port GPIOA

#define EN_A_Pin GPIO_PIN_10
#define EN_A_GPIO_Port GPIOA

#define REF_Pin GPIO_PIN_0
#define REF_GPIO_Port GPIOA

#define STBY_Pin STBY_RESET_Pin
#define STBY_GPIO_Port STBY_RESET_GPIO_Port

#define HUART_MSG huart2
#define HUART_BT huart1

#define HTIM_PWM_SX htim16
#define HTIM_PWM_DX htim1
#define HTIM_SPEED htim17
#define HTIM_ENC_SX htim3
#define HTIM_ENC_DX htim2

#define MOTOR TIM_CHANNEL_1

#define PB0_SW3_EXTI0_Pin GPIO_PIN_0
#define PB0_SW3_EXTI0_GPIO_Port GPIOB
#define PB0_SW3_EXTI0_EXTI_IRQn EXTI0_1_IRQn
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
