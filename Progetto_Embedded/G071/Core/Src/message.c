/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : message.c
  * @brief          :  This file provides functions for Message handling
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

#include "message.h"
#include "trace.h"

/**
  * @brief  Reset the command structure (old version)
  * @param  Odroid: Pointer to the message6 structure
  * @retval None
  */
void resetCommand__OLD(message6* Odroid)
{
  Odroid->command = no_Comm;
  Odroid->angle = 0;
  Odroid->typealgo = 0;
  Odroid->flagpresence = 0;
  Odroid->time = 0;
  Odroid->distance = 0;
  Odroid->left = 0;
  Odroid->right = 0;
}

/**
  * @brief  Reset the command structure
  * @param  Rpi: Pointer to the message structure
  * @retval None
  */
void resetCommand(message* Rpi)
{
  Rpi->command = no_Comm;
  Rpi->ref_theta = 0;
  Rpi->time = 0;
  Rpi->distance = 0;
}

/**
  * @brief  Check if info string is included in buffer string
  * @param  buffer: Buffer string
  * @param  needle: Info string to search for
  * @param  out: Output buffer to store remaining text
  * @param  startChar: Start character
  * @param  stopChar: Stop character
  * @retval 1 if found, 0 otherwise
  */
int8_t checkString(char* buffer, char* needle, char* out, char startChar, char stopChar)
{
  size_t len = strlen(buffer);
  /* look for info string in buffer string */
  char* temp = strstr(buffer, needle);

  /* clear out content */
  if (temp == NULL)
  {
    memset(out, 0, MAX_UART_MSG * sizeof(out[0]));
    return 0;
  }
  char buffertemp[MAX_UART_MSG];
  int16_t i = 0;
  while (temp[i] != startChar && i < len)
    i++;
  int16_t t = 0;
  while (temp[i] != stopChar && i < len)
  {
    i++;
    buffertemp[t] = temp[i];
    t++;
  }
  buffertemp[t - 1] = '\n';
  for (i = 0; i < t; i++)
  {
    out[i] = buffertemp[i];
  }
  return 1;
}

/**
  * @brief  Find integer value in buffer
  * @param  buffer: Buffer string
  * @param  info: Info string to search for
  * @retval Found integer value, or -9999 if not found
  */
int findInt(char* buffer, char* info)
{
  size_t len = strlen(buffer);
  char* temp = strstr(buffer, info);
  if (temp == 0)
    return -9999;

  char buffertemp[MAX_UART_MSG];
  int16_t value = 0;
  int i = 0;
  while (temp[i] != ':' && i < len)
    i++;
  int t = 0;
  while (temp[i] != ',' && i < len)
  {
    i++;
    buffertemp[t] = temp[i];
    t++;
  }
  value = atoi(buffertemp);

  return value;
}

/**
  * @brief  Command Parsing the end of the message from UART
  * @param  buff: Buffer to store parsed data
  * @param  size_to_ignore: Number of characters to ignore
  * @param  inDataBuff: Input data buffer
  * @retval None
  */
void parseEnd(char* buff, int size_to_ignore, char* inDataBuff)
{
  memset(buff, 0, MAX_UART_MSG);
  int32_t dataBuffLength = strlen(inDataBuff);

  for (uint8_t numIdx = size_to_ignore; numIdx < dataBuffLength; numIdx++)
  {
    buff[numIdx - size_to_ignore] = inDataBuff[numIdx];
  }
}

/**
  * @brief  Find character index in a char array
  * @param  array: Char array
  * @param  character: Character to find
  * @retval Index of the found character, or -1 if not found
  */
int32_t findIndex(char array[], char character)
{
  for (int32_t i = 0; i < strlen(array); i++)
  {
    if (array[i] == character)
    {
      return i; /* Returns the index of the found character */
    }
  }
  return -1; /* Returns -1 if the character is not found */
}

/**
  * @brief  Command Parsing from UART
  * @param  Rpi: Pointer to the message structure
  * @param  inDataBuff: Input data buffer
  * @retval 1 if a new command is found, 0 otherwise
  */
