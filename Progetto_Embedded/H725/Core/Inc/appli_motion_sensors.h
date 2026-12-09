/**
  ******************************************************************************
  * @file    appli_motion_sensors.h
  * @author  SRA Application Team
  * @brief   Header for appli_motion_sensors.c module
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
#ifndef __APPLI_MOTION_SENSORS_H__
#define __APPLI_MOTION_SENSORS_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "custom_motion_sensors.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
int32_t APPLI_SENSOR_IMU_Init(void);
int32_t APPLI_SENSOR_Mag_Init(void);
int32_t APPLI_SENSOR_Mag_GetAxes(CUSTOM_MOTION_SENSOR_Axes_t* magneto);
int32_t APPLI_SENSOR_Accelero_GetAxes(CUSTOM_MOTION_SENSOR_Axes_t* acc);
int32_t APPLI_SENSOR_Gyro_GetAxes(CUSTOM_MOTION_SENSOR_Axes_t* gyro);

#ifdef __cplusplus
}
#endif

#endif /*APPLI_MOTION_SENSORS_H */
