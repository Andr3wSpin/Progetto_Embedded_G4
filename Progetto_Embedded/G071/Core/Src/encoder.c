/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : encoder.c
  * @brief          : Main program body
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
#include "encoder.h"
#include "main.h"

static volatile ENCODER_ODOMETER my_encoder_dx;	           /* struct to manage encoder */
static volatile ENCODER_ODOMETER my_encoder_sx;	           /* struct to manage encoder */
static volatile ROBOT_MVT my_robot_movement;               /* struct to manage covered distance and angle by the robot */
static volatile ROBOT_POS my_robot_pos;	                   /* struct to manage position and orientation of the robot, in the x-y plane */
static volatile ENCODER_DELTA_ODOMETER my_delta_encoder;   /* struct to manage delta encoder (reset after sending it) */
volatile ENCODER_INSTANCE my_encoder_instance_dx;          /* struct to manage encoder */
volatile ENCODER_INSTANCE my_encoder_instance_sx;          /* struct to manage encoder */

static float i_dx_Temp = 0.0, i_sx_Temp = 0.0;             /* Integral value, PID regulator */
static float d_dx_Temp = 0.0, d_sx_Temp = 0.0;             /* Derivative value, PID regulator */

int32_t pwm_dx = 0;                                        /* pwm value for right motor */
int32_t pwm_sx = 0;                                        /* pwm value for left motor */
float curr_speed_dx, curr_speed_sx;                        /* current speed for left and right motor */
float ref_speed_dx_gb, ref_speed_sx_gb;                    /* reference speed for left and right motor */
uint8_t do_speed_control = FALSE;                          /* flag to enable speed control */
uint32_t start_pid_timer = 0;
float d_alpha;

extern TIM_HandleTypeDef HTIM_PWM_SX;
extern TIM_HandleTypeDef HTIM_PWM_DX;
extern TIM_HandleTypeDef HTIM_ENC_DX;
extern TIM_HandleTypeDef HTIM_ENC_SX;

float speed_dx_LUT[SPEED_LUT_SIZE] = {
                                      0.00, 0.00, 0.00, 0.00, 10.37, 15.44, 20.27, 25.11, 29.95, 34.79,
                                      39.40, 44.46, 49.53, 53.91, 58.98, 63.82, 68.42, 73.26, 77.41, 81.33
};
float speed_sx_LUT[SPEED_LUT_SIZE] = {
                                      0.00, 0.00, 0.00, 0.00, 10.37, 15.44, 20.27, 25.11, 29.95, 34.79, 
                                      39.40, 44.46, 49.53, 53.91, 58.98, 63.82, 68.42, 73.26, 77.41, 81.33
};

/**
  * @brief  Check  Overflow
  * @param  value1, value2 encoder counts
  * @retval TRUE or FALSE status
  */
int8_t check_overflow_int16(int16_t value1, int16_t value2)
{
	int32_t product = (int32_t)value1 * (int32_t)value2;
	if (product < - 268435456)
        {
		return TRUE;
        }
	return FALSE;
}

/**
  * @brief  Update encoders speed and position, called by timer callback
  * @param  None
  * @retval None
  */
