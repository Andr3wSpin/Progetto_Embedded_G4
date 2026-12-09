/**
  ******************************************************************************
  * @file    SmallObjectDetect.c
  * @author  SRA Application Team
  * @brief   This file provides code for the small object detection algorithm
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
#include "SmallObjectDetect.h"
#include <stdio.h>
#include <math.h>
/** @addtogroup MAIN_GROUP< OPTIONAL >
  * @{
  */

/** @defgroup SUB_GROUP< OPTIONAL >
  * @brief
  * @{
  */

/* Global variables ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
#if (NB_SENSORS == 1)
#define SOD_NB_SENSOR_USED 1
#else
#define SOD_NB_SENSOR_USED 2
#endif /* NB_SENSORS */

#define SOD_DETECTION_DEPTH 12 /* Max value is 15 */

#define SOD_OBJECT_DETECTED true
#define SOD_NO_OBJECT_DETECTED false

#if (TILT_ANGLE == 0)
#define SOD_DETECTION_LOW_THRESHOLD -0.5 /* Higher value less sensitive */
#define SOD_DETECTION_HIGH_THRESHOLD 0.5
#define SOD_NB_ROW_USED 1 /* Lesser value less distance of sense */

#elif (TILT_ANGLE == 21)
#define SOD_NB_ROW_USED 3
#define SOD_DETECTION_LOW_THRESHOLD -0.36 /*0.28*/
#define SOD_DETECTION_HIGH_THRESHOLD 0.36 /*0.28*/
#else
#error "SOD sensor tilt ERROR\n Current implementation does not support this tilt angle. Correct the value an try again"
#endif

/* ------------------------------------------------------------ */
/*          SMALL OBJECT DETECTION LOGGING PARAMETERS           */
/* ------------------------------------------------------------ */

/* DISPLAY FLAGS */
#define SOD_DISPLAY_STEPS (DISPLAY_SMALL_OBJECT_DETECT & DISPLAY_DEBUG)      /* print debug information */
#define SOD_DISPLAY_DETECTION (DISPLAY_SMALL_OBJECT_DETECT & DISPLAY_OUTPUT) /* print cliff detection status*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint32_t SOD_signal[SOD_NB_SENSOR_USED][SOD_NB_ROW_USED][SENSORS_NB_COL][SOD_DETECTION_DEPTH];
float SOD_signal_norm[SOD_NB_SENSOR_USED][SOD_NB_ROW_USED][SENSORS_NB_COL];
float SOD_signal_avg[SOD_NB_SENSOR_USED][SOD_NB_ROW_USED][SENSORS_NB_COL];
float normed_signal_zones[SOD_NB_SENSOR_USED][SOD_NB_ROW_USED][SENSORS_NB_COL][SOD_DETECTION_DEPTH];
int32_t SOD_frame_count[SOD_NB_SENSOR_USED][SOD_NB_ROW_USED];

bool objectDetetionFlag_sensor[SOD_NB_SENSOR_USED];
bool objectDetetionFlag_zone[SOD_NB_SENSOR_USED][SOD_NB_ROW_USED][SENSORS_NB_COL];

typedef struct smallObjDetect
{
  /* Signal returned to the sensor in kcps/spads */
  uint32_t signal[64];

  /* Status indicating the measurement validity (5 and 9 means ranging OK) */
  uint8_t status[64];

} smallObjDetect_t;

smallObjDetect_t SOD_data[SOD_NB_SENSOR_USED];
/* Private function prototypes -----------------------------------------------*/

/* ------------------------------------------------------------ */
/*          SMALL OBJECT DETECTION LOCAL FUNCTIONS              */
/* ------------------------------------------------------------ */
/* Frame analysis */
void small_obj_detect(smallObjDetect_t *data, int16_t row_num, int16_t sensor_idx);

/* Functions Definition ------------------------------------------------------*/
/**
  * @brief  Retrieves the detection flag for a specified sensor.
  * @note   This function sets the detection flag for the given sensor based on the `objectDetetionFlag_sensor` array.
  * @param  sensor       The index of the sensor for which the detection flag is to be retrieved.
  * @param  detectionFlag A pointer to a boolean variable where the detection flag will be stored.
  * @retval void         This function does not return a value.
  */
void SOD_get_sensor_detection_flag(const uint8_t sensor, bool *detectionFlag)
{
	*detectionFlag = objectDetetionFlag_sensor[sensor];
}

