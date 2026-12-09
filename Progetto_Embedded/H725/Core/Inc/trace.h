/**
  ******************************************************************************
  * @file    trace.h
  * @author  SRA-SAIL Application Team
  * @brief   Header for trace.c module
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
#ifndef __TRACE_H
#define __TRACE_H

#ifdef __cplusplus
extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <stdint.h>
#include "main_brd_config.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void TraceHeader(const char* func_name, int mode);
void TraceDumpHex(const char *message, const uint8_t* array, int size);

/*
* TRACE_E - To print Error traces. This includes function name and clock
*/
#define TraceB0(func_name, ...)
#define TraceB1(func_name, ...) do {TraceHeader(func_name, 0); printf( __VA_ARGS__);} while(0)
#define TraceBX(flags, func_name, ...) TraceB ##flags(func_name, ##__VA_ARGS__)
#define TRACE_E(flag, ...)   TraceBX(flag, __func__, ##__VA_ARGS__)

/*
* TRACE_I To print Information traces. does not include function name and clock
*/
#define TraceC0(...)
#define TraceC1(...) do { printf( __VA_ARGS__);} while(0)
#define TraceCX(flags, func_name, ...) TraceC ##flags(func_name, ##__VA_ARGS__)
#define TRACE_I(flag, ...)   TraceCX (flag, ##__VA_ARGS__)
#define TRACE_CR(flag, ...)   TraceCX (flag, ##__VA_ARGS__)
/*
* TRACE_D To print the data
*/
#define TraceD0(func_name, message, array, size)
#define TraceD1(message, array, size) TraceDumpHex(message, array, size)
#define TraceDX(flags, message, array, size) TraceD ##flags(message, array, size)
#define TRACE_D(flag, message, array, size) do {TraceDX(flag, message, array, size); } while (0);

/*********** Trace Flags to be modified according to the requirement *************/

/* Enabled by default */
#define TF_GENERIC                                               1
#define TF_SENSOR_IMU                                            0
#define TF_SENSOR_MAG                                            0
#define TF_SENSOR_TOF                                            0
#define TF_FSM                                                   0
#define TF_BLE                                                   0
#define TF_BLE_GATT                                              0
#define TF_CAMERA					         0
#define TF_EXT_MEM                                               0
#define TF_PERCEPTION                                            0
#define TF_MTR_CTRL                                              0
#define TF_FACTORY_TEST                                          0
#define TF_OS                                                    0

#ifdef __cplusplus
}
#endif

#endif /* __TRACE_H */
