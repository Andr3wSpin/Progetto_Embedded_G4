/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : motion control.c
  * @brief          : This file provides functions for motor init and control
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
#include "motion_control.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */
/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define TH_ANGLE 1
/*TIMEOUT is in seconds */
#define TIMEOUT 5

#define SOFT_MOTION_INCREMENTAL_VALUE 5
#define GET_PWM_VAL(__HANDLE__, __CHANNEL__) \
(*(__IO uint32_t *)(&((__HANDLE__)->Instance->CCR1) + ((__CHANNEL__) >> 2)))

#define ABS(x) ((x)<0)?(-(x)):(x)
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* vars needing calibration */
int pwm_dx_offset=100, pwm_sx_offset=100; 			/* offset for motors calibration */
int pwm_targetspeed, pwm_dx_currentspeed, pwm_sx_currentspeed; 	/* used for soft start motion */
uint8_t prev_forward;
uint8_t prev_backward;
extern TIM_HandleTypeDef HTIM_PWM;

/* GLOBAL VARIABLES CONTROL TYPE */
uint8_t _ctrl_type          = 0;

uint32_t targetTime;
float targetDistance;
float targetAngle;
uint32_t timeoutTime;


uint8_t is_curr_command_angle = FALSE;

int32_t avg_yaw;
int32_t pwm_l = 0, pwm_r = 0;

extern I2C_HandleTypeDef hi2c1;

typedef struct _ramp_info {
	uint32_t enabled;
	uint32_t startTime_g;
	float cruiseSpeed_g;
	float timeToCruise_g;
	float currSpeed_g;
	float startSpeed_g;
} ramp_info;
ramp_info ramp = {0,0,0.0,0.0,0.0,0.0};
uint8_t compensate_yaw = FALSE;
extern uint8_t do_speed_control;
/* Private function prototypes -----------------------------------------------*/
int32_t motion_control(int32_t channel, int32_t value);
void set_pwm(int32_t pulse, int32_t channel);
void go_back_inf(uint8_t speedPerc);
void go_forward_inf(uint8_t speedPerc);
void go_rotate_inf(int16_t angle, uint8_t speedPerc);
void stop_motors(void);
int8_t ramp_reset(uint8_t use_ramp, float startSpeed, float cruiseSpeed, float timeToCruise);
int8_t get_avg_yaw();
void enable_yaw_compensation(uint8_t speed);
void disable_yaw_compensation();

/**
  * @brief  FSM motion control
  * @param  FSM_status: Current FSM status
  * @param  Rpi: Pointer to the message structure
  * @retval Next FSM status
  */
enum FSM_motorCtrl fsm_motion_control(enum FSM_motorCtrl FSM_status, message* Rpi)
{
  struct odometry *odo;

  if (do_speed_control)
    speed_control(Rpi->use_ramp);
    /* speed_control(0); */