void update_encoders()
{
    int16_t temp_counter_dx = __HAL_TIM_GET_COUNTER(&HTIM_ENC_DX);	/* get last values from encoder, right wheel */
    int16_t temp_counter_sx = __HAL_TIM_GET_COUNTER(&HTIM_ENC_SX);	/* get last values from encoder, left wheel */
    int32_t delta_ticks_speed_dx, delta_ticks_speed_sx;
    int8_t idx;
    static uint8_t first_time = 1;
    static int32_t arr_delta_ticks_speed_dx[5];
    static int32_t arr_delta_ticks_speed_sx[5];
    if(first_time)
    {
    	delta_ticks_speed_dx = 0;
        delta_ticks_speed_sx = 0;
        first_time = 0;
        for(idx = 0; idx < 5; idx++)
        {
            arr_delta_ticks_speed_dx[idx] = 0;
            arr_delta_ticks_speed_sx[idx] = 0;
        }
    }
    else
    {
    	/* right wheel */
        if(temp_counter_dx == my_encoder_instance_dx.last_counter_value)
        {
            delta_ticks_speed_dx = 0;
        }
        else if(temp_counter_dx > my_encoder_instance_dx.last_counter_value)
        {
            if (check_overflow_int16(temp_counter_dx, my_encoder_instance_dx.last_counter_value))
            {
            	/* the robot right wheel is going forward, after register overflow */
                delta_ticks_speed_dx = (__HAL_TIM_GET_AUTORELOAD(&HTIM_ENC_DX)) - temp_counter_dx + my_encoder_instance_dx.last_counter_value;
            }
            else
            {
            	/* the robot right wheel is going backward */
                delta_ticks_speed_dx = my_encoder_instance_dx.last_counter_value - temp_counter_dx;
            }
        }
        else
        {
        	if (check_overflow_int16(temp_counter_dx, my_encoder_instance_dx.last_counter_value))
            {
        		/* the robot right wheel is going backward, after register overflow */
        		delta_ticks_speed_dx = (__HAL_TIM_GET_AUTORELOAD(&HTIM_ENC_DX)) + temp_counter_dx - my_encoder_instance_dx.last_counter_value;
            }
            else
            {
            	/* the robot right wheel is going forward */
            	delta_ticks_speed_dx = my_encoder_instance_dx.last_counter_value - temp_counter_dx;
            }
        }

        /* left wheel */
        if(temp_counter_sx == my_encoder_instance_sx.last_counter_value)
		{
			delta_ticks_speed_sx = 0;
		}
		else if(temp_counter_sx > my_encoder_instance_sx.last_counter_value)
		{
			if (check_overflow_int16(temp_counter_sx, my_encoder_instance_sx.last_counter_value))
			{
				/* the robot left wheel is going forward, after register overflow */
				delta_ticks_speed_sx = (__HAL_TIM_GET_AUTORELOAD(&HTIM_ENC_SX)) - temp_counter_sx + my_encoder_instance_sx.last_counter_value;
			}
			else
			{
				/* the robot left wheel is going backward */
				delta_ticks_speed_sx = my_encoder_instance_sx.last_counter_value - temp_counter_sx;
			}
		}
		else
		{
			if (check_overflow_int16(temp_counter_sx, my_encoder_instance_sx.last_counter_value))
			{
				/* the robot left wheel is going backward, after register overflow */
				delta_ticks_speed_sx = (__HAL_TIM_GET_AUTORELOAD(&HTIM_ENC_SX)) + temp_counter_sx - my_encoder_instance_sx.last_counter_value;
			}
			else
			{
				/* the robot left wheel is going forward */
				delta_ticks_speed_sx = my_encoder_instance_sx.last_counter_value - temp_counter_sx;
			}
		}
    }
    /*delta_ticks_speed_dx = -delta_ticks_speed_dx;
    delta_ticks_speed_sx = -delta_ticks_speed_sx;*/

    /* update ticks counter */
    my_encoder_instance_dx.ticks = delta_ticks_speed_dx;
    my_encoder_instance_sx.ticks = delta_ticks_speed_sx;

    /* mean filter for dx wheel */
    for(idx = 4; idx > 0; idx--)
    {
        arr_delta_ticks_speed_dx[idx] = arr_delta_ticks_speed_dx[idx-1];
    }
    arr_delta_ticks_speed_dx[0] = (int32_t)delta_ticks_speed_dx;
    my_encoder_instance_dx.speed = (arr_delta_ticks_speed_dx[0] + arr_delta_ticks_speed_dx[1]
                  + arr_delta_ticks_speed_dx[2] + arr_delta_ticks_speed_dx[3] + arr_delta_ticks_speed_dx[4]) * 0.2f;
    my_encoder_instance_dx.speed = my_encoder_instance_dx.speed * SPEED_PER_TICK;

    /* my_encoder_instance_dx.speed = (float)delta_ticks_speed_dx * SPEED_PER_TICK; */
    my_encoder_instance_dx.position += (float)delta_ticks_speed_dx * DISTANCE_PER_TICK;
    my_encoder_instance_dx.last_counter_value = temp_counter_dx;

    /* mean filter for sx wheel */
    for(idx = 4; idx > 0; idx--)
    {
        arr_delta_ticks_speed_sx[idx] = arr_delta_ticks_speed_sx[idx-1];
    }
    arr_delta_ticks_speed_sx[0] = (int32_t)delta_ticks_speed_sx;
    my_encoder_instance_sx.speed = (arr_delta_ticks_speed_sx[0] + arr_delta_ticks_speed_sx[1]
                  + arr_delta_ticks_speed_sx[2] + arr_delta_ticks_speed_sx[3] + arr_delta_ticks_speed_sx[4]) * 0.2f;
    my_encoder_instance_sx.speed = my_encoder_instance_sx.speed * SPEED_PER_TICK;

    /* my_encoder_instance_sx.speed = (float)delta_ticks_speed_sx * SPEED_PER_TICK; */
    my_encoder_instance_sx.position += (float)delta_ticks_speed_sx * DISTANCE_PER_TICK;
    my_encoder_instance_sx.last_counter_value = temp_counter_sx;

    /* update robot odometry */
    update_mvt();
    update_position((float)delta_ticks_speed_sx * DISTANCE_PER_TICK, (float)delta_ticks_speed_dx * DISTANCE_PER_TICK);
}

