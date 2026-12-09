/**
  ******************************************************************************
  * @file           : message.h
  * @brief          : This file provides functions for message handling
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

#ifndef INC_MESSAGE_H_
#define INC_MESSAGE_H_

#ifdef __cplusplus
extern "C" {
#endif

  
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_UART_MSG    255   /* max length for incoming message */

typedef enum {
	informative,
	answer_positive,
	answer_negative
} string_type;

typedef enum {
  wrong_Comm,
  no_Comm,
  get_fw_version_Comm,
  get_sensor_status_Comm,
  get_mvmt_status_Comm,
  get_calibration_Comm,
  set_calibration_Comm,
  checkMotors_Comm,
  set_ctrl_type_Comm,
  angle_control_Comm,
  start_forward_Comm,
  start_forward_distance_Comm,
  start_forward_time_Comm,
  start_backward_Comm,
  start_backward_distance_Comm,
  start_backward_time_Comm,
  stop_motors_Comm,
  set_linear_speed_Comm,
  set_linear_R_speed_Comm,
  set_linear_L_speed_Comm,
  set_angular_speed_Comm,
  get_linear_speed_Comm,
  get_linear_R_speed_Comm,
  get_linear_L_speed_Comm,
  get_angular_speed_Comm,
  set_motor_offset_Comm,
  get_direction_Comm,
  get_movement_Comm,
  clear_odometry_Comm,
  clear_position_Comm,
  clear_theta_Comm,
  clear_speed_Comm,
  start_write_sd_Comm,
  stop_write_sd_Comm,
  start_write_uart,
  stop_write_uart,
  go_curve_Comm,
  go_curve_rev_Comm,
  set_curve_radius_Comm,
  set_motor_calibration_Comm,
  ibc_test_Comm,  
  get_distance_Comm,
  get_angle_Comm,
  joypad_mode_Comm,
  get_position_Comm,
  reset_position_Comm
} commands;

typedef struct _message6
{
	int32_t typealgo;
	int32_t flagpresence;
	char function[MAX_UART_MSG];
	int32_t angle;
	int32_t time;
	int32_t distance;
	int32_t left;
	int32_t right;
	uint8_t forwardSpeed;
	uint8_t rotationSpeed;
	commands command;
	uint8_t use_ramp;
}message6;

/* structure for message from uart2 */
typedef struct _message
{
  int32_t   state;
  uint8_t   ctrlType;
  int32_t   distance;
  int32_t   time;
  float     position;
  float     theta;
  float     ref_theta;
  int16_t 	curveRadius;
  int16_t   linearSpeed;
  int16_t   linearRSpeed;
  int16_t   linearLSpeed;
  int16_t   angularSpeed;
  float     motor_offset;
  uint8_t 	write_uart;
  commands  command;

  uint8_t use_ramp;
} message;

int8_t parseUart(message * Rpi, char *inDataBuff);
void sendMessageToHost(char *data, string_type stype);
void resetCommand(message* Rpi);

#ifdef __cplusplus
}
#endif

#endif /* INC_MESSAGE_H_ */