  switch (FSM_status)
  {
    case FSM_INIT:
      FSM_status = FSM_IDLE; /* next status */
      /* To Add: re-initialization functions if needed */
      /* get_avg_yaw(); */
      disable_yaw_compensation();
      init_speed_control();
      break;

    case FSM_IDLE:
      FSM_status = FSM_IDLE; /* next status */
      switch (Rpi->command)
      {
        case stop_motors_Comm:
          FSM_status = FSM_STOP;
          prev_forward = FALSE;
          prev_backward = FALSE;
          break;
        case start_forward_Comm:
          FSM_status = FSM_FORWARD;
          prev_forward = TRUE;
          break;
        case start_forward_distance_Comm:
          FSM_status = FSM_FORWARD;
          prev_forward = TRUE;
          break;
        case start_forward_time_Comm:
          FSM_status = FSM_FORWARD;
          prev_forward = TRUE;
          break;
        /* case go_back_Comm: */
        case start_backward_Comm:
          FSM_status = FSM_BACKWARD;
          prev_backward = TRUE;
          break;
        case start_backward_distance_Comm:
          FSM_status = FSM_BACKWARD;
          prev_backward = TRUE;
          break;
        case start_backward_time_Comm:
          FSM_status = FSM_BACKWARD;
          prev_backward = TRUE;
          break;
        case angle_control_Comm:
          FSM_status = FSM_ANGLE;
          is_curr_command_angle = TRUE;
          break;
        case go_curve_Comm:
          FSM_status = FSM_GO_CURVE;
          break;
        case go_curve_rev_Comm:
          FSM_status = FSM_GO_CURVE_REV;
          break;
        /* case calibrate_motors_Comm: */
        case set_motor_calibration_Comm:
          FSM_status = FSM_CALIBRATE_MOTOR_SPEED;
          break;
        case joypad_mode_Comm:
          FSM_status = FSM_JOYPAD_MODE;
        default:
          /* no command */
          break;
      }
      break;

    case FSM_STOP:
      FSM_status = FSM_STOP;
      stop_motors();
      resetCommand(Rpi);
      ramp.enabled = FALSE;
      Rpi->use_ramp = FALSE;
      disable_speed_control();

      int32_t speed_sx, speed_dx;
      speed_sx = (int32_t)get_speed(SX);
      speed_dx = (int32_t)get_speed(DX);
      if ((speed_sx == 0) && (speed_dx == 0))
      {
        FSM_status = FSM_IDLE;
        init_speed_control();
        Rpi->position = get_distance_center();
        Rpi->theta = get_angle_center();
        set_pwm_value(DX, 0);
        set_pwm_value(SX, 0);
        TRACE_I(TF_MOTION, "distance: %.2f\n", (Rpi->position));
#if defined (__CC_ARM) || defined(__ARMCC_VERSION)
        TRACE_I(TF_MOTION, "angle: %d\n", (int32_t)(Rpi->theta));
#else
        TRACE_I(TF_MOTION, "angle: %ld\n", (int32_t)(Rpi->theta));
#endif /*__CC_ARM*/
        TRACE_I(TF_MOTION, "OK\n");

        /* check flags */
        if (TRUE == is_curr_command_angle)
        {
          is_curr_command_angle = FALSE;

          if (TRUE == prev_forward)
          {
            FSM_status = FSM_FORWARD;
          }
          if (TRUE == prev_backward)
          {
            FSM_status = FSM_BACKWARD;
          }
        }
        else
        {
          prev_forward = FALSE;
          prev_backward = FALSE;
        }
      }
      break;

    case FSM_FORWARD:
      FSM_status = FSM_IDLE; /* next status (infinite motion) */
      /* TRACE_I(TF_MOTION, "requested forward_inf\n"); */
      if (Rpi->use_ramp == 0)
      {
        ramp.enabled = 0; /* disable ramp */
        go_forward_inf((uint8_t)(1));
      }
      else
        ramp_reset(Rpi->use_ramp, 0, Rpi->linearSpeed * REAL_MAX_ENGINE * 499, 1000);
        /* ramp_reset(Rpi->use_ramp, 0, Rpi->linearSpeed * REAL_MAX_ENGINE * 655, 1000); */
      if (Rpi->distance != 0)
      {
        TRACE_I(TF_MOTION, "requested forward distance\n");
        targetDistance = Rpi->distance;
        enable_speed_control(Rpi->linearSpeed, Rpi->linearSpeed);
        FSM_status = FSM_CHECK_DISTANCE; /* next status */
      }
      else if (Rpi->time == 0) /* no time to be activated */
      {
        TRACE_I(TF_MOTION, "requested forward_inf\n");
        FSM_status = FSM_IDLE; /* next status (infinite motion) */
        enable_speed_control(Rpi->linearSpeed, Rpi->linearSpeed);
        TRACE_I(TF_MOTION, "OK\n");
      }
      else
      {
        TRACE_I(TF_MOTION, "requested forward time\n");
        targetTime = (Rpi->time * 1000)+ HAL_GetTick(); /* time in milliseconds*/
        FSM_status = FSM_CHECK_TIME; /* next status */
      }
      if (Rpi->ctrlType == SINGLE_MOTOR_CTRL)
        enable_speed_control(Rpi->linearSpeed, Rpi->linearSpeed);
      else
        enable_speed_control(Rpi->linearRSpeed, Rpi->linearLSpeed);
      resetCommand(Rpi); /* reset command */
      TRACE_I(TF_MOTION, "OK\n");
      break;

    case FSM_BACKWARD:
      if (Rpi->use_ramp == 0)
      {
        go_back_inf((uint8_t)(1));
        TRACE_I(TF_MOTION, "OK\n");
      }
      if (Rpi->distance != 0)
      {
        TRACE_I(TF_MOTION, "requested backward distance\n");
        targetDistance = Rpi->distance;
        FSM_status = FSM_CHECK_DISTANCE; /* next status */
      }
      else if (Rpi->time == 0) /* no time to be activated */
      {
        FSM_status = FSM_IDLE; /* next status (infinite motion) */
        TRACE_I(TF_MOTION, "requested backward_inf\n");
        TRACE_I(TF_MOTION, "OK\n");
      }
      else
      {
        TRACE_I(TF_MOTION, "requested backward time\n");
        targetTime = (Rpi->time *1000) + HAL_GetTick(); /* time in milliseconds*/
        FSM_status = FSM_CHECK_TIME; /* next status */
      }
      resetCommand(Rpi); /* reset command */
      /* disable_yaw_compensation(); */
      go_back_inf((uint8_t)(1));
      if (Rpi->ctrlType == SINGLE_MOTOR_CTRL)
        enable_speed_control(-Rpi->linearSpeed, -Rpi->linearSpeed);
      else
        enable_speed_control(-Rpi->linearRSpeed, -Rpi->linearLSpeed);
      break;

    case FSM_ANGLE:
      if (Rpi->ref_theta == 0)
      {
        TRACE_I(TF_MOTION, "angle control: return 0 (zero value angle rotation is forbidden...)\n");
        FSM_status = FSM_IDLE;
        resetCommand(Rpi); /* reset command */
        break;
      }

      if ((ABS(Rpi->ref_theta)) > 359)
      {
        FSM_status = FSM_IDLE; /* next status (infinite motion) */
        TRACE_I(TF_MOTION, "infinite rotation\n");
      }
      else
      {
        Rpi->use_ramp = 1;

        FSM_status = FSM_CHECK_ANGLE; /* next status */
        targetAngle = (float)Rpi->ref_theta;
      }
      /* ramp not yet available during rotation */
      ramp_reset(0, Rpi->angularSpeed * REAL_MAX_ENGINE * 499, Rpi->angularSpeed * REAL_MAX_ENGINE * 499, 1000);

      reset_odometry(); /* reset from zero */
      go_rotate_inf((int16_t)Rpi->ref_theta, (uint8_t)1);
      if (Rpi->ref_theta > 0)
      {
        enable_speed_control(-Rpi->angularSpeed, Rpi->angularSpeed);
      }
      else
      {
        enable_speed_control(Rpi->angularSpeed, -Rpi->angularSpeed);
      }
      resetCommand(Rpi); /* reset command */
      targetTime = TIMEOUT * 1000 + HAL_GetTick(); /* set the timeout value */
      /* TRACE_I(TF_MOTION, "OK\n"); */
      break;

    case FSM_CHECK_ANGLE:
      /* control new command */
      if ((Rpi->command) == stop_motors_Comm)
      {
        /* handle only stop message, if received */
        resetCommand(Rpi); /* reset command */
        FSM_status = FSM_STOP;
        break;
      }

      /* compare to the target and change status accordingly */
      odo = get_odometry();

      if ((targetAngle > 0) & (get_angle_center() >= targetAngle - TH_ANGLE))
      {
        FSM_status = FSM_STOP;
        TRACE_I(TF_MOTION, "status angle_control\n");
        break;
      }
      if ((targetAngle < 0) & (get_angle_center() <= targetAngle + TH_ANGLE))
      {
        FSM_status = FSM_STOP;
        TRACE_I(TF_MOTION, "status angle_control\n");
        break;
      }
      /* check for timeout */
      if (HAL_GetTick() >= targetTime) /* compare to the target and change status accordingly */
      {
        FSM_status = FSM_STOP; /* next status if target is reached */
        TRACE_I(TF_MOTION, "angle control timeout: return %d\n", (int)odo->yaw_angle);
        break;
      }
      /* check for crash */
      if (odo->crash_occurred)
      {
        FSM_status = FSM_STOP; /* next status if target is reached */
        TRACE_I(TF_MOTION, "angle control timeout: return %d\n", (int)odo->yaw_angle);
        break;
      }
      break;

    case FSM_GO_CURVE:
    {
      if (Rpi->ref_theta == 0)
      {
        TRACE_I(TF_MOTION, "go curve: return 0 (zero value angle rotation is forbidden...)\n");
        FSM_status = FSM_IDLE;
        resetCommand(Rpi); /* reset command */
        break;
      }

      if ((ABS(Rpi->ref_theta)) > 359)
      {
        FSM_status = FSM_IDLE; /* next status (infinite motion) */
        TRACE_I(TF_MOTION, "infinite rotation\n");
      }
      else
      {
        Rpi->use_ramp = 1;
        FSM_status = FSM_CHECK_ANGLE; /* next status */
        targetAngle = (float)Rpi->ref_theta;
      }

      /* ramp not yet available during rotation */
      ramp_reset(0, Rpi->angularSpeed * REAL_MAX_ENGINE * 499, Rpi->angularSpeed * REAL_MAX_ENGINE * 499, 1000); 

      reset_odometry(); /* reset from zero */
      /* go_rotate_inf(Rpi->angleCmd, (uint8_t)1); */
      go_forward_inf((uint8_t)(1));
      int16_t vi, vo;
      vi = Rpi->angularSpeed;
      vo = (int16_t)((((float)Rpi->curveRadius + INTER_AXIS_LEN) / (float)Rpi->curveRadius) * Rpi->angularSpeed);
      if (Rpi->ref_theta > 0)
      {
        enable_speed_control(vi, vo);
      }
      else
      {
        enable_speed_control(vo, vi);
      }
      resetCommand(Rpi); /* reset command */
      targetTime = TIMEOUT * 10000 + HAL_GetTick(); /* set the timeout value */
      /* TRACE_I(TF_MOTION, "OK\n"); */
      break;
      
    }

    case FSM_GO_CURVE_REV:
    {
      if (Rpi->ref_theta == 0)
      {
        TRACE_I(TF_MOTION, "go curve: return 0 (zero value angle rotation is forbidden...)\n");
        FSM_status = FSM_IDLE;
        resetCommand(Rpi); /* reset command */
        break;
      }
      if ((ABS(Rpi->ref_theta)) > 359)
      {
        FSM_status = FSM_IDLE; /* next status (infinite motion) */
        TRACE_I(TF_MOTION, "infinite rotation\n");
      }
      else
      {
        Rpi->use_ramp = 1;
        FSM_status = FSM_CHECK_ANGLE; /* next status */
        targetAngle = (float)Rpi->ref_theta;
      }
      /* ramp not yet available during rotation */
      ramp_reset(0, -Rpi->angularSpeed * REAL_MAX_ENGINE * 499, -Rpi->angularSpeed * REAL_MAX_ENGINE * 499, 1000); 

      reset_odometry(); /* reset from zero */
      /* go_rotate_inf(Rpi->angleCmd, (uint8_t)1); */
      go_back_inf((uint8_t)(1));
      int16_t vi, vo;
      vi = -Rpi->angularSpeed;
      vo = (int16_t)((((float)Rpi->curveRadius + INTER_AXIS_LEN) / (float)Rpi->curveRadius) * -Rpi->angularSpeed);
      if (-Rpi->ref_theta > 0)
      {
        enable_speed_control(vi, vo);
      }
      else
      {
        enable_speed_control(vo, vi);
      }
      resetCommand(Rpi); /* reset command */
      targetTime = TIMEOUT * 10000 + HAL_GetTick(); /* set the timeout value */
      /* TRACE_I(TF_MOTION, "OK\n"); */
      break;
    }
    case FSM_CHECK_TIME:
      /* control new command */
      if ((Rpi->command) == stop_motors_Comm)
      {
        /* handle only stop message, if received */
        resetCommand(Rpi); /* reset command */
        FSM_status = FSM_STOP;
        break;
      }

      if (HAL_GetTick() >= targetTime) /* compare to the target and change status accordingly */
      {
        FSM_status = FSM_STOP; /* next status if target is reached */
      }
      break;

    case FSM_CHECK_DISTANCE:
      /* control new command */
      if ((Rpi->command) == stop_motors_Comm)
      {
        /* handle only stop message, if received */
        resetCommand(Rpi); /* reset command */
        FSM_status = FSM_STOP;
        break;
      }
      if (fabs(get_distance_center()) >= targetDistance)
      {
        FSM_status = FSM_STOP; /* next status if target is reached */
      }
      break;

    case FSM_JOYPAD_MODE:
      if (Rpi->linearLSpeed == 0)
        motion_control(MOTOR_SX, 0);
      else if (Rpi->linearLSpeed > 0)
        motion_control(MOTOR_SX, 20000);
      else
        motion_control(MOTOR_SX, -20000);

      if (Rpi->linearRSpeed == 0)
        motion_control(MOTOR_DX, 0);
      else if (Rpi->linearRSpeed > 0)
        motion_control(MOTOR_DX, 20000);
      else
        motion_control(MOTOR_DX, -20000);

      FSM_status = FSM_IDLE; /* next status (infinite motion) */
      enable_speed_control(Rpi->linearRSpeed, Rpi->linearLSpeed);
      resetCommand(Rpi);
      TRACE_I(TF_MOTION, "OK\n");

      break;

    default:
      /* strange position... reinit */
      FSM_status = FSM_INIT;
      break; /* next status */
  }
  return FSM_status;
}

