/**
******************************************************************************
* @file    mtr_ctrl.c
* @author  SRA Application Team
* @brief   This file provides code for the motor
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

/* Includes ------------------------------------------------------------------*/
#include "main_brd_config.h"

/** @addtogroup Application
* @{
*/

/** @defgroup User
* @brief
* @{
*/

/* Global variables ----------------------------------------------------------*/
extern UART_HandleTypeDef huart4;
extern uint8_t RxData[MAX_UART_MSG];
extern ROBO_ModeTypeDef ROBO_Mode;

/* Private typedef -----------------------------------------------------------*/
/*Array to store all motor command data --------------------------------------*/
const Command commands[] = {
  {MTR_CMD_START,              "start_forward",             sizeof("start_forward")             - 1},
  {MTR_CMD_START_DISTANCE,     "start_forward_distance100", sizeof("start_forward_distance100") - 1},
  {MTR_CMD_BACKWARD,           "start_backward",            sizeof("start_backward")            - 1},
  {MTR_CMD_STOP,               "stop_motors",               sizeof("stop_motors")               - 1},
  {MTR_CMD_SET_LINEAR_SPEED,   "set_linear_speed",          sizeof("set_linear_speed   ")       - 1},
  {MTR_CMD_ANGLE_CONTROL,      "angle_control",             sizeof("angle_control   ")          - 1},
  /*in app V1.1 onwards, angle sent in int8 format, MTR_CMD_ANGLE_CTRL_NEG_V1 used for V1.0 command handling*/
  {MTR_CMD_ANGLE_CTRL_NEG_V1,  "angle_control-",            sizeof("angle_control-   ")         - 1},
  {MTR_CMD_ANGLE_CONTROL_NEG,  "angle_control",             sizeof("angle_control-   ")         - 1},
  /*MTR_CMD_ANGLE_CONTROL_LEFT and MTR_CMD_ANGLE_CONTROL_RIGHT provides fixed angle 90, can be calibrated */
  {MTR_CMD_ANGLE_CONTROL_LEFT, "angle_control-90",          sizeof("angle_control-90")          - 1},
  {MTR_CMD_ANGLE_CONTROL_RIGHT,"angle_control90",           sizeof("angle_control90")           - 1},
  {MTR_CMD_GO_CURVE,           "go_curve",                  sizeof("go_curve   ")               - 1},
  {MTR_CMD_GO_CURVE_REV,       "go_rcurve_rev",             sizeof("go_rcurve_rev    ")         - 1},
  {MTR_CMD_GO_CURVE_LEFT,      "go_curve-90",               sizeof("go_curve-90")               - 1},
  {MTR_CMD_GO_CURVE_RIGHT,     "go_curve90",                sizeof("go_curve90")                - 1},
  {MTR_CMD_GET_POSITION,       "get_position",              sizeof("get_position")              - 1},
  {MTR_CMD_RESET_POSITION,     "reset_position",            sizeof("reset_position")            - 1},
  /*Add more commands here as needed*/
};
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
#define MTR_BRD_ADDR            0x02 << 1
#define STRING_SIZE             25U
#define UART_TIMEOUT            1500
/* Private variables ---------------------------------------------------------*/
uint8_t Motor_Brd_addr = MTR_BRD_ADDR;
/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Function for handling commands received from motor board
* @param  None
* @retval None
*/
void MTR_CTRL_GetCommand(void)
{
  /*Implementation here*/
}

