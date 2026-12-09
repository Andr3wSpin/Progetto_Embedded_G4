/**
  ******************************************************************************
  * @file    appli_robo_motor.c
  * @author  SRA Application Team
  * @brief   This file provides code for the Robotics applications for motor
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

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/** @addtogroup MAIN_GROUP
  * @{
  */

/** @defgroup USER
  * @brief
  * @{
  */

/* Global variables ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
void ROBO_MOTOR_Info_Print(void);
/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Prints the Robotic Kit Motor board Firmware information
* @note   None
* @param  None
* @retval None
*/
void ROBO_MOTOR_Info_Print(void)
{
    TRACE_I(TF_GENERIC, "Robotics Eval Kit: (%s)\n\r", ROBO_KIT_NAME);
    TRACE_I(TF_GENERIC, "Motor Board Hardware: %s with firmware: %s\n\r\n\r",
            ROBO_MOTOR_BOARD, ROBO_MOTOR_FW);
    TRACE_I(TF_GENERIC, "Motor board FW version info: v%c.%c.%c \n\r\n\r",
          FW_MAJOR, FW_MINOR, FW_PATCH);

    TRACE_I(TF_GENERIC, "Compiled %s %s"
#if defined (__IAR_SYSTEMS_ICC__)
            " (IAR)"
#elif defined (__CC_ARM) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) /* For ARM Compiler 5 and 6 */
            " (KEIL)"
#elif defined (__GNUC__)
            " (STM32CubeIDE)"
#endif /* IDE */
            " (HAL %lu.%lu.%lu_%lu)\r\n",  /* Use %lu for unsigned long */
            __DATE__, __TIME__,
            (unsigned long)(HAL_GetHalVersion() >> 24),
            (unsigned long)((HAL_GetHalVersion() >> 16) & 0xFF),
            (unsigned long)((HAL_GetHalVersion() >> 8) & 0xFF),
            (unsigned long)(HAL_GetHalVersion() & 0xFF));

    TRACE_I(TF_GENERIC, "CPU running at %luMHz\r\nPeripheral Clock at %luMHz\r\n",
            (unsigned long)(HAL_RCC_GetSysClockFreq() / 1000000U), (unsigned long)(HAL_RCC_GetPCLK1Freq() / 1000000U));
    TRACE_I(TF_GENERIC, "System Clock Frequency => %luMHz \r\n", (unsigned long)(HAL_RCC_GetHCLKFreq()/1000000U));
}
/**
* @}
*/
/**
* @}
*/
