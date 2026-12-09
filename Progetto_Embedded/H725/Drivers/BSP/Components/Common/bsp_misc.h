/**
  ******************************************************************************
  * @file    bsp_misc.h
  * @author  SRA Application Team
  * @brief   Header for common.c module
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BSP_MISC_H__
#define __BSP_MISC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
/* Exported types ------------------------------------------------------------*/
typedef enum
{
  LED_RED = 0,
  LED_GREEN,
  LED_YELLOW,
}Led_TypeDef;

typedef enum
{
  SW_NOT_PRESSED = 0U,
  SW3_PRESSED,
  SW4_PRESSED,
  SW5_PRESSED,
}Switch_TypeDef;

typedef enum
{
  BZ_OFF = 0U,
  BZ_ON,
  BZ_TOGGLE,
  BZ_START_TONE,
  BZ_TUNE1,
  BZ_TUNE2,
}Buzzer_TypeDef;

typedef enum
{
  BLE_DISABLE = 0U,
  BLE_ENABLE,
}Conn_TypeDef;

/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/

/* Button state */
#define BUTTON_RELEASED                   0U
#define BUTTON_PRESSED                    1U
/** Define number of BUTTON            **/


/* BSP Common Error codes */
#define BSP_ERROR_NONE                    0
#define BSP_ERROR_NO_INIT                -1
#define BSP_ERROR_WRONG_PARAM            -2
#define BSP_ERROR_BUSY                   -3
#define BSP_ERROR_PERIPH_FAILURE         -4
#define BSP_ERROR_COMPONENT_FAILURE      -5
#define BSP_ERROR_UNKNOWN_FAILURE        -6
#define BSP_ERROR_UNKNOWN_COMPONENT      -7
#define BSP_ERROR_BUS_FAILURE            -8
#define BSP_ERROR_CLOCK_FAILURE          -9
#define BSP_ERROR_MSP_FAILURE            -10
#define BSP_ERROR_FEATURE_NOT_SUPPORTED      -11

/* BSP BUS error codes */

#define BSP_ERROR_BUS_TRANSACTION_FAILURE    -100
#define BSP_ERROR_BUS_ARBITRATION_LOSS       -101
#define BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE    -102
#define BSP_ERROR_BUS_PROTOCOL_FAILURE       -103

#define BSP_ERROR_BUS_MODE_FAULT             -104
#define BSP_ERROR_BUS_FRAME_ERROR            -105
#define BSP_ERROR_BUS_CRC_ERROR              -106
#define BSP_ERROR_BUS_DMA_FAILURE            -107

/*Frequencies for the buzzer tone*/
#define START_TONE_FREQ                 1000
#define END_TONE_FREQ                    500
#define MID_TONE_FREQ                    800
#define HIGH_TONE_FREQ                  1200
/* Exported functions ------------------------------------------------------- */
int32_t BSP_LED_On(Led_TypeDef Led);
int32_t BSP_LED_Off(Led_TypeDef Led);
int32_t BSP_LED_Toggle(Led_TypeDef Led);
int32_t BSP_LED_GetState(Led_TypeDef Led);
Switch_TypeDef BSP_PB_GetState(void);
void BSP_Buzzer_Ctrl(Buzzer_TypeDef bz_ctrl);
void BSP_Buzzer_SetBuzzerFrequency(uint32_t frequency);
void BSP_Buzzer_PlayTone(uint32_t frequency, uint32_t duration);
void BSP_MotorBrd_Reset(void);
float BSP_Battery_State(void);
void BSP_Debug_Pin_Ctrl(GPIO_PinState Pin_ctrl);

#ifdef __cplusplus
}
#endif

#endif /*__BSP_MISC_H__ */