/*
* @brief Function for handling commands sent to motor board
* @param command: Command to be sent to the motor board
* @retval None
*/
void MTR_CTRL_CommandHdlr(CommandType command)
{
  for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); ++i)
  {
    if (commands[i].type == command)
    {
      switch (command)
      {
      case MTR_CMD_START:
        TRACE_I(TF_MTR_CTRL,"Motors started\r\n");
        break;
      case MTR_CMD_START_DISTANCE:
        TRACE_I(TF_MTR_CTRL,"Motors Started with Distance\r\n");
        break;
      case MTR_CMD_BACKWARD:
        TRACE_I(TF_MTR_CTRL,"Motors Backward Started\r\n");
        break;
      case MTR_CMD_STOP:
        TRACE_I(TF_MTR_CTRL,"Motors Stopped\r\n");
        break;
      case MTR_CMD_SET_LINEAR_SPEED:
        TRACE_I(TF_MTR_CTRL,"Linear Speed Control\r\n");
        break;
      case MTR_CMD_ANGLE_CONTROL:
        TRACE_I(TF_MTR_CTRL,"Turn Motors with Angle Control\r\n");
        break;
      case MTR_CMD_ANGLE_CTRL_NEG_V1:
        TRACE_I(TF_MTR_CTRL,"Turn Motors left with Angle Control\r\n");
        break;
      case MTR_CMD_ANGLE_CONTROL_NEG:
        TRACE_I(TF_MTR_CTRL,"Turn Motors left with Angle Control\r\n");
        break;
      case MTR_CMD_ANGLE_CONTROL_LEFT:
        TRACE_I(TF_MTR_CTRL,"Motors Left turn by 90 deg\r\n");
        break;
      case MTR_CMD_ANGLE_CONTROL_RIGHT:
        TRACE_I(TF_MTR_CTRL,"Motors Right turn by 90 deg\r\n");
        break;
      case MTR_CMD_GO_CURVE:
        TRACE_I(TF_MTR_CTRL,"Motors Curve\r\n");
        break;
      case MTR_CMD_GO_CURVE_REV:
        TRACE_I(TF_MTR_CTRL,"Motors Curve Reverse\r\n");
        break;
      case MTR_CMD_GO_CURVE_LEFT:
        TRACE_I(TF_MTR_CTRL,"Motors Curve left by 90 deg\r\n");
        break;
      case MTR_CMD_GO_CURVE_RIGHT:
        TRACE_I(TF_MTR_CTRL,"Motors Curve right by 90 deg\r\n");
        break;
      case MTR_CMD_GET_POSITION:
        TRACE_I(TF_MTR_CTRL,"Get Kit Position Coordinates\r\n");
        break;
      case MTR_CMD_RESET_POSITION:
        TRACE_I(TF_MTR_CTRL,"Reset Kit Position Coordinates\r\n");
        break;
      case MTR_CMD_OTHER:
        /*Handle other commands*/
        break;

      default:
        TRACE_I(TF_GENERIC,"Unknown Command\r\n");
        return;
      }
      MTR_CTRL_SendCommand_UART(commands[i].data, commands[i].size);
      return;
    }
  }
  TRACE_I(TF_GENERIC,"Command not found\r\n");
}

