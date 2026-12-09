/**
  ******************************************************************************
  * @file    cliff_detection.h
  * @author  SRA Application Team
  * @brief   External functions for Cliff Detection algorithm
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
#ifndef _CLIFF_DETECT_H_
#define _CLIFF_DETECT_H_

#include <stdint.h>
#include <stdbool.h>

#include "robot_configuration.h"

/* ------------------------------------------------------------ */
/*          CLIFF DETECTION FUNCTIONS                           */
/* ------------------------------------------------------------ */

/**
 * @brief Proceed to the initalization of the internal data and
 * check for algo parameters range
 */
void cliffd_init(void);

/**
 * @brief Process the cliff detection algorithm
 *
 * @param median_range_mm range reported by the sensor
 * @param peak_rate signal rate reported by the sensor
 * @param status status reported by the sensor
 */
void cliffd_run(const float range[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION]);

/**
 * @brief Fill the data for the current frame cliff status
 *
 * @param col_idx column idx for the requested data [0;NB_SENSORS*EWOKS_NB_COL[
 * @param closeRange Flag of the close range detection
 * @param middleRange Flag of the middle range detection
 * @param longRange Flag of the long range detection
 */
bool cliffd_get_detection_flag(const uint16_t sensor_idx);
bool cliffd_get_detection_flag_zone(const uint16_t zone_idx);
#endif /* _CLIFF_DETECT_H_ */
