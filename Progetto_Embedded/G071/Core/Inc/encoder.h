/**
  ******************************************************************************
  * @file           : encoder.h
  * @brief          : This file provides functions and parameters for encoders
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

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <math.h>
#include "stm32g0xx_hal.h"

#define SPEED_LUT_SIZE 20
#define PULSES_PER_REVOLUTION 1060
#define WHEEL_RADIUS 3.25
#define SPEED_CHECK_TIMEOUT 3000
#define PWM_MAX 49959
#define INTER_AXIS_LEN 11.5
#define INV_INTER_AXIS_LEN (1/INTER_AXIS_LEN)
#define OFFSET_MOTOR_DX 1.0
#define OFFSET_MOTOR_SX 1.0
#define TIME_TO_CRUISE 1000
#define START_SPEED_RATE 0.7f
#define MIN_REF_SPEED 1
#define START_SPEED 50
#define SPEED_MEASURE_FREQ 100

#define CIRCUMFERENCE (2.0F * M_PI * RADIUS)
#define DISTANCE_PER_TICK ((2.0f * M_PI * WHEEL_RADIUS) / PULSES_PER_REVOLUTION)
#define SPEED_PER_TICK (DISTANCE_PER_TICK * SPEED_MEASURE_FREQ)
#define PULSES_PER_DEGREE (PULSES_PER_REVOLUTION / 360)
#define DELTA_DEGREE_PERCENTAGE (1.0f/PULSES_PER_REVOLUTION)
#define DELTA_DISTANCE (DELTA_DEGREE_PERCENTAGE * 2 * M_PI * RADIUS)
#define DEGREES_PER_CHECK_SPEED 10
#define DISTANCE_PER_ANGLE (2.0f * M_PI * RADIUS / 360.0f)
#define DISTANCE_FOR_SPEED (DEGREES_PER_CHECK_SPEED * DISTANCE_PER_ANGLE)
#define PULSES_PER_CHECK_SPEED (DEGREES_PER_CHECK_SPEED*PULSES_PER_DEGREE)
#define DISTANCE_TO_ANGLE (360/(M_PI * INTER_AXIS_LEN))
#define D_ALPHA ((2*asin(DISTANCE_PER_TICK/(2*INTER_AXIS_LEN))) * 180 / M_PI)
#define RAD2DEG (180/M_PI)

#define STEP_NUM SPEED_LUT_SIZE
#define DELTA_STEP PWM_MAX/STEP_NUM

#define IS_RIGHT_WHEEL_FRONT_DIRECTION() (HAL_GPIO_ReadPin(PB10_PHASE_A_GPIO_Port, PB10_PHASE_A_Pin) == GPIO_PIN_SET)
#define IS_LEFT_WHEEL_FRONT_DIRECTION() (HAL_GPIO_ReadPin(PB11_PHASE_B_GPIO_Port, PB11_PHASE_B_Pin) == GPIO_PIN_RESET)

typedef struct{
    int32_t ticks;	/* ticks counter, signed */
    float speed;	/* current speed */
    float distance;	/* distance covered */
    uint32_t time;	/* time from last reading */
}ENCODER_ODOMETER;

typedef struct{
    float delta_distance_dx;	/* delta distance covered by right wheel */
    float delta_distance_sx;	/* delta distance covered by left wheel */
}ENCODER_DELTA_ODOMETER;

typedef struct{
	float speed;
	float position;
	int32_t ticks;
	int32_t last_counter_value;
}ENCODER_INSTANCE;

typedef enum {
    DX,
    SX
}ENCODER_WHEEL;

typedef struct{
    float center_distance;	/* distance covered by the center of mass of the robot */
    float angle;		/* angle covered by the robot */
}ROBOT_MVT;

typedef struct{
	float x;				/* x-coordinate of the center of mass of the robot */
	float y;				/* y-coordinate of the center of mass of the robot */
	float theta;			/* orientation of the robot */
}ROBOT_POS;
void update_encoders();
void reset_speed();
void reset_distance();
void reset_delta_distance();
void reset_ticks();
void set_pwm_value(ENCODER_WHEEL wheel, uint16_t value);
int32_t get_ticks(ENCODER_WHEEL side);
float get_speed(ENCODER_WHEEL side);
float get_com_speed();
void update_speed();
float get_distance(ENCODER_WHEEL side);
float get_delta_distance(ENCODER_WHEEL side);
float get_angle();
void update_distance_dx();
void update_distance_sx();
void update_mvt(void);
float get_distance_center();
float get_angle_center();
void init_encoder();
void init_speed_control();
void disable_speed_control();
void enable_speed_control(float ref_speed_dx, float ref_speed_sx);
void speed_control(uint8_t is_ramp_enabled);
uint8_t calib_motor_speed();
void get_lut(char* buf, uint8_t motor);
void get_position(float* x, float* y, float* theta);
void reset_position();
void update_position(float d_left, float d_right);

#ifdef __cplusplus
}
#endif

#endif /* INC_ENCODER_H_ */