int8_t parseUart(message* Rpi, char* inDataBuff)
{
  int32_t tmp, char_index;
  char buff[MAX_UART_MSG];
  char* startptr;

  Rpi->command = no_Comm;

  if (strcmp(inDataBuff, "get_fw_version") == 0)
  {
    Rpi->command = get_fw_version_Comm;
  }
  else if (strcmp(inDataBuff, "get_sensor_status") == 0)
  {
    Rpi->command = get_sensor_status_Comm;
  }
  else if (strcmp(inDataBuff, "get_mvmt_status") == 0)
  {
    Rpi->command = get_mvmt_status_Comm;
  }
  else if (strcmp(inDataBuff, "get_calibration") == 0)
  {
    Rpi->command = get_calibration_Comm;
  }
  else if (strcmp(inDataBuff, "set_calibration") == 0)
  {
    Rpi->command = set_calibration_Comm;
  }
  else if (strcmp(inDataBuff, "check_motors") == 0)
  {
    Rpi->command = checkMotors_Comm;
  }
  else if (strncmp(inDataBuff, "set_ctrl_type", strlen("set_ctrl_type")) == 0)
  {
    Rpi->command = set_ctrl_type_Comm;
    /* Get angle */
    parseEnd(buff, strlen("set_ctrl_type"), inDataBuff);
    Rpi->ctrlType = atoi(buff);
  }
  else if (strncmp(inDataBuff, "angle_control", strlen("angle_control")) == 0)
  {
    Rpi->command = angle_control_Comm;
    /* Get angle */
    parseEnd(buff, strlen("angle_control"), inDataBuff);
    Rpi->ref_theta = fmodf(atof(buff), 360);
  }
  else if (strncmp(inDataBuff, "go_curve", strlen("go_curve")) == 0)
  {
    Rpi->command = go_curve_Comm;
    /* Get angle */
    parseEnd(buff, strlen("go_curve"), inDataBuff);
    Rpi->ref_theta = fmodf(atof(buff), 360);
  }
  
  else if (strncmp(inDataBuff, "go_rcurve_rev", strlen("go_rcurve_rev")) == 0)
  {
    Rpi->command = go_curve_rev_Comm;
    /*Get angle */
    parseEnd(buff, strlen("go_rcurve_rev"), inDataBuff);
    Rpi->ref_theta = fmodf(atof(buff), 360);
  }
  else if (strncmp(inDataBuff, "set_curve_radius", strlen("set_curve_radius")) == 0)
  {
    Rpi->command = set_curve_radius_Comm;
    /* Get speed */
    parseEnd(buff, strlen("set_curve_radius"), inDataBuff);
    Rpi->curveRadius = atoi(buff);
  }
  else if (strcmp(inDataBuff, "start_forward") == 0)
  {
    Rpi->command = start_forward_Comm;
  }
  else if (strncmp(inDataBuff, "start_forward_distance", strlen("start_forward_distance")) == 0)
  {
    Rpi->command = start_forward_distance_Comm;
    /* Get distance */
    parseEnd(buff, strlen("start_forward_distance"), inDataBuff);
    Rpi->distance = atoi(buff);
  }
  else if (strncmp(inDataBuff, "start_forward_time", strlen("start_forward_time")) == 0)
  {
    Rpi->command = start_forward_time_Comm;
    /* Get time */
    parseEnd(buff, strlen("start_forward_time"), inDataBuff);
    Rpi->time = atoi(buff);
  }
  else if (strcmp(inDataBuff, "start_backward") == 0)
  {
    Rpi->command = start_backward_Comm;
  }
  else if (strncmp(inDataBuff, "start_backward_distance", strlen("start_backward_distance")) == 0)
  {
    Rpi->command = start_backward_distance_Comm;
    /* Get distance */
    parseEnd(buff, strlen("start_backward_distance"), inDataBuff);
    Rpi->distance = atoi(buff);
  }
  else if (strncmp(inDataBuff, "start_backward_time", strlen("start_backward_time")) == 0)
  {
    Rpi->command = start_backward_time_Comm;
    /* Get time */
    parseEnd(buff, strlen("start_backward_time"), inDataBuff);
    Rpi->time = atoi(buff);
  }
  else if (strncmp(inDataBuff, "joypad_mode", strlen("joypad_mode")) == 0)
  {
    Rpi->command = joypad_mode_Comm;
    /* Get time */
    parseEnd(buff, strlen("joypad_mode"), inDataBuff);
    /* Rpi->linearLSpeed = strtol(buff, NULL, 10); */
    Rpi->linearLSpeed = atoi(buff);
    char_index = findIndex(buff, ',');
    startptr = buff + char_index + 1;
    if (char_index != -1)
    {
      /* parseEnd(buff, char_index, inDataBuff); */
      /* Rpi->linearRSpeed = strtol(startptr, NULL, 10); */
      Rpi->linearRSpeed = atoi(startptr);
    }
    else
    {
      Rpi->linearLSpeed = 0;
      Rpi->linearRSpeed = 0;
    }
  }
  else if (strcmp(inDataBuff, "stop_motors") == 0)
  {
    Rpi->command = stop_motors_Comm;
  }
  else if (strncmp(inDataBuff, "set_linear_speed", strlen("set_linear_speed")) == 0)
  {
    Rpi->command = set_linear_speed_Comm;
    /* Get speed */
    parseEnd(buff, strlen("set_linear_speed"), inDataBuff);
    Rpi->linearSpeed = atoi(buff); /* cm/s */

    /* comment the following two lines if you want the robot to reach speed higher than 15 */
    if (Rpi->linearSpeed > 15)
    {
    Rpi->linearSpeed = 15;
    }
  }
  else if (strncmp(inDataBuff, "set_linear_R_speed", strlen("set_linear_R_speed")) == 0)
  {
    Rpi->command = set_linear_R_speed_Comm;
    /* Get speed */
    parseEnd(buff, strlen("set_linear_R_speed"), inDataBuff);
    Rpi->linearRSpeed = atoi(buff); /* cm/s */
  }
  else if (strncmp(inDataBuff, "set_linear_L_speed", strlen("set_linear_L_speed")) == 0)
  {
    Rpi->command = set_linear_L_speed_Comm;
    /* Get speed */
    parseEnd(buff, strlen("set_linear_L_speed"), inDataBuff);
    Rpi->linearLSpeed = atoi(buff); /* cm/s */
  }
  else if (strncmp(inDataBuff, "set_angular_speed", strlen("set_angular_speed")) == 0)
  {
    Rpi->command = set_angular_speed_Comm;
    /* Get speed */
    parseEnd(buff, strlen("set_angular_speed"), inDataBuff);
    tmp = atoi(buff);

    /* Check speed */
    if ((tmp >= 1) && (tmp <= 100))
    {
      Rpi->angularSpeed = tmp;
    }
  }
  else if (strcmp(inDataBuff, "get_linear_speed") == 0)
  {
    Rpi->command = get_linear_speed_Comm;
  }
  else if (strcmp(inDataBuff, "get_linear_R_speed") == 0)
  {
    Rpi->command = get_linear_R_speed_Comm;
  }
  else if (strcmp(inDataBuff, "get_linear_L_speed") == 0)
  {
    Rpi->command = get_linear_L_speed_Comm;
  }
  else if (strcmp(inDataBuff, "get_angular_speed") == 0)
  {
    Rpi->command = get_angular_speed_Comm;
  }
  else if (strncmp(inDataBuff, "set_motor_offset", strlen("set_motor_offset")) == 0)
  {
    Rpi->command = set_motor_offset_Comm;
    /* Get speed */
    parseEnd(buff, strlen("set_motor_offset"), inDataBuff);
    Rpi->motor_offset = atof(buff);
  }
  else if (strcmp(inDataBuff, "get_direction") == 0)
  {
    Rpi->command = get_direction_Comm;
  }
  else if (strcmp(inDataBuff, "get_movement") == 0)
  {
    Rpi->command = get_movement_Comm;
  }
  else if (strcmp(inDataBuff, "clear_odometry") == 0)
  {
    Rpi->command = clear_odometry_Comm;
  }
  else if (strcmp(inDataBuff, "clear_position") == 0)
  {
    Rpi->command = clear_position_Comm;
  }
  else if (strcmp(inDataBuff, "clear_theta") == 0)
  {
    Rpi->command = clear_theta_Comm;
  }
  else if (strcmp(inDataBuff, "clear_speed") == 0)
  {
    Rpi->command = clear_speed_Comm;
  }
  else if (strcmp(inDataBuff, "start_write_sd") == 0)
  {
    Rpi->command = start_write_sd_Comm;
  }
  else if (strcmp(inDataBuff, "stop_write_sd") == 0)
  {
    Rpi->command = stop_write_sd_Comm;
  }
  else if (strcmp(inDataBuff, "start_write_uart") == 0)
  {
    Rpi->command = start_write_uart;
  }
  else if (strcmp(inDataBuff, "stop_write_uart") == 0)
  {
    Rpi->command = stop_write_uart;
  }
  else if ((strcmp(inDataBuff, "ibc_test_main") == 0))
  {
    Rpi->command = ibc_test_Comm;
  }
  else if ((strcmp(inDataBuff, "get_distance") == 0))
  {
    Rpi->command = get_distance_Comm;
  }
  else if ((strcmp(inDataBuff, "get_angle") == 0))
  {
    Rpi->command = get_angle_Comm;
  }
  else if (strcmp(inDataBuff, "get_position") == 0)
  {
    Rpi->command  = get_position_Comm;
  }
  else if (strcmp(inDataBuff, "reset_position") == 0)
  {
    Rpi->command  = reset_position_Comm;
  }
  else
  {
    Rpi->command = wrong_Comm;
    TRACE_I(TF_MSG, "KO: FAULT WRONG COMMAND: %s \r\n", inDataBuff);
    return 0;
  }

  return 1;
}
