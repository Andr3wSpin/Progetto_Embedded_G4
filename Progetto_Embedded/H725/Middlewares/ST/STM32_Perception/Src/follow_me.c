/**
******************************************************************************
* @file    follow_me.c
* @author  SRA Application Team
* @brief   Main function for Follow Me algorithm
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
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "follow_me.h"
#include "robot_configuration.h"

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
/*                      FOLLOW ME CONFIGURATION                 */
/* ------------------------------------------------------------ */

/* Number of lines useb by the algoritm (starting from top row) */
#define USED_FOLLOW_ME_LINES 2 //4
#define FOLLOW_ME_NINETY_DEGREE /* Comment if you want FOLLOW_ME to work at 180 degree*/

#define DISPLAY_FOLLOW_ME

/* ------------------------------------------------------------ */
/*                  FOLLOW ME INTERNAL CONSTANTS                */
/* ------------------------------------------------------------ */
#define STATUS_OK 0
#define NEW_MIN_DIST_MARGN 10
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Since each EWOK covers 45 horizontal degree, each element covers 5.625 horizontal degree*/
static float target_degree[SENSORS_NB_COL] = {-16.875f, -11.25f, -5.625f, 0.0f, 0.0f, 5.625f, 11.25f, 16.875f};

/* ------------------------------------------------------------ */
/*                      FOLLOW ME INTERNAL DATAS                */
/* ------------------------------------------------------------ */

/* Target orientation in degree */
float angle_to_target_deg = 0;

/* Filtered range data */
float rangings_follow_me[NB_SENSORS * SENSORS_RESOLUTION];

/* ------------------------------------------------------------ */
/*                   FOLLOW ME INTERNAL FUNCTIONS               */
/* ------------------------------------------------------------ */
#define ABS(N) (((N) < 0) ? (-(N)) : (N))
/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/
/**
* @brief Calculate the position of the target to follow
*
* @param rangings sensor measurement
* @return float minimum distance measure
*/
float calculate_multiMZ_target(float *rangings);

/**
* @brief Search for a target in the FOV
*
* @param rangings distance
* @param target_changed flag if the target direction changed
* @param go_ahead flag if the target is far away and need to get closer
*/
void follow_me_search_target(float *rangings, bool *target_changed, bool *go_ahead);

/**
* @brief Get the column number from the index in the array.
*
* @param idx index in the ranging array
* @return int the column number
*/
int16_t get_column_num(int16_t idx);

/* ------------------------------------------------------------ */
/*                      FOLLOW ME FUNCTIONS                     */
/* ------------------------------------------------------------ */

/**
* @brief Navigation strategy function for the follow me algorithm
*
* @param rangings  distance measured
* @param nav_req   navigation strategy state update
*/
void follow_me(float *rangings, int8_t * state_req)
{
  bool target_changed = false;
  bool go_ahead = false;

  /* Search for a target in the FOV */
  follow_me_search_target(rangings, &target_changed, &go_ahead);

  /* MOVEMENT DECISION */
  /* Priority set on rotation */
  /* Translation will be performed once rotation is done */

  /* If rotation is requested */
  if (target_changed)
  {
    *state_req = FSM_ROTATE;
#ifdef DISPLAY_FOLLOW_ME
    printf("\n*** NEW_STATE = FOLLOW_ME_FIND_TARGET  ***\n");
#endif /* DISPLAY_FOLLOW_ME*/
  } /* target_changed*/

  /* If translation is requested */
  else if (go_ahead)
  {
    *state_req = FSM_GO_AHEAD;
#ifdef DISPLAY_FOLLOW_ME
    printf("\n*** NEW_STATE = FOLLOW_ME_GO_TO_TARGET  ***\n");
#endif /* DISPLAY_FOLLOW_ME*/
  } /* go_ahead*/

  /* Otherwise no movement required */
  else
  {
    *state_req = FSM_IDLE;
#ifdef DISPLAY_FOLLOW_ME
    printf("\n*** NEW_STATE = FOLLOW_ME_IDLE  ***\n");
#endif /* DISPLAY_FOLLOW_ME  */
  }
}

