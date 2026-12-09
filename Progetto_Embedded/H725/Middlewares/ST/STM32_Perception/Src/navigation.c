/**
  ******************************************************************************
  * @file    navigation.c
  * @author  SRA Application Team
  * @brief   Functions use for robot navigation strategy.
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
#include "navigation.h"
#include "robot_configuration.h"
#include "cliff_detection.h"
#include "SmallObjectDetect.h"
#include "stdbool.h"
#include "stdio.h"
/** @addtogroup MAIN_GROUP< OPTIONAL >
  * @{
  */

/** @defgroup SUB_GROUP< OPTIONAL >
  * @brief
  * @{
  */
/* Global variables ----------------------------------------------------------*/
speed_state_list speed_state = NO_SPEED_STATE;
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/
/**
 * @brief Get the sensor minimal distance from an object
 *
 * @param rangings  sensor measurement
 * @param sensorIdx index of the sensor
 * @param col_l     index of the first element in the row to considere
 * @param col_r     index of the last element in the row to considere
 * @param nb_row    number of row from the top to considere
 * @return float    minimum distance
 */
float get_sensor_min_distance(const float *const rangings, const int sensorIdx, const int col_l, const int col_r, const int nb_row)
{
  float rangings_min = SENSOR_MAX_RANGE + 1;

  /* Get min value from array of distances */
  for (int zone_num = sensorIdx * SENSORS_RESOLUTION; zone_num < sensorIdx * SENSORS_RESOLUTION + SENSORS_NB_COL * nb_row; zone_num++)
  {
    int idx = zone_num % (int)(SENSORS_NB_COL);

    if ((col_l <= idx) && (idx <= col_r) && (rangings[zone_num] <= rangings_min)) /* Only looking at data between col_l and col_r */
    {
      rangings_min = rangings[zone_num];
    }
  }

  return rangings_min;
}

/**
 * @brief Get the min distance object in front of robot
 *
 * @param rangings
 * @return minimum distance of obstacle
 */
float get_front_min_distance(const float *const rangings)
{
#if (NB_SENSORS == 1)
  return get_sensor_min_distance(rangings, SENSOR_IDX_0, 0, SENSORS_NB_COL - 1, NB_ROW_USE_FOR_DIST);
#else
  /* Get closest obstacle distance on left side from array of distances*/
  float rangings_min_left = get_sensor_min_distance(rangings, SENSOR_IDX_0, 0, SENSORS_NB_COL - 1, NB_ROW_USE_FOR_DIST);
  /* Get closest obstacle distance on right side from array of distances*/
  float rangings_min_right = get_sensor_min_distance(rangings, SENSOR_IDX_1, 0, SENSORS_NB_COL - 1, NB_ROW_USE_FOR_DIST);

  if (rangings_min_left <= rangings_min_right)
  {
    return rangings_min_left;
  }
  else
  {
    return rangings_min_right;
  }
#endif
}

/**
 * @brief           Function use to control the speed of the robot
 *
 * @param rangings  sensor measurement
 * @param nav_req   navigation strategy state update
 */
void navigation(float const *const rangings, int8_t *speed_req, int8_t *state_req) /* TODO: Check if input correctly used */
{
  /* Get the distance to the next obstacle */
  float obstacle_distance = get_front_min_distance(rangings);
  /* Get the cliff information*/
  bool small_obj_detected = false;

#if RUN_CLIFF_DETECT
  bool close = cliffd_get_detection_flag(0);
#endif
#if RUN_SMALL_OBJ_DETECT
  SOD_get_sensor_detection_flag(0,&small_obj_detected);
#endif

  switch (speed_state)
  {
  case NO_SPEED_STATE:
    if (!close && !small_obj_detected && (obstacle_distance > MIN_DIST_OBSTACLE))
    {
      if (obstacle_distance <= SLOW_DIST_OBSTACLE)
      {
        speed_state = SLOW_SPEED_STATE;
        *speed_req = SLOW_SPEED;
#if DISPLAY_INFO
        printf("NO_SPEED -> SLOW\n");
#endif
      }
      else
      {
        speed_state = NORMAL_SPEED_STATE;
        *speed_req = NORMAL_SPEED;
#if DISPLAY_INFO
        printf("NO_SPEED -> NORMAL\n");
#endif
      }
      *state_req = FSM_GO_AHEAD;
    }
    else
    {
      speed_state = NO_SPEED_STATE;
      *speed_req = 0;
      *state_req = FSM_ROTATE;
    }
    break;

  case NORMAL_SPEED_STATE:
    if (small_obj_detected || close || (obstacle_distance <= MIN_DIST_OBSTACLE))
    {
      speed_state = NO_SPEED_STATE;
      *speed_req = 0;
      *state_req = FSM_ROTATE;
#if DISPLAY_INFO
      printf("NORMAL -> NO_SPEED\n");
#endif
    }
    else if (obstacle_distance <= SLOW_DIST_OBSTACLE)
    {
      speed_state = SLOW_SPEED_STATE;
      *speed_req = SLOW_SPEED;
      *state_req = FSM_GO_AHEAD;
#if DISPLAY_INFO
      printf("NORMAL -> SLOW\n");
#endif
    }
    else
    {
      speed_state = NORMAL_SPEED_STATE;
      *speed_req = NORMAL_SPEED;
      *state_req = FSM_GO_AHEAD;
    }
    break;

  case SLOW_SPEED_STATE:
    if (small_obj_detected || close || (obstacle_distance <= MIN_DIST_OBSTACLE))
    {
      speed_state = NO_SPEED_STATE;
      *speed_req = 0;
      *state_req = FSM_ROTATE;
#if DISPLAY_INFO
      printf("SLOW -> NO_SPEED\n");
#endif
    }
    else if (obstacle_distance > SLOW_DIST_OBSTACLE)
    {
      speed_state = NORMAL_SPEED_STATE;
      *speed_req = NORMAL_SPEED;
      *state_req = FSM_GO_AHEAD;
#if DISPLAY_INFO
      printf("SLOW -> NORMAL\n");
#endif
    }
    else
    {
      speed_state = SLOW_SPEED_STATE;
      *speed_req = SLOW_SPEED;
      *state_req = FSM_GO_AHEAD;
    }
    break;
  }
#if DISPLAY_DEBUG
  printf("cl = %d | sm = %d | obs = %d | sp = %d | req = %d\n", close, small_obj_detected, (int)obstacle_distance, *speed_req, *state_req);
#endif
}
