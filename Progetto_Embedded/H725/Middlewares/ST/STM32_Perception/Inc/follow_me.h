/**
  ******************************************************************************
  * @file    follow_me.h
  * @author  SRA Application Team
  * @brief   This file provides header for the follow me algorithm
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
#ifndef _FOLLOW_ME_H_
#define _FOLLOW_ME_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "navigation.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
/**
 * @brief Navigation strategy function for the follow me algorithm
 *
 * @param rangings  distance measured
 * @param nav_req   navigation strategy state update
 */
void follow_me(float *rangings, int8_t * nav_req);

/**
 * @brief Retrieve the value of the angle to the target
 *
 * @return float return angle to target
 */
float follow_me_get_angle(void);

#ifdef __cplusplus
}
#endif

#endif /*_FOLLOW_ME_H */