/**
  * @brief  Retrieves the detection flag for a specified zone within a sensor.
  * @note   This function sets the detection flag for the given zone based on the `objectDetetionFlag_zone` array.
  * @param  sensor       The index of the sensor for which the detection flag is to be retrieved.
  * @param  col          The column index within the sensor's zone.
  * @param  row          The row index within the sensor's zone.
  * @param  detectionFlag A pointer to a boolean variable where the detection flag will be stored.
  * @retval void         This function does not return a value.
  */
void SOD_get_zone_detection_flag(const uint8_t sensor, const uint8_t col, const uint8_t row, bool *detectionFlag)
{
  *detectionFlag = objectDetetionFlag_zone[sensor][row][col];
}

/**
 * @brief Initialization of the small object detection
 *
 */
void SOD_init()
{
  for (int8_t sensor = 0; sensor < SOD_NB_SENSOR_USED; ++sensor)
  {
    for (int8_t row = 0; row < SOD_NB_ROW_USED; ++row)
    {
      SOD_frame_count[sensor][row] = 0;
      for (int8_t col = 0; col < SENSORS_NB_COL; ++col)
      {
        SOD_signal_norm[sensor][row][col] = 0;
        SOD_signal_avg[sensor][row][col] = 0;
        for (int8_t depth = 0; depth < SOD_DETECTION_DEPTH; ++depth)
        {
          SOD_signal[sensor][row][col][depth] = 0;
          normed_signal_zones[sensor][row][col][depth] = 0;
        }
      }
    }
  }
}
/**
  * @brief  Detects small objects using sensor data and updates detection flags accordingly.
  * @note   This function processes the signal data for a specified row and sensor, gathering initial data, computing normalized data, and running detection in normal mode.
  * @param  data        A pointer to a `smallObjDetect_t` structure containing the signal and status data for detection.
  * @param  row_num     The row number within the sensor data to be processed.
  * @param  sensor_idx  The index of the sensor being processed.
  * @retval void        This function does not return a value.
  */
void small_obj_detect(smallObjDetect_t *data, int16_t row_num, int16_t sensor_idx)
{
  int32_t sod_row_idx = SENSORS_NB_ROW - (row_num + 1);

  /* Gather signal data for the SOD_DETECTION_DEPTH first frames */
  if (SOD_frame_count[sensor_idx][sod_row_idx] < SOD_DETECTION_DEPTH)
  {
#if (SOD_DISPLAY_STEPS)
    printf("Get init data for frame %ld\n", SOD_frame_count[sensor_idx][sod_row_idx]);
#endif
    for (int16_t col = 0; col < SENSORS_NB_COL; ++col)
    {
      int16_t idx = col + row_num * SENSORS_NB_COL;
      if ((data->status[idx] == 5) ||
          (data->status[idx] == 9))
      {
        SOD_signal[sensor_idx][sod_row_idx][col][SOD_frame_count[sensor_idx][sod_row_idx]] = data->signal[idx];
#if (SOD_DISPLAY_STEPS)
        printf("%ld\n", data->signal[idx]);
#endif
      }
      else
      {
        normed_signal_zones[sensor_idx][sod_row_idx][col][SOD_frame_count[sensor_idx][sod_row_idx]] = 1;
#if (SOD_DISPLAY_STEP)
        printf("DEFAULT\n");
#endif
      }
    }
    ++SOD_frame_count[sensor_idx][sod_row_idx];
  }

  /* When the first SOD_DETECTION_DEPTH frames are gathered, compute normalized data */
  else if (SOD_frame_count[sensor_idx][sod_row_idx] == SOD_DETECTION_DEPTH)
  {
    for (int16_t col = 0; col < SENSORS_NB_COL; ++col)
    {
      /* Compute average signal value over frame depth */
      for (int16_t depth = 0; depth < SOD_DETECTION_DEPTH; ++depth)
      {
        SOD_signal_avg[sensor_idx][sod_row_idx][col] += SOD_signal[sensor_idx][sod_row_idx][col][depth];
      }
      SOD_signal_avg[sensor_idx][sod_row_idx][col] /= SOD_DETECTION_DEPTH;

      /* Normalize the signal value */
      for (int16_t depth = 0; depth < SOD_DETECTION_DEPTH; ++depth)
      {
        normed_signal_zones[sensor_idx][sod_row_idx][col][depth] = SOD_signal[sensor_idx][sod_row_idx][col][depth] / SOD_signal_avg[sensor_idx][sod_row_idx][col];
      }
    }
    SOD_frame_count[sensor_idx][sod_row_idx]++;
  }

  /* Normal run mode */
  else
  {
    for (int8_t col = 0; col < SENSORS_NB_COL; ++col)
    {
      int32_t idx = col + row_num * SENSORS_NB_COL;
      float normed_signal_diff = 0.0;
      if ((data->status[idx] == 5) ||
          (data->status[idx] == 9))
      {
        SOD_signal_norm[sensor_idx][sod_row_idx][col] = data->signal[idx] / SOD_signal_avg[sensor_idx][sod_row_idx][col];
        normed_signal_diff = SOD_signal_norm[sensor_idx][sod_row_idx][col] - normed_signal_zones[sensor_idx][sod_row_idx][col][0];
      }
      /* Find valid zones for calculating the stdv based on SOD_DETECTION_HIGH/LOW_THRESHOLD value */
      if ((normed_signal_diff > SOD_DETECTION_HIGH_THRESHOLD) ||
          (normed_signal_diff < SOD_DETECTION_LOW_THRESHOLD))
      {
        objectDetetionFlag_zone[sensor_idx][sod_row_idx][col] = true;
      }
      else
      {
          objectDetetionFlag_zone[sensor_idx][sod_row_idx][col] = false;
      }
    }

  }
}
/**
  * @brief  Executes the Small Object Detection (SOD) algorithm for the given peak rate and status data.
  * @note   This function processes the peak rate and status data for each sensor and zone, detects small objects, and updates detection flags.
  * @param  peak_rate    A 2D array of float values representing the peak rate data for each target and sensor zone.
  *                      - peak_rate[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION]
  * @param  status       A 2D array of uint8_t values representing the status data for each target and sensor zone.
  *                      - status[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION]
  * @retval void         This function does not return a value.
  */
