/**
  ******************************************************************************
  * @file    robo_appli.h
  * @author  SRA Application Team
  * @brief   Header for appli_robo.c module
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
#ifndef __APPLI_ROBO_H__
#define __APPLI_ROBO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
typedef enum
{
  ROBO_IDLE = 0,
  ROBO_DRIVE,
  ROBO_AUTOPILOT,
  ROBO_FOLLOWME,
}ROBO_ModeTypeDef;

/* Enum to define error codes */
typedef enum {
  ERROR_FW_VER_MISMATCH = 1,
  /* Add more application error codes here */
} ErrorCode_t;
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void ROBO_Appli_Init(void);
void ROBO_Process(void);

#ifdef __cplusplus
}
#endif

#endif /*__APPLI_ROBO_H__ */
