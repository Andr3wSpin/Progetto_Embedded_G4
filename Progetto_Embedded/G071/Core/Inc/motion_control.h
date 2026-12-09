/**
  ******************************************************************************
  * @file           : motion_control.h
  * @brief          : This file provides functions for motion control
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

#ifndef INC_MOTION_CONTROL_H_
#define INC_MOTION_CONTROL_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "message.h"
#include "main.h"

enum FSM_motorCtrl {
       FSM_INIT, FSM_IDLE, FSM_STOP, FSM_FORWARD, FSM_BACKWARD, FSM_ANGLE, FSM_CHECK_ANGLE, FSM_GO_CURVE,
	   FSM_GO_CURVE_REV, FSM_CHECK_TIME, FSM_CHECK_DISTANCE, FSM_CALIBRATE_MOTOR_SPEED, FSM_JOYPAD_MODE
};

enum FSM_motorCtrl fsm_motion_control(enum FSM_motorCtrl, message*);
HAL_StatusTypeDef checkMotors(void); 
int32_t motion_control(int32_t channel, int32_t value);
void enable_motors(void);
void disable_motors(void);
int8_t get_direction(void);

#ifdef __cplusplus
}
#endif
#endif /* INC_MOTION_CONTROL_H_ */
