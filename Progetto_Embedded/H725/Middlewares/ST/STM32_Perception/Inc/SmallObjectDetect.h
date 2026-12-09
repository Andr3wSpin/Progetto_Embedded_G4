/**
  ******************************************************************************
  * @file    SmallObjectDetect.h
  * @author  SRA Application Team
  * @brief   Define constants and external functions for Small Object Detection algorithm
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
#ifndef _SMALL_OBJECT_DETECT_H_
#define _SMALL_OBJECT_DETECT_H_
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

#include "robot_configuration.h"

/**
 * @brief Proceed to the initalization of the internal data
 *
 */
void SOD_init();

/**
 * @brief Process the small object detection algorithm
 *
 * @param peak_rate
 * @param status
 */
void SOD_run(float peak_rate[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION],
             uint8_t status[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION]);

/**
 * @brief Fill the data for the current frame small object status
 *
 * @param sensor sensor IDX for the requested data [0;NB_SENSORS[
 * @param detectionFlag Flag of the long range detection
 */
void SOD_get_sensor_detection_flag(const uint8_t sensor, /* Input */
                            bool *detectionFlag); /* Output */

/**
  * @brief  Retrieves the detection flag for a specified zone within a sensor.
  * @note   This function sets the detection flag for the given zone based on the `objectDetetionFlag_zone` array.
  * @param  sensor       The index of the sensor for which the detection flag is to be retrieved.
  * @param  col          The column index within the sensor's zone.
  * @param  row          The row index within the sensor's zone.
  * @param  detectionFlag A pointer to a boolean variable where the detection flag will be stored.
  * @retval void         This function does not return a value.
  */
void SOD_get_zone_detection_flag(const uint8_t sensor, const uint8_t col, const uint8_t row, bool *detectionFlag);
#ifdef __cplusplus
}
#endif
#endif /* _SMALL_OBJECT_DETECT_H_ */