/**
  * @brief  Go backward infinitely
  * @param  speedPerc: Speed percentage
  * @retval None
  */
void go_back_inf(uint8_t speedPerc)
{
  uint16_t speedRegVal = 499 * speedPerc;
  motion_control(MOTOR_SX, (-speedRegVal * pwm_sx_offset) / 100);
  motion_control(MOTOR_DX, (-speedRegVal * pwm_dx_offset) / 100);
  return;
}

/**
  * @brief  Go forward infinitely
  * @param  speedPerc: Speed percentage
  * @retval None
  */
void go_forward_inf(uint8_t speedPerc)
{
  uint16_t speedRegVal = 499 * speedPerc;
  motion_control(MOTOR_DX, (speedRegVal * pwm_dx_offset) / 100);
  motion_control(MOTOR_SX, (speedRegVal * pwm_sx_offset) / 100);
  return;
}

/**
  * @brief  Rotate infinitely
  * @param  angle: Rotation angle
  * @param  speedPerc: Speed percentage
  * @retval None
  */
void go_rotate_inf(int16_t angle, uint8_t speedPerc)
{
  uint16_t speedRegVal = 499 * speedPerc;
  if (angle < 0) /* turn RIGHT */
  {
    motion_control(MOTOR_SX, (-speedRegVal * pwm_sx_offset) / 100);
    motion_control(MOTOR_DX, (speedRegVal * pwm_dx_offset) / 100);
  }
  else /* turn LEFT */
  {
    motion_control(MOTOR_SX, (speedRegVal * pwm_sx_offset) / 100);
    motion_control(MOTOR_DX, (-speedRegVal * pwm_dx_offset) / 100);
  }
  return;
}