/**
  * @brief  Update the robot movement (center of mass and angle)
  * @param  None
  * @retval None
  */
void update_mvt(void)
{
  my_robot_movement.center_distance = my_robot_movement.center_distance + (my_encoder_instance_dx.ticks + my_encoder_instance_sx.ticks) * DISTANCE_PER_TICK * 0.5f;
  my_robot_movement.angle = my_robot_movement.angle + (my_encoder_instance_sx.ticks - my_encoder_instance_dx.ticks) * (d_alpha);
}

uint8_t is_robot_moving(){
  return TRUE;
}

/**
  * @brief  Update encoders speed and position, called by timer callback
  * @param  None
  * @retval None
  */
void update_position(float d_left, float d_right){

  float d, delta_theta;
  if(is_robot_moving()){
    d = (my_encoder_instance_dx.ticks + my_encoder_instance_sx.ticks) * DISTANCE_PER_TICK * 0.5f;
    delta_theta = (my_encoder_instance_dx.ticks - my_encoder_instance_sx.ticks) * DISTANCE_PER_TICK * INV_INTER_AXIS_LEN;
  }
  else{
    d = 0.0f;
    delta_theta = 0.0f;
  }

  my_robot_pos.x = my_robot_pos.x + (d * cosf(my_robot_pos.theta + 0.5 * delta_theta));
  my_robot_pos.y = my_robot_pos.y - (d * sinf(my_robot_pos.theta + 0.5 * delta_theta));
  my_robot_pos.theta = my_robot_pos.theta - delta_theta;

  if(my_robot_pos.theta > (2 * M_PI))
    my_robot_pos.theta = my_robot_pos.theta - (2 * M_PI);
  if(my_robot_pos.theta < -(2 * M_PI))
    my_robot_pos.theta = my_robot_pos.theta + (2 * M_PI);

  return;
}

/**
  * @brief  Get the current speed value
  * @param  side: Encoder wheel side (DX or SX)
  * @retval Current speed value
  */
float get_speed(ENCODER_WHEEL side)
{
  float curr_speed = 0.0f;
  if(side == DX)
      curr_speed = my_encoder_instance_dx.speed;
  else
      curr_speed = my_encoder_instance_sx.speed;
  return curr_speed;
}

/**
  * @brief  Get the closest speed from LUT
  * @param  ref_speed_dx: Reference speed for the right wheel
  * @param  ref_speed_sx: Reference speed for the left wheel
  * @retval None
  */
void get_pwm_speed_lut(float ref_speed_dx, float ref_speed_sx)
{
  if(ref_speed_dx <= 10)
    pwm_dx = 9600;
  else if(ref_speed_dx <= 15)
    pwm_dx = 13400;
  else if(ref_speed_dx <= 20)
    pwm_dx = 16600;
  else if(ref_speed_dx <= 25)
    pwm_dx = 20000;
  else
    pwm_dx = 24510;

  if(ref_speed_sx <= 10)
    pwm_sx = 9600;
  else if(ref_speed_sx <= 15)
    pwm_sx = 13000;
  else if(ref_speed_sx <= 20)
    pwm_sx = 16600;
  else if(ref_speed_sx <= 25)
    pwm_sx = 19406;
  else
    pwm_sx = 23269;

  /* right motor needs to be slightly compensated */
  pwm_dx = (int32_t)(pwm_dx*OFFSET_MOTOR_DX);

  /* left motor needs to be slightly compensated */
  pwm_sx = (int32_t)(pwm_sx*OFFSET_MOTOR_SX);
}

