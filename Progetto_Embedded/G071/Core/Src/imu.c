/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : imu.c
  * @brief          : Contains functions for imu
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
#include "imu.h"

/**
  * @brief  Initialize the IMU sensor
  * @param  None
  * @retval Initialization status
  */
int8_t init_imu(void)
{
  int32_t retVal;
  retVal = CUSTOM_MOTION_SENSOR_Init(CUSTOM_LSM6DSR_0, MOTION_ACCELERO | MOTION_GYRO);
  if (retVal == BSP_ERROR_NONE)
    retVal = CUSTOM_MOTION_SENSOR_SetOutputDataRate(CUSTOM_LSM6DSR_0, MOTION_ACCELERO, LSM6DSR_ACC_ODR);
  if (retVal == BSP_ERROR_NONE)
    retVal = CUSTOM_MOTION_SENSOR_SetFullScale(CUSTOM_LSM6DSR_0, MOTION_ACCELERO, LSM6DSR_ACC_FS);
  if (retVal == BSP_ERROR_NONE)
    retVal = CUSTOM_MOTION_SENSOR_SetOutputDataRate(CUSTOM_LSM6DSR_0, MOTION_GYRO, LSM6DSR_GYRO_ODR);
  if (retVal == BSP_ERROR_NONE)
    retVal = CUSTOM_MOTION_SENSOR_SetFullScale(CUSTOM_LSM6DSR_0, MOTION_GYRO, LSM6DSR_GYRO_FS);

  return retVal;
}

/**
  * @brief  Get accelerometer value
  * @param  acceleration: Pointer to the structure to store acceleration values
  * @retval Status of the operation
  */
int8_t get_acc_value(CUSTOM_MOTION_SENSOR_Axes_t* acceleration)
{
  uint32_t Instance = 0;
  int8_t retVal;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_ACCELERO, acceleration);
  return retVal;
}

/**
  * @brief  Get gyroscope value
  * @param  angular_velocity: Pointer to the structure to store angular velocity values
  * @retval Status of the operation
  */
int8_t get_gyro_value(CUSTOM_MOTION_SENSOR_Axes_t* angular_velocity)
{
  uint32_t Instance = 0;
  int8_t retVal;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_GYRO, angular_velocity);
  return retVal;
}

/**
  * @brief  Get compensated accelerometer value
  * @param  acceleration: Pointer to the structure to store compensated acceleration values
  * @retval Status of the operation
  */
int8_t get_acc_compensated_value(CUSTOM_MOTION_SENSOR_Axes_t* acceleration)
{
  uint32_t Instance = 0;
  int8_t retVal;
  extern CUSTOM_MOTION_SENSOR_Axes_t ACC_Offset;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_ACCELERO, acceleration);
  acceleration->x = acceleration->x - ACC_Offset.x;
  acceleration->y = acceleration->y - ACC_Offset.y;
  acceleration->z = acceleration->z - ACC_Offset.z;

  return retVal;
}

/**
  * @brief  Get compensated gyroscope value
  * @param  angular_velocity: Pointer to the structure to store compensated angular velocity values
  * @retval Status of the operation
  */
int8_t get_gyro_compensated_value(CUSTOM_MOTION_SENSOR_Axes_t* angular_velocity)
{
  uint32_t Instance = 0;
  int8_t retVal;
  extern CUSTOM_MOTION_SENSOR_Axes_t GYR_Offset;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_GYRO, angular_velocity);
  angular_velocity->x = angular_velocity->x - GYR_Offset.x;
  angular_velocity->y = angular_velocity->y - GYR_Offset.y;
  angular_velocity->z = angular_velocity->z - GYR_Offset.z;

  return retVal;
}

/**
  * @brief  Get magnetometer value
  * @param  magneto: Pointer to the structure to store magnetometer values
  * @retval Status of the operation
  */
int8_t get_magneto_value(CUSTOM_MOTION_SENSOR_Axes_t* magneto)
{
  uint32_t Instance = 1;
  int8_t retVal;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_MAGNETO, magneto);
  return retVal;
}

/**
  * @brief  Check the status of sensors
  * @param  None
  * @retval Status of the sensors
  */
int32_t checkSensors(void)
{
  CUSTOM_MOTION_SENSOR_Axes_t acceleration;
  CUSTOM_MOTION_SENSOR_Axes_t angular_velocity;
  CUSTOM_MOTION_SENSOR_Axes_t magneto;
  int8_t retVal;

  retVal = get_acc_value(&acceleration);
  if (retVal != BSP_ERROR_NONE)
    return retVal;

  retVal = get_gyro_value(&angular_velocity);
  if (retVal != BSP_ERROR_NONE)
    return retVal;

  retVal = get_magneto_value(&magneto);
  if (retVal != BSP_ERROR_NONE)
    return retVal;

  return retVal;
}