/**
  * @brief  Enable motors
  * @param  None
  * @retval None
  */
void enable_motors(void)
{
  /* HAL_GPIO_WritePin(STBY_RESET_GPIO_Port, STBY_RESET_Pin, GPIO_PIN_SET); */ /* sys_rst high */
  HAL_GPIO_WritePin(PB11_PHASE_B_GPIO_Port, PB11_PHASE_B_Pin, GPIO_PIN_RESET); /* front direction, left wheel */
  HAL_GPIO_WritePin(PB10_PHASE_A_GPIO_Port, PB10_PHASE_A_Pin, GPIO_PIN_SET); /* front direction, right wheel */
  HAL_GPIO_WritePin(PD1_PWM_REF_GPIO_Port, PD1_PWM_REF_Pin, GPIO_PIN_SET); /* ref high = 100% Duty cycle */
  /* HAL_GPIO_WritePin(PA15_EN_FAULT_GPIO_Port, PA15_EN_FAULT_Pin, GPIO_PIN_SET); */ /* en high always */
  TIM1->CCR1 = 0; /* pwma */
  HAL_TIM_PWM_Start(&HTIM_PWM_DX, TIM_CHANNEL_1);
  TIM16->CCR1 = 0; /* pwmb */
  HAL_TIM_PWM_Start(&HTIM_PWM_SX, TIM_CHANNEL_1);
}

