/**
  ******************************************************************************
  * @file    aps6408.h
  * @author  MCD Application Team
  * @brief   This file provides the header for APS6408 SRAM OSPI driver
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.s
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __AP6408L_H_
#define __AP6408L_H_
#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
enum DQS_Strength_e
{
  DQS_Half,
  DQS_One_Fourth,
  DQS_One_Eighth,
  DQS_One_Sixteenth
};

/*define*/
#define READ_CMD                                0x00
#define READ_LINEAR_BURST_CMD                   0x20
#define READ_HYBRID_BURST_CMD                   0x3F

/* Write Operations */
#define WRITE_CMD                               0x80
#define WRITE_LINEAR_BURST_CMD                  0xA0
#define WRITE_HYBRID_BURST_CMD                  0xBF

/* Register Operations */
#define READ_REG_CMD_SRAM                       0x40
#define WRITE_REG_CMD_SRAM                      0xC0

/* Default dummy clocks cycles */
#define DUMMY_CLOCK_CYCLES_READ                 5
#define DUMMY_CLOCK_CYCLES_WRITE                4

/*Map Base*/
#define MAP_BASE_ADDR					        (OCTOSPI1_BASE)

#define CHECK_LEGAL						        0
#define FAST_WD_U8_NUM							8
#define FAST_WD_U16_NUM							4
#define FAST_WD_U32_NUM							2
/* Exported functions ------------------------------------------------------- */
void Psram_Init(void);
void Psram_PageWrite(uint8_t *buffer, uint32_t addr, uint32_t size);
void Psram_PageRead(uint8_t *buffer, uint32_t addr, uint32_t size);
void Psram_RegRead(uint8_t *buffer, uint32_t addr);
void Psram_RegWrite(uint8_t *reg, uint32_t addr);
void EnableMemMapped(void);
void Psram_MapWrite_U8(uint8_t *buffer, uint32_t addr, uint32_t size);
void Psram_MapRead_U8(uint8_t *buffer, uint32_t addr, uint32_t size);
void Psram_MapWrite_U16(uint16_t *buffer, uint32_t addr, uint32_t size);
void Psram_MapRead_U16(uint16_t *buffer, uint32_t addr, uint32_t size);
void Psram_MapWrite_U32(uint32_t *buffer, uint32_t addr, uint32_t size);
void Psram_MapRead_U32(uint32_t *buffer, uint32_t addr, uint32_t size);
void Psram_MapFastWrite_U8(uint8_t* buffer, uint32_t addr, uint32_t size);
void Psram_MapFastRead_U8(uint8_t* buffer, uint32_t addr, uint32_t size);
void Psram_MapFastWrite_U16(uint16_t* buffer, uint32_t addr, uint32_t size);
void Psram_MapFastWrite_U32(uint32_t* buffer, uint32_t addr, uint32_t size);
void DLYB_OCTOSPI1_Calibration(uint8_t phase);
void Psram_Set_DQS(enum DQS_Strength_e DQS_Strength);
#endif
