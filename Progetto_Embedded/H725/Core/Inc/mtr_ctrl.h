/**
  ******************************************************************************
  * @file    mtr_ctrl.h
  * @author  SRA Application Team
  * @brief   Header for mtr_ctrl.c module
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
#ifndef __MTR_CTRL_H__
#define __MTR_CTRL_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main_brd_config.h"
/* Exported types ------------------------------------------------------------*/
typedef enum {
    MTR_CMD_START,
    MTR_CMD_START_DISTANCE,
    MTR_CMD_BACKWARD,
    MTR_CMD_STOP,
    MTR_CMD_SET_LINEAR_SPEED,
    MTR_CMD_ANGLE_CONTROL,
    MTR_CMD_ANGLE_CTRL_NEG_V1,
    MTR_CMD_ANGLE_CONTROL_NEG,
    MTR_CMD_ANGLE_CONTROL_LEFT,
    MTR_CMD_ANGLE_CONTROL_RIGHT,
    MTR_CMD_GO_CURVE,
    MTR_CMD_GO_CURVE_REV,
    MTR_CMD_GO_CURVE_LEFT,
    MTR_CMD_GO_CURVE_RIGHT,
    MTR_CMD_GET_POSITION,
    MTR_CMD_RESET_POSITION,
    MTR_CMD_OTHER
}CommandType;

typedef struct {
    CommandType type;
    char* data;
    uint16_t size;
}Command;
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void MTR_CTRL_GetCommand(void);
void MTR_CTRL_CommandHdlr(CommandType command);
void MTR_CTRL_DataParsing(uint8_t* cmd, uint32_t cmd_length);
void MTR_CTRL_OdometryDataParsing(uint8_t* cmd, uint32_t cmd_length);
void MTR_CTRL_SendCommand_UART(char* data, uint16_t size);
void MTR_CTRL_MakeSquare(void);
void MTR_Board_Reset(void);

#ifdef __cplusplus
}
#endif

#endif /*TEMPLATE_H */
