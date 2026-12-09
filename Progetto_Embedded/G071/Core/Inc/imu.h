/**
  ******************************************************************************
  * @file           : imu.h
  * @brief          : This file provides functions and parameters for imu readings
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
#ifndef INC_IMU_H_
#define INC_IMU_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "custom_motion_sensors.h"
#include "lsm6dsr_settings.h"

int8_t init_imu(void);
int8_t get_acc_value(CUSTOM_MOTION_SENSOR_Axes_t* acceleration);
int8_t get_gyro_value(CUSTOM_MOTION_SENSOR_Axes_t* angular_velocity);
int8_t get_magneto_value(CUSTOM_MOTION_SENSOR_Axes_t* magnetometer);
int8_t get_gyro_compensated_value(CUSTOM_MOTION_SENSOR_Axes_t* angular_velocity);
int8_t get_acc_compensated_value(CUSTOM_MOTION_SENSOR_Axes_t* acceleration);
int32_t checkSensors(void);

#ifdef __cplusplus
}
#endif
#endif /* INC_IMU_H_ */
