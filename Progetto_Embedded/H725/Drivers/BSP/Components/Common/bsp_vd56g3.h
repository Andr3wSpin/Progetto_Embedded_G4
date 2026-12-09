/**
  ******************************************************************************
  * @file    bsp_vg5603.h
  * @author  SRA Application Team
  * @brief   Header for bsp_vg5603.c module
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
#ifndef __BSP_VG5603_H__
#define __BSP_VG5603_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
struct shared_data_typedef {
  uint32_t status;
  uint32_t ae_status;
  uint16_t ae_mean_energy_base;
  uint16_t ae_mean_energy_latest;
  uint8_t* sensor_image;
  uint32_t result;
  char     decode_data[256];
  char     decode_type[16];
};
extern struct shared_data_typedef shared_data;
/* Exported macros -----------------------------------------------------------*/
#define CAMERA_I2C_ADDRESS               ((uint16_t)0x20)
#define MIPI_I2C_ADDRESS                 ((uint16_t)0x28)


#define EXTRA_CAPTURE                     0x1000 // 1536 mot 32 bits ie 768 vextors 2048 *8 / 4
/**
  * @brief  Camera State structures definition
  */
#define CAMERA_OK             0x00
#define CAMERA_ERROR          0x01
#define CAMERA_TIMEOUT        0x02
#define CAMERA_NOT_DETECTED   0x03
#define CAMERA_NOT_SUPPORTED  0x04
#define CAMERA_NO_ROTATION        0x00
#define CAMERA_ROTATION_90        0x01
#define CAMERA_ROTATION_INVALID   0x02
/* Exported functions ------------------------------------------------------- */
/* Camera resolutions */
void     BSP_VD56G3_Camera_Start(uint32_t dcmi_mode);
void     BSP_get_modes(void);
uint8_t  BSP_CAMERA_SetRotation(uint32_t rotation);
uint32_t BSP_CAMERA_GetRotation(void);
uint16_t BSP_CAMERA_ReadReg(uint16_t Reg);
uint8_t  BSP_CAMERA_Init(uint32_t Resolution);
uint8_t  BSP_CAMERA_InitMipi(uint32_t Resolution);
uint32_t BSP_CAMERA_Remaining(void);
uint8_t  BSP_CAMERA_DeInit(void);
void     BSP_CAMERA_ContinuousStart(uint8_t *buff);
void     BSP_CAMERA_SnapshotStart(uint8_t *buff);
void     BSP_CAMERA_Suspend(void);
void     BSP_CAMERA_Resume(void);
uint8_t  BSP_CAMERA_Stop(void);
void     BSP_CAMERA_LDR(void);
void     BSP_CAMERA_HDR(void);
void     BSP_CAMERA_TOGGLE_AE(void);
void     BSP_CAMERA_TOGGLE_ISL(void);
void     BSP_CAMERA_TOGGLE_OF(void);
void     BSP_CAMERA_StartStreaming(void);
void     BSP_CAMERA_StopStreaming(void);
void     BSP_CAMERA_SetResolution(uint32_t Resolution);
int32_t  BSP_CAMERA_PwrUp(void);
int32_t  BSP_CAMERA_PwrDown(void);
void     BSP_CAMERA_LineEventCallback(void);
void     BSP_CAMERA_VsyncEventCallback(void);
void     BSP_CAMERA_FrameEventCallback(void);
void     BSP_CAMERA_ErrorCallback(void);
uint16_t BSP_MIPI_ReadReg(uint16_t Reg);
#ifdef __cplusplus
}
#endif

#endif /*__BSP_VG5603_H__ */