/**
  * @brief  Regulate PWM to control speed using PID controller
  * @param  err_value: Error value
  * @retval Delta PWM value
  */
float reduce_speed_error_pid_dx(float err_value)
{
  /* constants for PID */
  const float Kp = 50;
  const float Ki = 1;
  const float Kd = 10;
  const float iMax = 100.0;
  const float iMin = -100.0;
  float P_Term, I_Term, D_Term, delta_pwm;

  /* Proportional Term calculation */
  P_Term = Kp * err_value;

  /* Integral Term calculation */
  i_dx_Temp += err_value;
  if (i_dx_Temp > iMax)
    i_dx_Temp = iMax;
  else if (i_dx_Temp < iMin)
    i_dx_Temp = iMin;

  I_Term = Ki * i_dx_Temp;

  /* Derivative Term calculation */
  D_Term = Kd * (d_dx_Temp - err_value);
  d_dx_Temp = err_value;

  /* delta_pwm calculation */
  delta_pwm = P_Term + I_Term + D_Term;

  return delta_pwm;
}

/**
  * @brief  Regulate PWM to control speed using PID controller
  * @param  err_value: Error value
  * @retval Delta PWM value
  */
float reduce_speed_error_pid_sx(float err_value)
{
  /* constants for PID */
  const float Kp = 50;
  const float Ki = 1;
  const float Kd = 10;
  const float iMax = 100.0;
  const float iMin = -100.0;

  float P_Term, I_Term, D_Term, delta_pwm;

  /* Proportional Term calculation */
  P_Term = Kp * err_value;

  /* Integral Term calculation */
  i_sx_Temp += err_value;
  if (i_sx_Temp > iMax)
    i_sx_Temp = iMax;
  else if (i_sx_Temp < iMin)
    i_sx_Temp = iMin;

  I_Term = Ki * i_sx_Temp;

  /* Derivative Term calculation */
  D_Term = Kd * (d_sx_Temp - err_value);
  d_sx_Temp = err_value;

  /* delta_pwm calculation */
  delta_pwm = P_Term + I_Term + D_Term;

  return delta_pwm;
}

/**
  * @brief  Set PWM value for each motor
  * @param  wheel: DX or SX
  * @param  value: PWM value
  * @retval None
  */
void set_pwm_value(ENCODER_WHEEL wheel, uint16_t value)
{
	if (wheel == DX)
        {
		pwm_dx = value;
        }
	else
        {
		pwm_sx = value;
        }
}

/**
  * @brief  Control the speed of motors
  * @param  is_ramp_enabled: Flag to enable ramp
  * @retval None
  */