/**
  * @brief  Disable motors
  * @param  None
  * @retval None
  */
void disable_motors(void)
{
  HAL_GPIO_WritePin(STBY_RESET_GPIO_Port, STBY_RESET_Pin, GPIO_PIN_RESET); /* sys_rst high */
  HAL_GPIO_WritePin(PB11_PHASE_B_GPIO_Port, PB11_PHASE_B_Pin, GPIO_PIN_SET); /* dir2 */
  HAL_GPIO_WritePin(PB10_PHASE_A_GPIO_Port, PB10_PHASE_A_Pin, GPIO_PIN_SET); /* dir1 */
  HAL_GPIO_WritePin(PD1_PWM_REF_GPIO_Port, PD1_PWM_REF_Pin, GPIO_PIN_RESET); /* ref high = 100% Duty cycle */
  HAL_GPIO_WritePin(PA15_EN_FAULT_GPIO_Port, PA15_EN_FAULT_Pin, GPIO_PIN_RESET); /* en high always */
}

/**
  * @brief  Stop motors
  * @param  None
  * @retval None
  */
void stop_motors(void)
{
  motion_control(MOTOR_DX, 0);
  motion_control(MOTOR_SX, 0);
  return;
}

/**
  * @brief  Check motors: it performs a go forward (1 second), followed by a go back (1 second)
  * @param  None
  * @retval HAL status
  */
