/**
  ******************************************************************************
  * @file    main_brd_config.h
  * @author  SRA Application Team
  * @brief   Header for the configurations specific to the main board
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
#ifndef __MAIN_BRD_CONFIG_H
#define __MAIN_BRD_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Standard Libraries */
#include "string.h"
#include "stdio.h"
#include "stdbool.h"
#include "stdlib.h"
#include "inttypes.h"

/* BSP driver Files */
#include "bsp_misc.h"
#include "bsp_vd56g3.h"
#include "camera.h"
#include "vl53l8cx_api.h"
#include "lsm6dsv16bx_reg.h"
#include "ble_manager.h"
#include "vg5603.h"

/* Application Files */
#include "trace.h"
#include "mtr_ctrl.h"
#include "appli_blemgr.h"
#include "ble_implementation.h"
#include "appli_motion_sensors.h"
#include "appli_vd56g3.h"
#include "appli_ext_mem.h"
#include "appli_robo.h"
#include "appli_perception.h"
#include "appli_vl53l8cx.h"
#include "vl53l8cx_platform.h"
#include "aps6408.h"
#include "w25q128j.h"

/* MCU Peripheral Files*/
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "spi.h"
#include "i2c.h"

/* Middleware Files */
#include "navigation.h"
#include "cliff_detection.h"
#include "SmallObjectDetect.h"
#include "follow_me.h"
#include "ble_status.h"

/* BLE Middleware Files */
#include "ble_battery.h"
#include "ble_inertial.h"
#include "ble_robot_movement.h"
#include "ble_odometry.h"
#include "ble_scene_description.h"

/* MEMS Sensor fusion for E-Compass Files */
#include "app_mems.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
typedef enum {
  NUMBER_0 = 0,
  NUMBER_1 = 1,
  NUMBER_2 = 2,
  NUMBER_3 = 3,
  NUMBER_4 = 4,
  NUMBER_5 = 5,
  NUMBER_6 = 6,
  NUMBER_7 = 7,
  NUMBER_8 = 8,
  NUMBER_9 = 9,
  NUMBER_10 = 10,
  NUMBER_11 = 11,
  NUMBER_12 = 12,
  NUMBER_13 = 13,
  NUMBER_14 = 14,
  NUMBER_15 = 15,
  NUMBER_16 = 16,
  NUMBER_17 = 17,
  NUMBER_18 = 18,
  NUMBER_19 = 19,
  NUMBER_20 = 20
} NumberEnum;

typedef enum {
  DELAY_MS_5    = 5,
  DELAY_MS_10   = 10,
  DELAY_MS_20   = 20,
  DELAY_MS_50   = 50,
  DELAY_MS_100  = 100,
  DELAY_MS_300  = 300,
  DELAY_MS_500  = 500,
  DELAY_MS_1000 = 1000,
  DELAY_MS_2000 = 2000,
  DELAY_MS_3000 = 3000
} DelayEnum;

/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
#define ROBO_KIT_NAME                   "ROBKIT1 "              /* Kit Name for BLE*/
#define ROBO_KIT_ID                     "ROBKT7"
#define MAIN_BRD_HW                     "STEVAL-ROBKIT1-1"      /* Board Name */
#define MAIN_BRD_FW                     "STSW-ROBKIT1-1"      /* Board Name */

/*Application specific*/
#define MAX_UART_MSG            20
/* Exported functions ------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /*__MAIN_BRD_CONFIG_H */