void speed_control(uint8_t is_ramp_enabled)
{
  /* static uint8_t are_motors_starting = FALSE; */
  static uint8_t higher_torque_needed = FALSE;
  int32_t delta_pwm_dx, delta_pwm_sx;
  float error_speed_dx, error_speed_sx;
  float rate = 1.0f, delta_time;
  float ref_speed_dx, ref_speed_sx;
  float curr_speed_dx, curr_speed_sx;

  const int32_t pwm_min = 5000;
  const int32_t pwm_max = 49957;
  const int32_t pwm_start = 40000;
  const int32_t pwm_delta = 100;

  static uint32_t prev_pid_time= 0;
  uint32_t cur_pid_time=0;

  /* get the reference speed */
  ref_speed_dx = SIGN(ref_speed_dx_gb) * MAX(rate * fabs(ref_speed_dx_gb), MIN_REF_SPEED);
  ref_speed_sx = SIGN(ref_speed_sx_gb) * MAX(rate * fabs(ref_speed_sx_gb), MIN_REF_SPEED);

  /* Set high pwm until motors starts rotating */
  curr_speed_dx = get_speed(DX);
  curr_speed_sx = get_speed(SX);

  if(((fabs(curr_speed_dx) < 0.05) && (ref_speed_dx_gb != 0)) ||
	 ((fabs(curr_speed_sx) < 0.05) && (ref_speed_sx_gb != 0)))
  {
    if(higher_torque_needed == FALSE)
    {
      /* almost full throttle to overcome inertia */
      pwm_dx = pwm_start;
      pwm_sx = pwm_start;
      higher_torque_needed = TRUE;
    }
    else
    {
      cur_pid_time = HAL_GetTick();
      if((cur_pid_time - prev_pid_time) < 10)
          return;
      prev_pid_time = cur_pid_time;
      pwm_dx = pwm_dx + pwm_delta;
      pwm_sx = pwm_sx + pwm_delta;

      /* clip pwm_l and pwm_r */
      if(pwm_sx < pwm_min)
        pwm_sx = pwm_min;
      else if(pwm_sx > pwm_max)
        pwm_sx = pwm_max;
      if(pwm_dx < pwm_min)
        pwm_dx = pwm_min;
      else if(pwm_dx > pwm_max)
        pwm_dx = pwm_max;
    }

    /* set engines pwm */
    if(ref_speed_dx_gb == 0)
        __HAL_TIM_SET_COMPARE(&HTIM_PWM_DX, MOTOR, (uint32_t)(0));
    else
        __HAL_TIM_SET_COMPARE(&HTIM_PWM_DX, MOTOR, (uint32_t)(pwm_dx));
    if(ref_speed_sx_gb == 0)
        __HAL_TIM_SET_COMPARE(&HTIM_PWM_SX, MOTOR, (uint32_t)(0));
    else
        __HAL_TIM_SET_COMPARE(&HTIM_PWM_SX, MOTOR, (uint32_t)(pwm_sx));
    /* are_motors_starting = TRUE; */
    return;
  }

  if(higher_torque_needed)
    higher_torque_needed = FALSE;

  cur_pid_time = HAL_GetTick();
  if((cur_pid_time-prev_pid_time)<10)
    return;
  prev_pid_time = cur_pid_time;

  /* get the ramp rate (between START_SPEED_RATE and 1) */
  if(is_ramp_enabled)
  {
    delta_time = HAL_GetTick() - start_pid_timer;
    rate = MAX(delta_time/TIME_TO_CRUISE, START_SPEED_RATE);
    rate = MIN(rate, 1.0f);
  }

  /* get the current speed */
  curr_speed_dx = get_speed(DX);
  curr_speed_sx = get_speed(SX);

  /* get the error speed */
  if(HAL_GetTick() - start_pid_timer > 100)
  {
    error_speed_dx = ref_speed_dx - curr_speed_dx;
    error_speed_sx = ref_speed_sx - curr_speed_sx;
  }
  else
  {
    error_speed_dx = 0.0f;
    error_speed_sx = 0.0f;
  }

  /* get delta pwm */
  delta_pwm_dx = (int32_t)reduce_speed_error_pid_dx(error_speed_dx);
  delta_pwm_sx = (int32_t)reduce_speed_error_pid_sx(error_speed_sx);

  /* check motor direction */
  if(IS_RIGHT_WHEEL_FRONT_DIRECTION())
  {
    pwm_dx = pwm_dx + delta_pwm_dx;
  }
  else
  {
    pwm_dx = pwm_dx - delta_pwm_dx;
  }

  if(IS_LEFT_WHEEL_FRONT_DIRECTION())
  {
    pwm_sx = pwm_sx + delta_pwm_sx;
  }
  else
  {
    pwm_sx = pwm_sx - delta_pwm_sx;
  }

  /* clip pwm_l and pwm_r */
  if(pwm_sx < pwm_min)
    pwm_sx = pwm_min;
  else if(pwm_sx > pwm_max)
    pwm_sx = pwm_max;
  if(pwm_dx < pwm_min)
    pwm_dx = pwm_min;
  else if(pwm_dx > pwm_max)
    pwm_dx = pwm_max;

  /* set engines pwm */
  if(ref_speed_dx_gb == 0)
    __HAL_TIM_SET_COMPARE(&HTIM_PWM_DX, MOTOR, (uint32_t)(0));
  else
    __HAL_TIM_SET_COMPARE(&HTIM_PWM_DX, MOTOR, (uint32_t)(pwm_dx));
  if(ref_speed_sx_gb == 0)
    __HAL_TIM_SET_COMPARE(&HTIM_PWM_SX, MOTOR, (uint32_t)(0));
  else
    __HAL_TIM_SET_COMPARE(&HTIM_PWM_SX, MOTOR, (uint32_t)(pwm_sx));
}