HAL_StatusTypeDef checkMotors(void)
{
  go_forward_inf(30);
  HAL_Delay(3000);
  stop_motors();

  return HAL_OK;
}

/**
  * @brief  Get the direction based on speed
  * @param  None
  * @retval 1 if speed is positive, -1 if speed is negative, 0 otherwise
  */
int8_t get_direction()
{
  int32_t speed;
  speed = (int32_t)get_com_speed();
  if (speed > 0)
    return 1;
  if (speed < 0)
    return -1;
  return 0;
}

/**
  * @brief  Control motor motion
  * @param  channel: MOTOR_SX or MOTOR_DX
  * @param  value: Must be in range [-65535, 65535]
  *                If >0 Go Forward
  *                If <0 Reverse
  * @retval 1 if successful, 0 otherwise
  */
int32_t motion_control(int32_t channel, int32_t value)
{
  /* set GPIO for direction based on the chosen channel */
  if (value == 0)
  {
    set_pwm(0, channel);
    return 1;
  }

  if (channel == MOTOR_DX)
  {
    if (value > 0)
    {
      HAL_GPIO_WritePin(PB10_PHASE_A_GPIO_Port, PB10_PHASE_A_Pin, GPIO_PIN_SET);
    }
    else
    {
      HAL_GPIO_WritePin(PB10_PHASE_A_GPIO_Port, PB10_PHASE_A_Pin, GPIO_PIN_RESET);
    }
  }
  else if (channel == MOTOR_SX)
  {
    if (value > 0)
    {
      HAL_GPIO_WritePin(PB11_PHASE_B_GPIO_Port, PB11_PHASE_B_Pin, GPIO_PIN_RESET);
    }
    else
    {
      HAL_GPIO_WritePin(PB11_PHASE_B_GPIO_Port, PB11_PHASE_B_Pin, GPIO_PIN_SET);
    }
  }
  else
  {
    /* log_info("Wrong parameter motion_control\n"); */
    return 0;
  }
  /* set PWM */
  set_pwm(abs(value), channel);
  return 1;
}

/**
  * @brief  Set PWM on timer 4
  * @param  pulse: Accepts values between 0 and 65535
  * @param  channel: TIM_CHANNEL_1 or TIM_CHANNEL_2
  * @retval None
  */