void SOD_run(float peak_rate[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION],
             uint8_t status[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION])
{
#if ((NB_SENSORS == 1) && (SOD_NB_SENSOR_USED == 1))
  for (uint8_t zoneidx = 0; zoneidx < SENSORS_RESOLUTION; ++zoneidx)
  {
    SOD_data[SENSOR_IDX_0].signal[zoneidx] = (int16_t)peak_rate[TARGET_0][zoneidx];
    SOD_data[SENSOR_IDX_0].status[zoneidx] = status[TARGET_0][zoneidx];
  }
  for (uint8_t rowidxSOD = SENSORS_NB_ROW - SOD_NB_ROW_USED; rowidxSOD < SENSORS_NB_ROW; ++rowidxSOD)
  {
	  for (uint8_t col = 0; col < SENSORS_NB_COL; ++col)
	  {
		  small_obj_detect(&SOD_data[SENSOR_IDX_0], rowidxSOD, SENSOR_IDX_0);
	  }
  }

  /* update sensorwide flag */
  objectDetetionFlag_sensor[0] = false;
  for (uint8_t row = 0; row < SOD_NB_ROW_USED; ++row)
  {
	for (uint8_t col = 0; col < SENSORS_NB_COL; ++col)
	{
	  if (objectDetetionFlag_zone[0][row][col])
	  {
		  objectDetetionFlag_sensor[0] = true;
	  }
	}
  }

#elif ((NB_SENSORS == 2) && (SOD_NB_SENSOR_USED == 2))
  for (uint16_t sensorIdx = 0; sensorIdx < SOD_NB_SENSOR_USED; ++sensorIdx)
  {
    for (uint16_t zone = sensorIdx * SENSORS_RESOLUTION; zone < (sensorIdx + 1) * SENSORS_RESOLUTION; ++zone)
    {
      SOD_data[sensorIdx].signal[zone % 64] = peak_rate[TARGET_0][zone];
      SOD_data[sensorIdx].status[zone % 64] = status[TARGET_0][zone];
    }
    for (uint16_t rowidxSOD = SENSORS_NB_ROW - SOD_NB_ROW_USED; rowidxSOD < EWOK_NB_ROW; ++rowidxSOD)
    {
      objectDetetionFlag[sensorIdx] = small_obj_detect(&SOD_data[sensorIdx], rowidxSOD, sensorIdx);
      if (objectDetetionFlag[sensorIdx])
      {
#if SOD_DISPLAY_DETECTION
        printf("SMALL OBJECT DETECTED SENSOR IDX %d ROW %d\n", sensorIDX, rowidxSOD);
#endif /* SOD_DISPLAY_DETECTION */
      }
    }
  }
#else
#error "Small Object Detection sensor usage ERROR"
#endif /* NB_SENSORS */
}