/**
  * @brief  Reset encoder speed value
  * @param  None
  * @retval None
  */
void reset_speed()
{
  my_encoder_instance_dx.speed = 0.0f;
  my_encoder_instance_sx.speed = 0.0f;
}

/**
  * @brief  Reset distance covered value
  * @param  None
  * @retval None
  */
void reset_distance()
{
  my_encoder_instance_dx.position = 0.0f;
  my_encoder_instance_sx.position = 0.0f;
  my_robot_movement.center_distance = 0.0f;
  my_robot_movement.angle = 0.0f;
}

/**
  * @brief  Reset ticks value
  * @param  None
  * @retval None
  */
void reset_ticks()
{
  my_encoder_instance_dx.ticks = 0;
  my_encoder_instance_sx.ticks = 0;
}

/**
  * @brief  Get the center of mass speed
  * @param  None
  * @retval Center of mass speed
  */
float get_com_speed()
{
  return (0.5 * get_speed(SX) + 0.5 * get_speed(DX));
}

/**
  * @brief  Get the covered distance of the center of mass
  * @param  None
  * @retval Covered distance of the center of mass
  */
float get_distance_center()
{
  return my_robot_movement.center_distance;
}

/**
  * @brief  Get the covered angle by the center of mass
  * @param  None
  * @retval Covered angle by the center of mass
  */
float get_angle_center()
{
  return my_robot_movement.angle;
}

/**
  * @brief  Initialize encoder struct
  * @param  None
  * @retval None
  */
void init_encoder()
{
  reset_speed();
  reset_distance();
}

/**
  * @brief  Initialize speed control
  * @param  None
  * @retval None
  */
void init_speed_control()
{
  curr_speed_dx = 0.0f;
  ref_speed_dx_gb = 0.0f;
  curr_speed_sx = 0.0f;
  ref_speed_sx_gb = 0.0f;
  i_dx_Temp = 0.0f;
  d_dx_Temp = 0.0f;
  i_sx_Temp = 0.0f;
  d_sx_Temp = 0.0f;

  d_alpha = D_ALPHA;
  do_speed_control = FALSE;
}

/**
  * @brief  Enable speed control
  * @param  ref_speed_dx: Reference speed for the right wheel
  * @param  ref_speed_sx: Reference speed for the left wheel
  * @retval None
  */
void enable_speed_control(float ref_speed_dx, float ref_speed_sx)
{
/*  float ref_speed_dx_comp, ref_speed_sx_comp; */

  reset_distance();
  reset_ticks();

  ref_speed_dx_gb = ref_speed_dx;
  ref_speed_sx_gb = ref_speed_sx;

/*  ref_speed_dx_comp = SIGN(ref_speed_dx_gb) * MAX(fabs(START_SPEED_RATE * ref_speed_dx), abs(MIN_REF_SPEED));
  ref_speed_sx_comp = SIGN(ref_speed_sx_gb) * MAX(fabs(START_SPEED_RATE * ref_speed_sx), abs(MIN_REF_SPEED)); */

  start_pid_timer = HAL_GetTick();
  do_speed_control = TRUE;
}

/**
  * @brief  Disable speed control
  * @param  None
  * @retval None
  */
void disable_speed_control()
{
  init_speed_control();
}

/**
  * @brief  Get the current position of the robot.
  * @param  x: Pointer to store the x-coordinate of the robot.
  * @param  y: Pointer to store the y-coordinate of the robot.
  * @param  theta: Pointer to store the orientation (theta) of the robot in degrees.
  * @retval None
  */
void get_position(float* x, float* y, float* theta){
  *x = my_robot_pos.x;
  *y = my_robot_pos.y;
  *theta = my_robot_pos.theta * RAD2DEG;
}

/**
  * @brief  Reset the position of the robot to the origin (0,0) and orientation to 0 degrees.
  * @param  None
  * @retval None
  */
void reset_position()
{
  my_robot_pos.x = 0.0f;
  my_robot_pos.y = 0.0f;
  my_robot_pos.theta = 0.0f;
}
