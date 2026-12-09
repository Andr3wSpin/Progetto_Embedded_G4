/**
******************************************************************************
* @file    vl53l8cx.h
* @author  SRA Application Team
* @brief   This file contains all the functions prototypes for the vl53l8cx.c
*          application.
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
#ifndef INC_APPLI_VL53L8CX_H_
#define INC_APPLI_VL53L8CX_H_

/* Includes ------------------------------------------------------------------*/
#include "main_brd_config.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
typedef enum {
  DATA_TYPE_ANY_MODEL         = 0x01,
  DATA_TYPE_TOF               = 0x02,
  DATA_TYPE_EDGE_DETECTION    = 0x03
} DataTypeIdentifier;
/* Exported macros -----------------------------------------------------------*/
#define MAX_PACKET_SIZE         20   /* 3 bytes standard as per protocol + 2*8 bytes of TOF data + 1 last byte of packet*/
/* Exported functions ------------------------------------------------------- */
/**
* @brief  Callback function for handling external GPIO interrupts.
*         Increments the interrupt count when an interrupt is detected.
* @param  GPIO_Pin    The GPIO pin on which the external interrupt occurred.
* @retval None
*/
void APPLI_VL53L8CX_IntrHandle(void);

/**
* @brief  Initializes the VL53L8CX sensor with SPI communication.
*         This function resets the sensor, checks if it is alive, and initializes it for use.
* @param  None
* @retval None
*/
uint8_t APPLI_VL53L8CX_SPI_Check(void);

/**
* @brief  Initializes the VL53L8CX sensor, sets the ranging frequency to 5Hz,
*         sets the ranging mode to autonomous, and starts the ranging process.
* @param  None
* @retval None
*/
uint8_t APPLI_VL53L8CX_Sensor_Init(void);

/**
* @brief  Retrieves data from the VL53L8CX sensor using either interrupt or polling method.
*         The method used is determined by the state of the 'is_interrupt' variable.
* @param  None
* @retval None
*/
void APPLI_VL53L8CX_Data(uint8_t *buffer, uint32_t *len);

/**
* @brief  Stop the VL53L8CX sensor
*/
uint8_t APPLI_VL53L8CX_Sensor_Stop(void);

/**
* @brief  Retrieves and prints the ranging data for each zone detected by the VL53L8CX sensor.
*         The function waits in a low-power state until an interrupt occurs, indicating that
*         new data is available.
* @param  p_dev       Pointer to the VL53L8CX_Configuration structure which contains
*                     the configuration and data for the VL53L8CX sensor.
* @retval None        This function does not return a value and is intended to run indefinitely.
*/
void APPLI_VL53L8CX_get_data_interrupt(VL53L8CX_Configuration *p_dev, uint8_t *buffer, uint32_t *len);

/**
* @brief  This function continuously polls the VL53L8CX sensor to check for new ranging data.
* @param  p_dev       Pointer to the VL53L8CX_Configuration structure which contains
*                     the configuration and data for the VL53L8CX sensor
* @retval None        This function does not return a value and is intended to run indefinitely.
*/
void APPLI_VL53L8CX_get_data_polling(VL53L8CX_Configuration *p_dev);
#endif /* INC_APPLI_VL53L8CX_H_ */
