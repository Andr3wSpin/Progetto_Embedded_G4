/**
  ******************************************************************************
  * @file    cliff_detection.c
  * @author  SRA Application Team
  * @brief   This file provides code for the Cliff Detection algorithm processing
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
#include "cliff_detection.h"
#include <stdio.h>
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
/* ------------------------------------------------------------ */
/*              CLIFF DETECTION LOGGING PARAMETERS              */
/* ------------------------------------------------------------ */
/* DISPLAY FLAGS */
#define CLIFFD_DISPLAY_STEPS (DISPLAY_CLIFF_DETECT & DISPLAY_INFO)       /* print debug information*/
#define CLIFFD_DISPLAY_DETECTION (DISPLAY_CLIFF_DETECT & DISPLAY_OUTPUT) /* print cliff detection status*/

/* ------------------------------------------------------------ */
/*                  CLIFF DETECTION CONSTANTS                   */
/* ------------------------------------------------------------ */

/* Cliff detection smoothing first index */
#define CLIFFD_SMOOTH_IDX_T1 0

/* Index definition for code clarification */
#define TARGET_KO -1 /* Target issue, init value, default value*/

#define CLIFF_ROW_7 0 /* Index for row 7 (starting at 0) */
#define CLIFF_ROW_6 1 /* Index for row 6 */
#define CLIFF_ROW_5 2 /* Index for row 5 */
#define CLIFF_ROW_4 3 /* Index for row 4*/

#define IDX_SENSOR_1 0 /* Index for sensor 1 in the CliffD data*/
#define IDX_SENSOR_2 1 /* Index for sensor 2 in the CliffD data*/

#if (TILT_ANGLE == 0)
#define CD_START_ROW 7 /* Searching fro, 5th row to bottom */
#elif (TILT_ANGLE == 21)
#define CD_START_ROW 4 /* Searching from 2nd row to bottom */

#else
#error "Cliff detection sensor tilt ERROR\n Current implementation does not support this tilt angle. Correct the value an try again"
#endif

#define CLIFFD_STATUS_DEPTH 3
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* ------------------------------------------------------------ */
/*                CLIFF DETECTION LOCAL TYPES                   */
/* ------------------------------------------------------------ */

/* ------------------------------------------------------------ */
/*                CLIFF DETECTION LOCAL DATA                    */
/* ------------------------------------------------------------ */
/* TODO: FIX */
bool close_range_status[NB_SENSORS];
bool close_range_status_per_zone[NB_SENSORS * SENSORS_RESOLUTION];

/* TODO: FIX */
bool cd_prev_status_close[NB_SENSORS * SENSORS_RESOLUTION][CLIFFD_STATUS_DEPTH];

#if (TILT_ANGLE == 0)
float ground_range_max[SENSORS_NB_ROW] = {9999, 9999, 9999, 9999, 9999, 9999, 670, 300}; /* TODO: FIX value */
#elif (TILT_ANGLE == 21)
/* measured ground value default robot configuration */
/* 9999,9999,150,150,130,110,94,80 */
/*float ground_range_max[SENSORS_NB_ROW] = {9999, 9999, 250, 180, 148, 118, 98, 88}; TODO: FIX value */
float ground_range_max[SENSORS_NB_ROW] = {9999, 9999, 250, 210, 170, 140, 120, 110}; TODO: FIX value */
#endif
/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/
/* ------------------------------------------------------------ */
/*          CLIFF DETECTION LOCAL FUNCTIONS                     */
/* ------------------------------------------------------------ */

void close_range(const float range[NB_SENSORS * SENSORS_RESOLUTION]);
void DEBUG_print_close_range(void);
void update_depth(void);

/* ------------------------------------------------------------ */
/*          CLIFF DETECTION FUNCTIONS                           */
/* ------------------------------------------------------------ */
/**
  * @brief  Updates the depth status for each sensor zone based on previous frames.
  * @note   This function performs a filtering operation over a specified number of frames (CLIFFD_STATUS_DEPTH).
  *         It updates the `close_range_status_per_zone` array to reflect the current status of each zone.
  * @param  None
  * @retval void        This function does not return a value.
  */