/**
* @brief  Convert percentage to angle
* @param  percent: Percentage value to convert
* @retval Converted angle or error value
*/
int16_t percentToAngle(int8_t percent)
{
  if (percent < -100 || percent > 100) {
    printf("Error: Percent value must be between -100 and 100.\n");
    return -1;                                  /* Return an error value*/
  }
  else
  {
    return (percent * 180) / 100;               /* Return converted value*/
  }
}
/**
* @brief  Parse Robot Movement data received from command
* @param  cmd: Pointer to the command data
* @param  cmd_length: Length of the command data
* @retval None
*/
void MTR_CTRL_DataParsing(uint8_t* cmd, uint32_t cmd_length)
{
  CommandType cmd_type     = (CommandType)cmd [NUMBER_0];   /*Command Type: Navigation Mode: 0x21, Simple Movement: 0x25*/
  uint8_t cmd_value        = cmd[NUMBER_2];                 /*Command for robot control*/
  uint8_t cmd_armed_status = cmd[NUMBER_3];                 /*Armed: 0x01, Disarmed: 0x00*/
  uint8_t cmd_speed        = cmd[NUMBER_3];                 /*Speed*/
  uint8_t cmd_angle        = cmd[NUMBER_4];                 /*angle received */
  char cmd_str[STRING_SIZE];

  if (cmd_type == CMD_SET_NAVIGATION_MODE)
  {
    /* Parsing the received commands for the movement */
    switch (cmd_value)
    {
    case 0:
      ROBO_Mode = ROBO_IDLE;
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
      break;
    case 1:
      ROBO_Mode = ROBO_DRIVE;
      break;
    case 2:
      ROBO_Mode = ROBO_AUTOPILOT;
      break;
    case 3:
      ROBO_Mode = ROBO_FOLLOWME;
      break;
    default:
      TRACE_I(TF_MTR_CTRL, "Invalid Robot mode");
      break;
    }
  }
  /*Robot stopped when armed status changes from armed to disarmed*/
  if((cmd_type == CMD_SET_NAVIGATION_MODE) && (cmd_armed_status == CMD_ROBOT_DISARMED) && (cmd_value == ROBO_IDLE))
  {
    MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
  }
  /*Robot stopped when mode changes from autopilot to drive mode*/
  if((cmd_type == CMD_SET_NAVIGATION_MODE) && (cmd[NUMBER_1]== ACTION_WRITE) && (cmd_armed_status == CMD_ROBOT_ARMED) && (ROBO_Mode == ROBO_DRIVE))
  {
    MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
  }
  /* Check if the received command is for Simple Move: Valid with STRobotics App v1.0.0 */
  if (((ROBO_Mode == ROBO_DRIVE) || (ROBO_Mode == ROBO_FOLLOWME)) && cmd_type == CMD_MOVE_COMMAND_SIMPLE_MOV)
  {
    TRACE_I(TF_MTR_CTRL, "Command: %c Speed: %d Angle: %d \r\n", cmd_value, cmd_speed, cmd_angle);
    /* Parsing the received commands for the movement */
    switch (cmd_value)
    {
      /* Command for forward movement */
    case 'F':
    case 'f':
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_SET_LINEAR_SPEED].data, cmd_speed);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
      HAL_Delay(DELAY_MS_100);
      MTR_CTRL_CommandHdlr(MTR_CMD_START);
      break;

      /* Command for backward movement */
    case 'B':
    case 'b':
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_SET_LINEAR_SPEED].data, cmd_speed);
      TRACE_I(TF_MTR_CTRL, "cmd_string: %s\n", cmd_str);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
      HAL_Delay(DELAY_MS_100);
      MTR_CTRL_CommandHdlr(MTR_CMD_BACKWARD);
      break;
      /*Command for stop*/
    case 'S':
    case 's':
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
      break;
      /*Command for left turn*/
    case 'L':
    case 'l':
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_ANGLE_CTRL_NEG_V1].data, cmd_angle);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str) + 1);
      break;
      /*Command for right turn*/
    case 'R':
    case 'r':
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_ANGLE_CONTROL].data, cmd_angle);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str) + 1);
      break;
      /*Command for left curve using speed and angle*/
    case 'P':
    case 'p':
      MTR_CTRL_CommandHdlr(MTR_CMD_GO_CURVE_LEFT);
      break;
      /*Command for right curve using speed and angle*/
    case 'Q':
    case 'q':
      MTR_CTRL_CommandHdlr(MTR_CMD_GO_CURVE_RIGHT);
      break;
    default:
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
      TRACE_I(TF_GENERIC, "Unknown Command\r\n");
      return;
    }
  }

  /* Check if the received command is for Articulating Move: Valid with STRobotics App v1.1.0 onwards */
  if ((ROBO_Mode == ROBO_DRIVE) && cmd_type == CMD_MOVE_COMMAND_ARTICULATE)
  {
    int8_t cmd_speed_a         = (int8_t)cmd[NUMBER_2];         /* Speed */
    int8_t cmd_angle_percent_a = (int8_t)cmd[NUMBER_3];         /* Angle received in percent */
    int16_t cmd_angle_a        = percentToAngle(cmd_angle_percent_a); /* Converted angle */

    TRACE_I(TF_MTR_CTRL, "Command: %c Speed: %d Angle: %d \r\n", cmd_value, cmd_speed_a, cmd_angle_a);

    /* Parsing the received commands for the movement */
    /* Stop if both speed and angle are zero */
    if (cmd_speed_a == 0 && cmd_angle_a == 0)
    {
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
    }
    /* Rotate right on its own place if speed is zero and angle is greater than zero */
    else if (cmd_speed_a == 0 && cmd_angle_a > 0)
    {
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_ANGLE_CONTROL].data, cmd_angle_a);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str) + 1);
    }
    /* Rotate left on its own place if speed is zero and angle is less than zero */
    else if (cmd_speed_a == 0 && cmd_angle_a < 0)
    {
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_ANGLE_CONTROL].data, cmd_angle_a);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str) + 1);
    }
    /* Move forward if speed is greater than zero and angle is zero */
    else if (cmd_speed_a > 0 && cmd_angle_a == 0)
    {
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_SET_LINEAR_SPEED].data, cmd_speed_a);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str) + 1);
      HAL_Delay(DELAY_MS_100);
      MTR_CTRL_CommandHdlr(MTR_CMD_START);
    }
    /* Forward right/left curve */
    else if (cmd_speed_a > 0 && cmd_angle_a != 0)
    {
      /* Send speed first */
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_SET_LINEAR_SPEED].data, cmd_speed_a);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
      HAL_Delay(DELAY_MS_100);

      /* Send only angle with go_curve */
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_GO_CURVE].data, cmd_angle_a);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
    }
    /* Move backward if speed is less than zero and angle is zero */
    else if (cmd_speed_a < 0 && cmd_angle_a == 0)
    {
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_SET_LINEAR_SPEED].data, abs(cmd_speed_a));
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
      HAL_Delay(DELAY_MS_100);
      MTR_CTRL_CommandHdlr(MTR_CMD_BACKWARD);
    }
    /* Backward right/left curve */
    else if (cmd_speed_a < 0 && cmd_angle_a != 0)
    {
      /* Send speed first */
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_SET_LINEAR_SPEED].data, abs(cmd_speed_a));
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
      HAL_Delay(DELAY_MS_100);

      /* Send only angle with go_curve */
      snprintf(cmd_str, sizeof(cmd_str), "%s%d", commands[MTR_CMD_GO_CURVE_REV].data, cmd_angle_a);
      MTR_CTRL_SendCommand_UART(cmd_str, strlen(cmd_str));
      HAL_Delay(DELAY_MS_100);
    }
    else
    {
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
    }
  }
}

