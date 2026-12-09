/**
******************************************************************************
* @file    appli_vl53l8cx.c
* @author  SRA Application Team
* @brief   This file provides application code for the VL53L8CX Time-of-Flight device.
*          It includes initialization, data retrieval, and status management functions.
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

/* Global variables ----------------------------------------------------------*/
uint8_t status;                            /* Status variable for function return values */
volatile int g_IntCount;                   /* Interrupt count for external GPIO interrupts */
uint8_t g_data_ready;                      /* Flag to indicate data readiness */
VL53L8CX_Configuration Dev;                /* VL53L8CX sensor configuration */
VL53L8CX_ResultsData Results;              /* VL53L8CX sensor results */
uint8_t resolution, isAlive;               /* Resolution and sensor alive status */
uint16_t idx;                              /* General-purpose index variable */

/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
#define MIN_DISTANCE_TO_OBJ     30U
#define MAX_RANGING_FREQ        15U        /* Maximum ranging frequency in Hz */
/* is_interrupt = 1 => get data by interrupt, = 0 => get data by polling */
#define IS_INTERRUPT            NUMBER_0

/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
void APPLI_VL53L8CX_get_data_interrupt(VL53L8CX_Configuration *p_dev, uint8_t *buffer, uint32_t *len);
void APPLI_VL53L8CX_get_data_polling(VL53L8CX_Configuration *p_dev);

/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Callback function for handling external GPIO interrupts.
*         Increments the interrupt count when an interrupt is detected.
* @param  GPIO_Pin    The GPIO pin on which the external interrupt occurred.
* @retval None
*/
void APPLI_VL53L8CX_IntrHandle(void)
{
  g_IntCount++;
}

/**
* @brief  Initializes the VL53L8CX sensor with SPI communication.
*         This function resets the sensor, checks if it is alive, and initializes it for use.
* @param  None
* @retval Status of the initialization process.
*/
uint8_t APPLI_VL53L8CX_SPI_Check(void)
{
  VL53L8CX_Reset_Sensor(&(Dev.platform));

  status = vl53l8cx_is_alive(&Dev, &isAlive);
  if (!isAlive)
  {
    status = VL53L8CX_STATUS_ERROR;
    TRACE_E(TF_SENSOR_TOF,
            "VL53L8CX with SPI communication not detected, error: %d\r\n",
            status);
  }
  else
  {
    TRACE_I(TF_SENSOR_TOF, "Sensor initializing, please wait a few seconds\r\n");
  }

  return status;
}

/**
* @brief  Initializes the VL53L8CX sensor, sets the ranging frequency to 15Hz,
*         sets the ranging mode to autonomous, and starts the ranging process.
* @param  None
* @retval Status of the initialization process.
*/
uint8_t APPLI_VL53L8CX_Sensor_Init(void)
{
  status = vl53l8cx_init(&Dev);
  if (status == VL53L8CX_STATUS_OK)
  {
    TRACE_I(TF_SENSOR_TOF, "VL53L8CX initialized successfully\r\n");

    /* Set resolution to 8x8 */
    status = vl53l8cx_set_resolution(&Dev, VL53L8CX_RESOLUTION_8X8);
    if (status)
    {
      TRACE_E(TF_SENSOR_TOF,
              "Setting resolution failed with status %d\r\n",
              status);
      return status;
    }

    /* Set ranging frequency to 15Hz */
    status = vl53l8cx_set_ranging_frequency_hz(&Dev, MAX_RANGING_FREQ);
    if (status)
    {
      TRACE_E(TF_SENSOR_TOF,
              "Setting ranging frequency failed with status %d\r\n",
              status);
      return status;
    }

    /* Set ranging mode to autonomous */
    status = vl53l8cx_set_ranging_mode(&Dev, VL53L8CX_RANGING_MODE_AUTONOMOUS);
    if (status)
    {
      TRACE_E(TF_SENSOR_TOF,
              "Setting ranging mode failed with status %d\r\n",
              status);
      return status;
    }

    /* Get sharpener glare percentage */
    uint8_t g_value;
    status = vl53l8cx_get_sharpener_percent(&Dev, &g_value);
    if (status)
    {
      TRACE_E(TF_SENSOR_TOF,
              "Sharpener glare get failed with status %d\r\n",
              status);
      return status;
    }
    else
    {
      TRACE_I(TF_SENSOR_TOF, "Sharpener glare: %d\r\n", g_value);
    }

    /* Start ranging */
    status = vl53l8cx_start_ranging(&Dev);
    if (status)
    {
      TRACE_E(TF_SENSOR_TOF,
              "Starting ranging failed with status %d\r\n",
              status);
      return status;
    }
    else
    {
      TRACE_I(TF_SENSOR_TOF, "Ranging started\r\n");
    }
  }
  else
  {
    TRACE_E(TF_SENSOR_TOF, "Initialization failed with status %d\r\n", status);
  }

  return status;
}

