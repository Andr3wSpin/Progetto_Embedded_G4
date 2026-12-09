/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : odometry_imu.c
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
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "odometry_imu.h"

/* z axis gyroscope data is positive toward the ceil; otherwise the sign must be changed */
#define GYRO_Z_DIRECTION -1

void IMU_Odometry(float delta_t);
void Accelero_Sensor_Handler_Robot(void);
void Gyro_Sensor_Handler_Robot(void);
int crash_check(void);

static float _theta = 0.0, _pose = 0.0, _speed=0.0, _old_speed = 0.0, _oldAcc = 0.0, _oldAngular_speed = 0.0;

CUSTOM_MOTION_SENSOR_Axes_t GYR_Value;		/*!< Gyroscope Value */
CUSTOM_MOTION_SENSOR_Axes_t ACC_Value;		/*!< Accelerometer Value */
CUSTOM_MOTION_SENSOR_Axes_t GYR_Offset = {298, 465, -579};
CUSTOM_MOTION_SENSOR_Axes_t ACC_Offset = {0, 0, 0};

static uint32_t prev_time;
struct odometry odo;

/**
  * @brief  Reset odometry values
  * @param  None
  * @retval None
  */
void reset_odometry(void)
{
  _theta = 0.0;
  _pose = 0.0;
  _speed = 0.0;
  _old_speed = 0.0;
  _oldAcc = 0.0;
  _oldAngular_speed = 0.0;

  prev_time = HAL_GetTick();
  IMU_Odometry(0);

  odo.yaw_angle = 0.0;
  odo.x_pose = 0.0;
  odo.crash_occurred = 0;
}

/**
  * @brief  Get odometry values
  * @param  None
  * @retval Pointer to odometry structure
  */
struct odometry* get_odometry(void)
{
  /* change the direction, if needed and change the scale to meter and degree */
  uint32_t current_time = HAL_GetTick();
  IMU_Odometry((float)(current_time - prev_time) / 1000);
  prev_time = current_time;

  odo.yaw_angle = GYRO_Z_DIRECTION * _theta * 0.000025; /* convert to degree */
  odo.x_pose = _pose;
  odo.crash_occurred = crash_check(); /* check also for crash, used during rotation only */

  return &odo;
}

/**
  * @brief  Check for crash
  * @param  None
  * @retval 0 if no crash, 1 if crash detected
  */
int crash_check(void)
{
  /* if ((fabs(ACC_Value.z) < 400) || (fabs(ACC_Value.z) > 1800))
      return 1; */
  return 0;
}

/**
  * @brief  Update IMU odometry
  * @param  delta_t: Time difference
  * @retval None
  */
void IMU_Odometry(float delta_t)
{
  float a_tan;

  Accelero_Sensor_Handler_Robot();
  Gyro_Sensor_Handler_Robot();

  /* integral of the angular velocity to obtain the angle */
  _theta += (_oldAngular_speed * 0.5 + GYR_Value.z * 0.5) * delta_t * 41.77;
  _oldAngular_speed = GYR_Value.z;
  a_tan = (float)(ACC_Value.x);
  a_tan += 34.2147483647;

  if (fabs(a_tan) < 100)
  {
    a_tan = 0;
  }
  _speed += ((0.5 * a_tan + 0.5 * _oldAcc) * delta_t); /* integral of the linear acceleration to obtain the velocity */
  _oldAcc = a_tan;
  _pose += (0.5 * _speed + 0.5 * _old_speed) * delta_t; /* integral of the velocity to obtain the displacement */
  _old_speed = _speed;
  return;
}

/**
  * @brief  Handle accelerometer sensor data for the robot
  * @param  None
  * @retval None
  */
void Accelero_Sensor_Handler_Robot(void)
{
  if (CUSTOM_MOTION_SENSOR_GetAxes(0, MOTION_ACCELERO, &ACC_Value))
  {
    /* numEl = snprintf(dataOut, MAX_BUF_SIZE, "\nACC[%d]: Error\n", (int)Instance); */
    /* _Error_Handler(__FILE__, __LINE__); */
    Error_Handler();
  }
  else
  {
    /* if (abs(ACC_Value.x) <= 30)
        ACC_Value.x = 0;
     if (abs(ACC_Value.y) <= 15)
        ACC_Value.y = 0; */
  }
}

/**
  * @brief  Handle gyroscope sensor data for the robot
  * @param  None
  * @retval None
  */
