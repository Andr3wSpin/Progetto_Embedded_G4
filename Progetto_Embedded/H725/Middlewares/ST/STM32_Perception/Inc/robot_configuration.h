/**
  ******************************************************************************
  * @file    robot_configuration.h
  * @author  SRA Application Team
  * @brief   This file contains the constant for configuration of the robot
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
#ifndef _ROBOT_CONF_H_
#define _ROBOT_CONF_H_
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
#define NB_SENSORS 1 /* IF YOU CHANGE THIS, CODE IS NOT TESTED.. */

#define SENSORS_RESOLUTION 64

#define NB_TARGET 1

#define SENSORS_NB_ROW 8
#define SENSORS_NB_COL 8

#define TARGET_0 0
#define TARGET_1 1

#define SENSOR_IDX_0 0
#define SENSOR_IDX_1 1

#define TILT_ANGLE 0//21
#define SENSOR_HEIGHT /*60*/ 84 /* TODO: TBD */

#define DISPLAY_DEBUG true
#define DISPLAY_OUTPUT true
#define DISPLAY_SMALL_OBJECT_DETECT true
#define DISPLAY_NAVIGATION true
#define DISPLAY_CLIFF_DETECT true //false

#define SENSOR_MAX_RANGE 2000
#define NB_ROW_USE_FOR_DIST 3

#define NORMAL_SPEED 35
#define APPROACH_SPEED 30
#define SLOW_SPEED 25

#define RUN_CLIFF_DETECT true
#define RUN_SMALL_OBJ_DETECT true

#define DISPLAY_INFO true
#define DISPLAY_DEBUG true

#define MIN_DIST_OBSTACLE 85
#define APPROACH_DIST_OBSTACLE 0
#define SLOW_DIST_OBSTACLE 0

#define MIN_DISTANCE_FOLLOW_ME    150
#define STATUS_OK 0
#define MILLI_2_NANO 1000

#define REVERSE_MOTOR false
#define MOTOR_ACTIVATED true

#ifdef __cplusplus
}
#endif

#endif /* _ROBOT_CONF_H_ */