/**
* @brief  Stops the VL53L8CX sensor.
* @retval Status of the stop process.
*/
uint8_t APPLI_VL53L8CX_Sensor_Stop(void)
{
  status = vl53l8cx_stop_ranging(&Dev);
  if (status == VL53L8CX_STATUS_OK)
  {
    TRACE_I(TF_SENSOR_TOF, "TOF stopped with status %d\r\n", status);
  }
  else
  {
    TRACE_E(TF_SENSOR_TOF,
            "TOF sensor failed to stop ranging with status %d\r\n",
            status);
  }
  return status;
}

/**
* @brief  Retrieves and prints the ranging data for each zone detected by the VL53L8CX sensor.
*         The function waits in a low-power state until an interrupt occurs, indicating that
*         new data is available.
* @param  p_dev       Pointer to the VL53L8CX_Configuration structure which contains
*                     the configuration and data for the VL53L8CX sensor.
* @retval None
*/
void APPLI_VL53L8CX_get_data_interrupt(VL53L8CX_Configuration *p_dev, uint8_t *buffer, uint32_t *len)
{
  do
  {
    __WFI(); /* Wait for interrupt */
    if (g_IntCount != NUMBER_0)
    {
      g_IntCount = NUMBER_0;
      status = vl53l8cx_get_resolution(p_dev, &resolution);
      if (status)
      {
        TRACE_E(TF_SENSOR_TOF,
                "Error in getting resolution: %d\r\n",
                status);
      }
      status = vl53l8cx_get_ranging_data(p_dev, &Results);
      if (status)
      {
        TRACE_E(TF_SENSOR_TOF,
                "Error getting ranging data: %d\r\n",
                status);
      }

      for (int8_t zone_num = NUMBER_0; zone_num < resolution; zone_num++)
      {
        /* Print per zone results */
        TRACE_I(TF_SENSOR_TOF,
                "Zone: %2d, Nb targets: %2u, Ambient: %4lu Kcps/spads, ",
                zone_num,
                Results.nb_target_detected[zone_num],
                Results.ambient_per_spad[zone_num]);

        /* Print per target results */
        if (Results.nb_target_detected[zone_num] > NUMBER_0)
        {
          printf("Target status: %3u, Distance: %4d mm\r\n",
                 Results.target_status[VL53L8CX_NB_TARGET_PER_ZONE * zone_num],
                 Results.distance_mm[VL53L8CX_NB_TARGET_PER_ZONE * zone_num]);
        }
        else
        {
          TRACE_I(TF_SENSOR_TOF, "Target status: 255, Distance: No target\r\n");
        }
      }
      TRACE_I(TF_SENSOR_TOF, "\r\n");
    }
  } while (1);
}

/**
* @brief  Continuously polls the VL53L8CX sensor to check for new ranging data.
* @param  p_dev       Pointer to the VL53L8CX_Configuration structure which contains
*                     the configuration and data for the VL53L8CX sensor.
* @retval None
*/
void APPLI_VL53L8CX_get_data_polling(VL53L8CX_Configuration *p_dev)
{
  bool data_received = false; /* Initialize the flag for data reception */

  while (!data_received)
  {
    status = vl53l8cx_check_data_ready(&Dev, &g_data_ready);
    if (g_data_ready)
    {
      status = vl53l8cx_get_resolution(p_dev, &resolution);
      if (status)
      {
        TRACE_E(TF_SENSOR_TOF,
                "Error in getting resolution: %d\r\n",
                status);
      }
      status = vl53l8cx_get_ranging_data(p_dev, &Results);
      if (status)
      {
        TRACE_E(TF_SENSOR_TOF,
                "Error getting ranging data: %d\r\n",
                status);
      }
      else
      {
        data_received = true;
        TRACE_I(TF_SENSOR_TOF,
                "TOF Data Received. %4d mm\r\n",
                Results.distance_mm[NUMBER_0]);
        if (Results.distance_mm[NUMBER_0] < MIN_DISTANCE_TO_OBJ)
        {
          BSP_LED_On(LED_RED);
        }
        else
        {
          BSP_LED_Off(LED_RED);
        }
      }
      TRACE_I(TF_SENSOR_TOF, "\r\n");
    }
  }
}

/**
* @brief  Retrieves data from the VL53L8CX sensor using either interrupt or polling method.
*         The method used is determined by the state of the 'IS_INTERRUPT' variable.
* @param  None
* @retval None
*/
void APPLI_VL53L8CX_Data(uint8_t *buffer, uint32_t *len)
{
  if (IS_INTERRUPT)
  {
    APPLI_VL53L8CX_get_data_interrupt(&Dev, buffer, len);
  }
  else
  {
    APPLI_VL53L8CX_get_data_polling(&Dev);
  }
}

/**
* @}
*/

/**
* @}
*/