void set_pwm(int32_t pulse, int32_t channel)
{
  TIM_OC_InitTypeDef sConfigOC = {0};
  if (pulse > 49959 || pulse < 0)
  {
    return;
  }
  if (channel == MOTOR_SX)
  {
    HAL_TIM_PWM_Stop(&HTIM_PWM_SX, MOTOR);
  }
  else
  {
    HAL_TIM_PWM_Stop(&HTIM_PWM_DX, MOTOR);
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = pulse; /* change cyclic cycle */
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (channel == MOTOR_SX)
  {
    if (HAL_TIM_PWM_ConfigChannel(&HTIM_PWM_SX, &sConfigOC, MOTOR) != HAL_OK)
    {
      Error_Handler();
    }
    HAL_TIM_PWM_Start(&HTIM_PWM_SX, MOTOR);
  }
  else
  {
    if (HAL_TIM_PWM_ConfigChannel(&HTIM_PWM_DX, &sConfigOC, MOTOR) != HAL_OK)
    {
      Error_Handler();
    }
    HAL_TIM_PWM_Start(&HTIM_PWM_DX, MOTOR);
  }
}

/**
  * @brief  Reset cruise speed, must be called every time a new cruiseSpeed is set
  * @param  use_ramp: Enable or disable ramp
  * @param  startSpeed: Starting speed
  * @param  cruiseSpeed: Cruising speed
  * @param  timeToCruise: Time to reach cruising speed
  * @retval 0 if everything is ok, otherwise -1
  */
int8_t ramp_reset(uint8_t use_ramp, float startSpeed, float cruiseSpeed, float timeToCruise)
{
  int direction;
  ramp.enabled = use_ramp;
  if (!ramp.enabled)
    return 0;

  if (timeToCruise <= 0.0)
    return -1;

  if (startSpeed == 0)
  {
    direction = SIGN(cruiseSpeed);
    ramp.startSpeed_g = 1;
  }
  else
  {
    direction = SIGN(startSpeed);
    ramp.startSpeed_g = fabs(startSpeed);
  }

  ramp.startTime_g = HAL_GetTick();
  ramp.cruiseSpeed_g = fabs(cruiseSpeed);
  ramp.timeToCruise_g = timeToCruise;
  ramp.currSpeed_g = ramp.startSpeed_g;

  motion_control(MOTOR_DX, (int32_t)(direction * ramp.currSpeed_g));
  motion_control(MOTOR_SX, (int32_t)(direction * ramp.currSpeed_g));

  return 0;
}

/**
  * @brief  Get average yaw by reading num times from gyro. The robot should be completely still
  * @param  None
  * @retval 0 if successful, otherwise -1
  */
int8_t get_avg_yaw()
{
  uint16_t i;
  CUSTOM_MOTION_SENSOR_Axes_t angular_velocity;
  uint32_t Instance = 0;
  int32_t avg_yaw_temp = 0;
  const uint16_t num = 1000;

  HAL_Delay(500);

  for (i = 0; i < num; i++)
  {
    if (CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_GYRO, &angular_velocity))
    {
      return -1;
    }
    else
    {
      avg_yaw_temp += (int32_t)angular_velocity.z;
      HAL_Delay(5);
    }
  }

  avg_yaw_temp /= num;
  avg_yaw = avg_yaw_temp;
  /* TRACE_I(TF_MOTION, "avgyaw = %d \r\n", avg_yaw); */
  return 0;
}

/**
  * @brief  Adjust PWM to reduce yaw using PID controller
  * @param  err_value: Error value
  * @retval Delta PWM value
  */
float reduce_yaw_pid(float err_value)
{
  /* constants for PID */
  const float Kp = 0.0005;
  const float Ki = 0.02;
  const float Kd = 0.0001;
  const float iMax = 100.0;
  const float iMin = -100.0;

  static float i_Temp = 0.0;
  static float d_Temp = 0.0;

  float P_Term, I_Term, D_Term, delta_pwm;

  /* Proportional Term calculation */
  P_Term = Kp * err_value;

  /* Integral Term calculation */
  i_Temp += err_value;
  if (i_Temp > iMax)
    i_Temp = iMax;
  else if (i_Temp < iMin)
    i_Temp = iMin;

  I_Term = Ki * i_Temp;

  /* Derivative Term calculation */
  D_Term = Kd * (d_Temp - err_value);
  d_Temp = err_value;

  /* delta_pwm calculation */
  delta_pwm = P_Term + I_Term + D_Term;

  return delta_pwm;
}

/**
  * @brief  Read yaw and compensate its drift
  * @param  yaw: Pointer to store yaw value
  * @param  avg_yaw: Average yaw value
  * @retval 0 if successful, otherwise -1
  */
int8_t read_yaw(int32_t* yaw, int32_t avg_yaw)
{
  CUSTOM_MOTION_SENSOR_Axes_t angular_velocity;
  uint32_t Instance = 0;

  if (CUSTOM_MOTION_SENSOR_GetAxes(Instance, MOTION_GYRO, &angular_velocity))
  {
    return -1;
  }
  else
  {
    *yaw = (int32_t)(angular_velocity.z - avg_yaw);
    return 0;
  }
}

/**
  * @brief  Enable yaw compensation
  * @param  speed: Speed value
  * @retval None
  */
void enable_yaw_compensation(uint8_t speed)
{
  compensate_yaw = TRUE;
  pwm_l = (int32_t)(speed * REAL_MAX_ENGINE * 499);
  pwm_r = (int32_t)(speed * REAL_MAX_ENGINE * 499);
}

/**
  * @brief  Disable yaw compensation
  * @param  None
  * @retval None
  */
void disable_yaw_compensation()
{
  compensate_yaw = FALSE;
  pwm_l = 0;
  pwm_r = 0;
}