/**
* @brief  Parse Odometry data received from command
* @param  cmd: Pointer to the command data
* @param  cmd_length: Length of the command data
* @retval None
*/
void MTR_CTRL_OdometryDataParsing(uint8_t* cmd, uint32_t cmd_length)
{
  CommandType cmd_type     = (CommandType)cmd [NUMBER_0];   /*Command Type: MTR_CMD_RESET_POSITION*/
  
  if (cmd_type == MTR_CMD_RESET_POSITION)
  {
    MTR_CTRL_CommandHdlr(MTR_CMD_RESET_POSITION);
  }
  else
  {
    MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
  }
}

/*
* @brief Function to move the motor in a square pattern
* @param None
* @retval None
*/
void MTR_CTRL_MakeSquare(void)
{
  while(1)
  {
    /*Move forward a specified distance*/
    MTR_CTRL_CommandHdlr(MTR_CMD_START_DISTANCE);
    /*Turn 90 degrees*/
    MTR_CTRL_CommandHdlr(MTR_CMD_ANGLE_CONTROL);
  }
}

/*
* @brief Helper function to send command via UART
* @param data: Pointer to the data to be sent
* @param size: Size of the data to be sent
* @retval None
*/
void MTR_CTRL_SendCommand_UART(char* command_data, uint16_t size)
{
  HAL_UART_Transmit(&huart4, (const uint8_t*)command_data, size, UART_TIMEOUT);
}

/*
* @brief Function to send the motor board firmware version
* @retval None
*/
void MTR_CTRL_FW_Version_Tx(void)
{
  HAL_UART_Receive_IT(&huart4, (uint8_t*)RxData, MAX_UART_MSG);
  uint8_t FW_Command[] = "get_fw_version";
  uint8_t Command_Size = sizeof(FW_Command) - 1;
  MTR_CTRL_SendCommand_UART((char*)FW_Command, Command_Size);
}

/*
* @brief Function to reset the Motor Board Hardware using the reset pin
* @retval None
*/
void MTR_Board_Reset(void)
{
  HAL_GPIO_WritePin(PE15_MTR_BRD_GPIO_RST_GPIO_Port, PE15_MTR_BRD_GPIO_RST_Pin, GPIO_PIN_RESET);
  HAL_Delay(DELAY_MS_10);  /* Delay for 10 milliseconds*/
  HAL_GPIO_WritePin(PE15_MTR_BRD_GPIO_RST_GPIO_Port, PE15_MTR_BRD_GPIO_RST_Pin, GPIO_PIN_SET);
}
/**
* @}
*/

/**
* @}
*/
