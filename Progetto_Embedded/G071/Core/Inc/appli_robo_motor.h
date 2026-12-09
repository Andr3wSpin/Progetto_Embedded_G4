/**
  ******************************************************************************
  * @file    appli_robo_motor.h
  * @author  SRA Application Team
  * @brief   Header for appli_robo_motor.c module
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __APPLI_ROBO_MOTOR_H__
#define __APPLI_ROBO_MOTOR_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
#define ROBO_KIT_NAME                   "STEVAL-ROBKIT1"
#define ROBO_MOTOR_BOARD	        "STEVAL-ROBKIT1-2"
#define ROBO_MOTOR_FW                   "STSW-ROBKIT1-2"
#define FW_MAJOR                        '2'
#define FW_MINOR                        '1'
#define FW_PATCH                        '0'
/* Exported functions ------------------------------------------------------- */
void ROBO_MOTOR_Info_Print(void);

#ifdef __cplusplus
}
#endif

#endif /*APPLI_ROBO_MOTOR_H */
