/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : command.h
  * @brief          : header file for command.c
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
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#ifndef INC_COMMAND_H_
#define INC_COMMAND_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32g0xx_hal.h"
#include "message.h"
#include "imu.h"
#include "main.h"
#include "odometry_imu.h"

void executeCommand(message* Rpi);

#ifdef __cplusplus
}
#endif
#endif /* INC_COMMAND_H_ */