void update_depth(void)
{
    for (int16_t zone_idx = 0; zone_idx < NB_SENSORS * SENSORS_RESOLUTION; ++zone_idx)
    {
        /* Filtering over CLIFFD_STATUS_DEPTH frames */
        /* Cliff detection is true only if previous CLIFFD_STATUS_DEPTH-1 frames were also true */
        bool prev_status_before_smooth_closeRange = close_range_status_per_zone[zone_idx];
        for (int32_t depth_idx = (CLIFFD_STATUS_DEPTH - 1); depth_idx >= 0; --depth_idx)
        {
        	close_range_status_per_zone[zone_idx] &= cd_prev_status_close[zone_idx][depth_idx];
        }

        for (int32_t depth_idx = (CLIFFD_STATUS_DEPTH - 1); depth_idx > 0; --depth_idx)
        {
            cd_prev_status_close[zone_idx][depth_idx] = cd_prev_status_close[zone_idx][depth_idx - 1];
            /* close_range_status_per_zone[idx] &= cd_prev_status_close[idx][depth_idx];*/
        }
        cd_prev_status_close[zone_idx][CLIFFD_SMOOTH_IDX_T1] = prev_status_before_smooth_closeRange;
    }
}
/**
  * @brief  Executes the cliff detection algorithm for the given range data.
  * @note   This function processes the range data to detect cliffs, updates the depth status, and optionally prints debug information.
  * @param  range       A 2D array of float values representing the range data for each target and sensor zone.
  *                     - range[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION]
  * @retval void        This function does not return a value.
  */
void cliffd_run(const float range[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION])
{
    /* Compute all detection for all range */
    close_range(range[TARGET_0]);

    /* Update data over the depth */
    update_depth();

    /* PRINT DEBUG DATA */
#if (DISPLAY_DEBUG == 1) && (DISPLAY_CLIFF_DETECT == 1)
    DEBUG_print_close_range();
#endif
}

/**
 * @brief Processing for close range detection
 *
 * @param range Array of range per zone reported by the sensor - Single target
 * @param status  Array of the status per zone reported by the sensor - Single target
 * @param close_range_status Array of close cliff flag per column
 */
void close_range(const float range[NB_SENSORS * SENSORS_RESOLUTION])
{
    /* Compute the flag over all zones => output is given per column. If any rows in the current column is true, the col will be true */
    for (int8_t sensor_idx = 0; sensor_idx < NB_SENSORS; ++sensor_idx)
    {
    	close_range_status[sensor_idx] = false;
        for (int8_t row = CD_START_ROW; row < SENSORS_NB_ROW; ++row)
        {
        	uint8_t flag_row = row-CD_START_ROW;
            for (int8_t col = 0; col < SENSORS_NB_COL; ++col)
            {
                int16_t zone_idx = sensor_idx * SENSORS_RESOLUTION + row * SENSORS_NB_COL + col;
                int16_t flag_zone_idx = sensor_idx * SENSORS_RESOLUTION + flag_row * SENSORS_NB_COL + col;

                if (range[zone_idx] > ground_range_max[row])
                {

                	close_range_status_per_zone[flag_zone_idx] = true;
                	close_range_status[sensor_idx] = true;
#if (DISPLAY_DEBUG == 1) && (DISPLAY_CLIFF_DETECT == 1)
                    /* PRINT DEBUG DATA */
                    printf("CLOSE FLAG - sensor:%d row:%d col:%d range:%d expected: %d\n", sensor_idx, row, col, (int)range[zone_idx], (int)ground_range_max[row]);
#endif
                }
                else
                {
                	close_range_status_per_zone[flag_zone_idx] = false;
                }
            }
        }
    }
}

/**
 * @brief Fill the giver arguments with all 3 cliff status
 *
 * @param zone_idx index of the zone to get the data
 * @param closeRange Flag for close range detection
 * @param medianRange Flag for median range detection
 * @param longRange Flag for long range detection
 */
bool cliffd_get_detection_flag(const uint16_t sensor_idx)
{
    return close_range_status[sensor_idx];
}

bool cliffd_get_detection_flag_zone(const uint16_t zone_idx)
{
    return close_range_status_per_zone[zone_idx];
}

/**
  * @brief  Initializes the previous status array to false for all sensor zones and depths.
  * @note   This function sets all elements in the `cd_prev_status_close` array to `false`, effectively resetting the previous status.
  * @param  None
  * @retval void        This function does not return a value.
  */
void previous_status_init(void)
{
    for (int16_t zone_idx = 0; zone_idx < NB_SENSORS * SENSORS_RESOLUTION; ++zone_idx)
    {
        for (size_t depth = 0; depth < CLIFFD_STATUS_DEPTH; ++depth)
        {
            cd_prev_status_close[zone_idx][depth] = false;
        }
    }
}

/**
 * @brief Initialize the cliff detection algorithm
 *
 */
void cliffd_init()
{
	previous_status_init();
}



#if (DISPLAY_DEBUG == 1) && (DISPLAY_CLIFF_DETECT == 1)
/* DEBUG PRINT FUNCTIONS */
void DEBUG_print_close_range()
{
    printf("Close Range Cliff Detection\n");
    for (int8_t sensor = 0; sensor < NB_SENSORS; ++sensor)
    {
        for (int16_t col = 0; col < SENSORS_NB_COL; ++col)
        {
            int16_t idx = sensor * SENSORS_NB_COL + col;
            printf("%d ", close_range_status_per_zone[idx]);
        }
        printf("\t");
    }
    printf("\n");
}
#endif /*(DISPLAY_DEBUG == 1) && (DISPLAY_CLIFF_DETECT == 1) */
