/**
******************************************************************************
* @file    appli_motion_sensors.c
* @author  SRA Application Team
* @brief   This file provides code for the on board Motion sensors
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

/* Includes ------------------------------------------------------------------*/
#include "main_brd_config.h"

/** @addtogroup MAIN_GROUP
* @{
*/

/** @defgroup SUB_GROUP
* @brief
* @{
*/

/* Global variables ----------------------------------------------------------*/
stmdev_ctx_t dev_ctx;

/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/

#define LIS2MDL_MAGNETO_ODR     LIS2MDL_ODR_100Hz              /* ODR = 100Hz */
#define LSM6DSV16BX_ACC_ODR     120.0f                         /* ODR = 104Hz */
#define LSM6DSV16BX_ACC_FS      2                              /* FS = 2g */
#define LSM6DSV16BX_GYRO_ODR    120.0f                         /* ODR = 104Hz */
#define LSM6DSV16BX_GYRO_FS     2000                           /* FS = 2000dps*/

/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
#define SENSOR_BUS hi2c1
/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Initializes the imu sensor: LSM6DSV16BX.
* @param  None
* @retval int32_t Returns a status code: 0 if initialization is successful,
*         error code otherwise.
*/
int32_t APPLI_SENSOR_IMU_Init(void)
{
  int32_t retVal = BSP_ERROR_NONE;

  /*Initialize Accelerometer*/
  retVal = CUSTOM_MOTION_SENSOR_Init(CUSTOM_LSM6DSV16BX_0, MOTION_ACCELERO);
  if(retVal!= BSP_ERROR_NONE){
    TRACE_E(TF_SENSOR_IMU,"Accelero Initialization Failed: %ld\r\n",
            (long int)retVal);
    return retVal;
  }
  /*Initialize Gyroscope*/
  retVal = CUSTOM_MOTION_SENSOR_Init(CUSTOM_LSM6DSV16BX_0, MOTION_GYRO);
  if(retVal!= BSP_ERROR_NONE){
    TRACE_E(TF_SENSOR_IMU,"Gyro Initialization Failed: %ld\r\n", (long int)retVal);
    return retVal;
  }

  /* Set Data Rate and Full Scale of Accelerometer */
  retVal = CUSTOM_MOTION_SENSOR_SetOutputDataRate(CUSTOM_LSM6DSV16BX_0, MOTION_ACCELERO, LSM6DSV16BX_ACC_ODR);
  if(retVal != BSP_ERROR_NONE){
    TRACE_E(TF_SENSOR_IMU,"Accelero ODR Set Failed: %ld\r\n", (long int)retVal);
    return retVal;
  }
  retVal = CUSTOM_MOTION_SENSOR_SetFullScale(CUSTOM_LSM6DSV16BX_0, MOTION_ACCELERO, LSM6DSV16BX_ACC_FS);
  if(retVal != BSP_ERROR_NONE){
    TRACE_E(TF_SENSOR_IMU,"Accelero FS Set Failed: %ld\r\n", (long int)retVal);
    return retVal;
  }

  /* Set Data Rate and Full Scale of Gyroscope */
  retVal = CUSTOM_MOTION_SENSOR_SetOutputDataRate(CUSTOM_LSM6DSV16BX_0, MOTION_GYRO, LSM6DSV16BX_GYRO_ODR);
  if(retVal != BSP_ERROR_NONE){
    TRACE_E(TF_SENSOR_IMU,"Gyro ODR Set Failed: %ld\r\n", (long int)retVal);
    return retVal;
  }
  retVal = CUSTOM_MOTION_SENSOR_SetFullScale(CUSTOM_LSM6DSV16BX_0, MOTION_GYRO, LSM6DSV16BX_GYRO_FS);
  if(retVal != BSP_ERROR_NONE){
    TRACE_E(TF_SENSOR_IMU,"Gyro FS Failed: %ld\r\n", (long int)retVal);
    return retVal;
  }

  TRACE_I(TF_SENSOR_IMU, "Accelero and Gyro Initialization Successful\r\n");

  return retVal;
}