void Gyro_Sensor_Handler_Robot(void)
{
  if (CUSTOM_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, &GYR_Value))
  {
    /* _Error_Handler(__FILE__, __LINE__); */
    return;
  }
  else
  {
    GYR_Value.x -= GYR_Offset.x;
    GYR_Value.y -= GYR_Offset.y;
    GYR_Value.z -= GYR_Offset.z;
  }
}

/**
  * @brief  Set sensor calibration values (old version)
  * @param  x: Pointer to store x-axis calibration value
  * @param  y: Pointer to store y-axis calibration value
  * @param  z: Pointer to store z-axis calibration value
  * @retval HAL status
  */
HAL_StatusTypeDef setCalibrateSensors__OLD(int16_t* x, int16_t* y, int16_t* z)
{
  int32_t i;
  int32_t retVal;
  GYR_Offset.x = 0;
  GYR_Offset.y = 0;
  GYR_Offset.z = 0;

  for (i = 0; i < 1000; i++)
  {
    HAL_Delay(1);
    retVal = CUSTOM_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, &GYR_Value);
    if (retVal != 0)
      return HAL_ERROR;
    GYR_Offset.x += GYR_Value.x;
    GYR_Offset.y += GYR_Value.y;
    GYR_Offset.z += GYR_Value.z;
  }

  GYR_Offset.x /= 1000;
  GYR_Offset.y /= 1000;
  GYR_Offset.z /= 1000;

  *x = (int16_t)GYR_Offset.x;
  *y = (int16_t)GYR_Offset.y;
  *z = (int16_t)GYR_Offset.z;

  return HAL_OK;
}

/**
  * @brief  Set sensor calibration values
  * @param  None
  * @retval HAL status
  */
HAL_StatusTypeDef setCalibrateSensors(void)
{
  int32_t retVal = 0;

  GYR_Offset.x = 0;
  GYR_Offset.y = 0;
  GYR_Offset.z = 0;

  ACC_Offset.x = 0;
  ACC_Offset.y = 0;
  ACC_Offset.z = 0;

  for (int32_t i = 0; i < 1000; i++)
  {
    HAL_Delay(1);

    /* Get Gyro data */
    retVal = CUSTOM_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, &GYR_Value);
    if (retVal != BSP_ERROR_NONE)
    {
      return HAL_ERROR;
    }

    GYR_Offset.x += GYR_Value.x;
    GYR_Offset.y += GYR_Value.y;
    GYR_Offset.z += GYR_Value.z;

    /* Get Acc data */
    retVal = CUSTOM_MOTION_SENSOR_GetAxes(0, MOTION_ACCELERO, &ACC_Value);
    if (retVal != BSP_ERROR_NONE)
    {
      return HAL_ERROR;
    }

    ACC_Offset.x += ACC_Value.x;
    ACC_Offset.y += ACC_Value.y;
    ACC_Offset.z += ACC_Value.z;
  }

  GYR_Offset.x /= 1000;
  GYR_Offset.y /= 1000;
  GYR_Offset.z /= 1000;

  ACC_Offset.x /= 1000;
  ACC_Offset.y /= 1000;
  ACC_Offset.z /= 1000;

  return HAL_OK;
}

/**
  * @brief  Get accelerometer calibration values
  * @param  acc_x: Pointer to store x-axis calibration value
  * @param  acc_y: Pointer to store y-axis calibration value
  * @param  acc_z: Pointer to store z-axis calibration value
  * @retval None
  */
void getCalibrateAccelero(int16_t* acc_x, int16_t* acc_y, int16_t* acc_z)
{
  *acc_x = (int16_t)ACC_Offset.x;
  *acc_y = (int16_t)ACC_Offset.y;
  *acc_z = (int16_t)ACC_Offset.z;
}

/**
  * @brief  Get gyroscope calibration values
  * @param  gyr_x: Pointer to store x-axis calibration value
  * @param  gyr_y: Pointer to store y-axis calibration value
  * @param  gyr_z: Pointer to store z-axis calibration value
  * @retval None
  */
void getCalibrateGyro(int16_t* gyr_x, int16_t* gyr_y, int16_t* gyr_z)
{
  *gyr_x = (int16_t)GYR_Offset.x;
  *gyr_y = (int16_t)GYR_Offset.y;
  *gyr_z = (int16_t)GYR_Offset.z;
}

/**
  * @brief  Get angular speed
  * @param  None
  * @retval Angular speed value
  */
int32_t get_angular_speed()
{
  if (CUSTOM_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, &GYR_Value) == BSP_ERROR_NONE)
    return (GYR_Value.z - GYR_Offset.z);
  else
    return 0;
}
