/**
  ******************************************************************************
  * @file    navigation.h
  * @author  SRA Application Team
  * @brief   This file provides header for the navigation strategy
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
#ifndef H_NAVIGATION
#define H_NAVIGATION

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
/* Exported types ------------------------------------------------------------*/
typedef struct NavigationRequest
{
  int speed_req;
  int state_req;
} nav_request;

typedef enum
{
    FSM_EXIT,
    FSM_IDLE,
    FSM_GO_AHEAD,
    FSM_GO_BACK,
    FSM_STOP,
    FSM_ROTATE
} fsm_state_list;

typedef enum
{
    NORMAL_SPEED_STATE,
    SLOW_SPEED_STATE,
    NO_SPEED_STATE
} speed_state_list;
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void navigation(float const *const rangings, int8_t *speed_req, int8_t *stat_req);

#ifdef __cplusplus
}
#endif
#endif /* _NAVIGATION_H */
