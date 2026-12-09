/**
  ******************************************************************************
  * @file           : odometry_imu.h
  * @brief          : This file provides functions for odometry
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

#ifndef INC_ODOMETRY_IMU_H_
#define INC_ODOMETRY_IMU_H_

#ifdef __cplusplus
extern "C" {
#endif
#include "main.h"

#define start_timer() TIM2->CNT=0;
#define  getTimer() (uint32_t)TIM2->CNT;

typedef struct odometry
{
  float yaw_angle;
  float x_pose;
  int crash_occurred;
} odometry_t;

void reset_odometry(void);
struct odometry * get_odometry(void);
HAL_StatusTypeDef setCalibrateSensors__OLD(int16_t* x, int16_t* y, int16_t* z);
HAL_StatusTypeDef setCalibrateSensors(void);
void getCalibrateAccelero(int16_t* acc_x, int16_t* acc_y, int16_t*acc_z);
void getCalibrateGyro(int16_t* gyr_x, int16_t* gyr_y, int16_t* gyr_z);
int32_t get_angular_speed(void);

#ifdef __cplusplus
}
#endif
#endif /* INC_ODOMETRY_IMU_H_ */