/**
* @brief Search for a target in the FOV
*
* @param rangings distance
* @param target_changed flag if the target direction changed
* @param go_ahead flag if the target is far away and need to get closer
*/
void follow_me_search_target(float *rangings, bool *target_changed, bool *go_ahead)
{
  /* Calculate the position of the target to follow */
  float lidar_distance = calculate_multiMZ_target(rangings);

  /* Flag if rotation and forward movement is needed */
  *target_changed = (ABS(angle_to_target_deg) == 0) ? false : true;
  *go_ahead = (lidar_distance > MIN_DISTANCE_FOLLOW_ME) ? true : false;

#ifdef DISPLAY_FOLLOW_ME
  for (int16_t row_num = 0; row_num < SENSORS_NB_ROW; row_num++)
  {
    for (int16_t sensor_idx = 0; sensor_idx < NB_SENSORS; sensor_idx++)
    {
      for (int16_t col_num = 0; col_num < SENSORS_NB_COL; col_num++)
      {
        printf("%4.f ", rangings[sensor_idx * SENSORS_RESOLUTION + row_num * SENSORS_NB_COL + col_num]);
      }
      printf("| ");
    }
    printf("\n");
  }
  /*ADDED: more debug*/
  printf("In search target: angle: %.1f distance: %.0f\n", angle_to_target_deg,lidar_distance);
#endif

}

/**
* @brief Retrieve the value of the angle to the target
*
* @return float return angle to target
*/
float follow_me_get_angle(void)
{
  return angle_to_target_deg;
}

/**
* @brief Calculate the position of the target to follow
*
* @param rangings sensor measurement
* @return float minimum distance measure
*/
float calculate_multiMZ_target(float *rangings)
{
  int16_t central_zone = 4; /* central element with zero degree; ADDED: removed multi sensor support*/
  int16_t central_zone_col = get_column_num(central_zone);
  int16_t min_zone_num = central_zone;

  float rangings_min = rangings[central_zone];

  /* Get min value from array of distances and take related degree (angle_to_target_deg) */
  /* Consider just the first USED_FOLLOW_ME_LINES lines  */
  for (int16_t row_idx = 0; row_idx < USED_FOLLOW_ME_LINES; ++row_idx)
  {
    for (int16_t col_idx = 0; col_idx < SENSORS_NB_COL; ++col_idx)
    {
      int16_t zone_idx = row_idx * SENSORS_NB_COL + col_idx; /*ADDED: Removed multi sensor support*/

      if (rangings[zone_idx] > 0 && rangings[zone_idx] < 1000) /*ADDED: filter on range between 0 to 1000mm*/
      {
        if (rangings[zone_idx] < (rangings_min - NEW_MIN_DIST_MARGN))
        {
          rangings_min = rangings[zone_idx];
          min_zone_num = zone_idx;
        }
        else if (ABS(rangings[zone_idx] - rangings_min) < NEW_MIN_DIST_MARGN)
        {
          if (ABS(get_column_num(zone_idx) - central_zone_col) < ABS(get_column_num(min_zone_num) - central_zone_col))
          {
            rangings_min = rangings[zone_idx];
            min_zone_num = zone_idx;
          }
        }
#ifdef DISPLAY_FOLLOW_ME
        printf("ranging_min = %.0f, zone_idx = %d\n", rangings_min, min_zone_num); /*ADDED: Debug print*/
#endif
      }
    }
  }

  angle_to_target_deg = target_degree[get_column_num(min_zone_num)];
#ifdef DISPLAY_FOLLOW_ME
  printf("column selected = %d, angle selected = %.1f\n", get_column_num(min_zone_num), angle_to_target_deg); /*ADDED: Debug print*/
#endif
  return rangings_min;
}
/**
* @brief Get the column number from the index in the array.
*
* @param idx index in the ranging array
* @return int the column number
*/
int16_t get_column_num(int16_t idx)
{
  /*ADDED: calculation details + removed multisensor support*/
  return idx % ((int16_t) SENSORS_NB_COL);
}