/**
* @brief  Initializes the magnetometer sensor.
* @param  None
* @retval int8_t Returns a status code: 0 if initialization is successful,
*         error code otherwise.
*/
int32_t APPLI_SENSOR_Mag_Init(void)
{
  int32_t retVal;

  /* Initialize Magnetometer: LISM2MDL */
  retVal = CUSTOM_MOTION_SENSOR_Init(CUSTOM_LIS2MDL_0, MOTION_MAGNETO);
  if(retVal!= BSP_ERROR_NONE)
  {
    TRACE_E(TF_SENSOR_MAG,"Magnetometer initialization failed with status %ld\r\n",
            (long int)retVal);
  }
  else
  {
    TRACE_I(TF_SENSOR_MAG, "Magnetometer initialization successful\r\n");
  }
  return retVal;
}

/**
* @brief  Retrieves the current magnetometer sensor values.
* @param  magneto Pointer to the CUSTOM_MOTION_SENSOR_Axes_t structure to store the magnetometer values.
* @retval int32_t Returns a status code: 0 if the read operation is successful,
*         error code otherwise.
*/
int32_t APPLI_SENSOR_Mag_GetAxes(CUSTOM_MOTION_SENSOR_Axes_t* magneto)
{
  uint32_t Instance = 0;
  int8_t retVal;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_MAGNETO, magneto);

  /* Check if the magnetometer sensor data was successfully obtained */
  if (retVal == BSP_ERROR_NONE)
  {
    TRACE_I(TF_SENSOR_MAG,"Magnetometer %ld, %ld, %ld\r\n\r\n",
            (long int)magneto->x, (long int)magneto->y, (long int)magneto->z);
    TRACE_I(TF_SENSOR_MAG, "Heading = %d\r\n",
            (int)(atan2(magneto->y, magneto->x) * 180 / M_PI));
  }
  else
  {
    /* Handle the error accordingly */
    TRACE_E(TF_SENSOR_MAG, "Failed to get magnetometer data. Error code: %d\r\n",
            retVal);
  }
  return retVal;
}

/**
* @brief  Retrieves the current Accelerometer sensor value
* @param  acc Pointer to the CUSTOM_MOTION_SENSOR_Axes_t structure to store the acc values.
* @retval int32_t Returns a status code: 0 if the read operation is successful,
*         error code otherwise.
*/
int32_t APPLI_SENSOR_Accelero_GetAxes(CUSTOM_MOTION_SENSOR_Axes_t* acc)
{
  int8_t retVal;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(CUSTOM_LSM6DSV16BX_0, MOTION_ACCELERO, acc);

  /* Check if the Accelerometer sensor data was successfully obtained */
  if (retVal == BSP_ERROR_NONE)
  {
    TRACE_I(TF_SENSOR_IMU,"Accelerometer %ld, %ld, %ld\r\n\r\n",
            (long int)acc->x-7, (long int)acc->y+2, (long int)acc->z+59);
    TRACE_I(TF_SENSOR_IMU, "Roll Pitch: %d, %d\r\n\r\n",
            (int)(atan2(acc->y, acc->x) * 180 / M_PI),
            (int)(atan2(-acc->x, sqrt(acc->y * acc->y + acc->z * acc->z)) * 180 / M_PI));
  }
  else
  {
    TRACE_E(TF_SENSOR_IMU, "Failed to get Accelerometer data. Error code: %d\r\n",
            retVal);
  }
  return retVal;
}
/**
* @brief  Retrieves the current Gyroscope sensor values.
* @param  gyro Pointer to the CUSTOM_MOTION_SENSOR_Axes_t structure to store the Gyroscope values.
* @retval int32_t Returns a status code: 0 if the read operation is successful,
*         error code otherwise.
*/
int32_t APPLI_SENSOR_Gyro_GetAxes(CUSTOM_MOTION_SENSOR_Axes_t* gyro)
{
  int8_t retVal;

  retVal = CUSTOM_MOTION_SENSOR_GetAxes(CUSTOM_LSM6DSV16BX_0, MOTION_GYRO, gyro);

  /* Check if the Gyroscope sensor data was successfully obtained */
  if (retVal == BSP_ERROR_NONE)
  {
    TRACE_I(TF_SENSOR_IMU,"Gyroscope %ld, %ld, %ld\r\n\r\n",
            (long int)gyro->x, (long int)gyro->y, (long int)gyro->z);
  }
  else
  {
    TRACE_E(TF_SENSOR_IMU, "Failed to get Gyroscope data. Error code: %d\r\n",
            retVal);
  }
  return retVal;
}

/**
* @}
*/

/**
* @}
*/
