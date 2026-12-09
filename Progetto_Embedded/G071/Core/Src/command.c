/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : command.c
  * @brief          : Handles all the messages received from UART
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

#include <command.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

extern uint8_t prev_forward;
extern uint8_t prev_backward;
uint8_t ibc_motor_OK[] = "ibc_motor_OK";

/**
  * @brief  Execute command based on the message received
  * @param  Rpi: Pointer to the message structure
  * @retval None
  */
void executeCommand(message* Rpi)
{
  int32_t retVal;
  int16_t acc_x, acc_y, acc_z, gyro_x, gyro_y, gyro_z;
  float center_distance = 0;
  float center_angle = 0;
  uint8_t floatstr[20];
  float x, y, theta;
  HAL_StatusTypeDef status;

  switch (Rpi->command)
  {
    case get_fw_version_Comm:
      /* send command received string */
      TRACE_I(TF_COMMAND,"%s\n", FW_VER);
      TRACE_I(TF_COMMAND,"OK\r\n");
      break;

    case get_sensor_status_Comm:
      if(checkSensors() == BSP_ERROR_NONE)
      {
        /* send command received string */
        TRACE_I(TF_COMMAND,"OK\n");
      }
      else
      {
        /* send command received string */
        TRACE_I(TF_COMMAND,"KO: FAULT STATE IMU BOARD, trying to reset..\n");
        NVIC_SystemReset();
      }
      break;

    case get_mvmt_status_Comm:
      if (Rpi->state == 0)
      {
        TRACE_I(TF_COMMAND,"OK\n");
      }
      else if (Rpi->state == -1)
      {
        TRACE_I(TF_COMMAND,"COLLISION\n");
      }
      else
      {
        TRACE_I(TF_COMMAND,"KO: %d\n", (int)Rpi->state);
      }
      break;

    case get_calibration_Comm:
      getCalibrateAccelero(&acc_x, &acc_y, &acc_z);
      getCalibrateGyro(&gyro_x, &gyro_y, &gyro_z);
      TRACE_I(TF_COMMAND,"%d,%d,%d,%d,%d,%d\n", acc_x, acc_y, acc_z, gyro_x, gyro_y, gyro_z);
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case set_calibration_Comm:
      /* Start calibration */
      retVal = setCalibrateSensors();
      if(retVal == HAL_OK)
      {
        TRACE_I(TF_COMMAND,"OK\n");
      }
      else
      {
        TRACE_I(TF_COMMAND,"KO: Unreachable sensor!!\n");
      }
      break;

    case checkMotors_Comm:
      /* Start the test */
      retVal = checkMotors();
      if(retVal == BSP_ERROR_NONE)
      {
        TRACE_I(TF_COMMAND,"OK\n");
      }
      else
      {
        TRACE_I(TF_COMMAND,"KO: Motor Failure!!\n");
      }
      break;

    case set_ctrl_type_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case angle_control_Comm:
      /* send command received string */
      break;

    case go_curve_Comm:
      break;

    case go_curve_rev_Comm:
      break;

    case start_forward_Comm:
      /* Set direction */
      break;

    case start_forward_distance_Comm:
      break;

    case start_forward_time_Comm:
      break;

    case start_backward_Comm:
      break;

    case start_backward_distance_Comm:
      break;

    case start_backward_time_Comm:
      break;

    case joypad_mode_Comm:
      break;

    case stop_motors_Comm:
      break;

    case set_linear_speed_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case set_linear_R_speed_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case set_linear_L_speed_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case set_angular_speed_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case set_curve_radius_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case get_linear_speed_Comm:
      TRACE_I(TF_COMMAND,"%d\n", (int)get_com_speed());
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case get_linear_R_speed_Comm:
      TRACE_I(TF_COMMAND,"%d\n", (int) get_speed(DX));
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case get_linear_L_speed_Comm:
      TRACE_I(TF_COMMAND,"%d\n", (int) get_speed(SX));
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case get_angular_speed_Comm:
      TRACE_I(TF_COMMAND,"%d\n", (int) get_angular_speed());
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case get_direction_Comm:
      TRACE_I(TF_COMMAND,"%d\n", get_direction());
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case get_movement_Comm:
      if (Rpi->state != 0)
      {
        TRACE_I(TF_COMMAND,"KO: COLLISION\n");
        break;
      }
      TRACE_I(TF_COMMAND,"%d\n", (int)(Rpi->position));
      TRACE_I(TF_COMMAND,"%d\n", (int)(Rpi->theta));
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case clear_odometry_Comm:
      reset_distance();
      Rpi->state    = 0;
      Rpi->position = 0;
      Rpi->theta    = 0;
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case clear_position_Comm:
      reset_distance();
      Rpi->position = 0;
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case clear_theta_Comm:
      reset_distance();
      Rpi->theta    = 0;
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case clear_speed_Comm:
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case start_write_sd_Comm:
      TRACE_I(TF_COMMAND,"Start write sd\n");
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case stop_write_sd_Comm:
      TRACE_I(TF_COMMAND,"Stop write sd\n");
      TRACE_I(TF_COMMAND,"OK\n");
      break;

    case start_write_uart:
      Rpi->write_uart = 1;
      TRACE_I(TF_COMMAND,"Start write uart\n");
      TRACE_I(TF_COMMAND,"timestamp, accX, accY, accZ, gyrX, gyrY, gyrZ, magX, magY, magZ\n");
      break;

    case stop_write_uart:
      Rpi->write_uart = 0;
      TRACE_I(TF_COMMAND,"Stop write uart\n");
      break;

    case ibc_test_Comm:
      TRACE_I(TF_COMMAND,"ibc_motor_OK \n\r");
      HAL_UART_Transmit(&huart1, ibc_motor_OK, sizeof(ibc_motor_OK), 1000);
      TRACE_I(TF_COMMAND,"OK\r\n");
      break;

    case get_distance_Comm:
      center_distance = get_distance_center();
      snprintf((char *)floatstr, sizeof(floatstr), "%2f",center_distance);
      HAL_UART_Transmit(&huart1, floatstr, sizeof(floatstr), 1000);
      printf("%s \n\r",floatstr);
      break;

    case get_angle_Comm:
      center_angle = get_angle_center();
      snprintf((char *)floatstr, sizeof(floatstr), "%2f",center_angle);
      HAL_UART_Transmit(&huart1, floatstr, sizeof(floatstr), 1000);
      printf("%s \n\r",floatstr);
      break;

    case get_position_Comm:
      get_position(&x, &y, &theta);
      snprintf((char *)floatstr, sizeof(floatstr), "%.2f,%.2f,%.2f", x, y, theta);
      status = HAL_UART_Transmit(&huart1, floatstr, sizeof(floatstr), 1000);
      if (status == HAL_OK)
      {
      printf("%s \n\r",floatstr);
      printf("OK\n");
      }
      break;

    case reset_position_Comm:
      reset_position();
      printf("reset_position: done\n");
      printf("OK\n");
      break;

    default:
      TRACE_I(TF_COMMAND,"KO: unknown command\n\r");
      break;
  }
}

