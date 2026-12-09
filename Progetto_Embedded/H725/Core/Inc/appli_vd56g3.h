/**
******************************************************************************
* @file    appli_vd56g3.h
* @author  SRA Application Team
* @brief   Header for appli_vd56g3.c module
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
#ifndef __APPLI_VD56G3_H__
#define __APPLI_VD56G3_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "camera.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
#define minRes                            0
#define nbRes                             12
#define maxRes nbRes                      -1
#define X_CAPTURE_PIXEL                   640U
#define Y_CAPTURE_PIXEL                   480U
#define CAMERA_FRAME_BUFFER               ((uint8_t *)0x90000000)
extern uint32_t g_CameraResolution[nbRes];
extern int32_t g_CameraResIndex;
/* Exported macros -----------------------------------------------------------*/
/* Resolution Macros */
#define SIZE_R160x120     0x12C0
#define SIZE_R320x240     0x4B00
#define SIZE_R320x240B2   0x4B00
#define SIZE_R320x240B4   0x5CF8
#define SIZE_R512x404     0xCA00
#define SIZE_R540x404     0xD50C
#define SIZE_R540x404B2   0xD50C
#define SIZE_R480x272     0x7F80
#define SIZE_R480x272B2   0x7F80
#define SIZE_R640x480     0x12C00
#define SIZE_R640x480B2   0x10770
#define SIZE_R800x480     0x17700

#define RESOLUTION_R160x120      CAMERA_R160x120
#define RESOLUTION_R480x272      CAMERA_R480x272
#define RESOLUTION_R480x272B2    CAMERA_R480x272B2
#define RESOLUTION_R512x404      CAMERA_R512x404
#define RESOLUTION_R540x404      CAMERA_R540x404
#define RESOLUTION_R540x404B2    CAMERA_R540x404B2
#define RESOLUTION_R320x240      CAMERA_R320x240
#define RESOLUTION_R320x240B2    CAMERA_R320x240B2
#define RESOLUTION_R320x240B4    CAMERA_R320x240B4
#define RESOLUTION_R640x480      CAMERA_R640x480
#define RESOLUTION_R640x480B2    CAMERA_R640x480B2      /*preferred resolution*/
#define RESOLUTION_R800x480      CAMERA_R800x480
#define RESOLUTION_R280x340B4    CAMERA_R280x340B4

/* Exported functions ------------------------------------------------------- */
uint32_t APPLI_VD56G3_GetSize(uint32_t Resolution);
uint32_t appli_vd56g3_resolution_enum(uint32_t width, uint32_t height, uint32_t res_binning_factor);
uint8_t APPLI_VD56G3_Camera_Init(void);
void APPLI_VD56G3_Camera_Start(void);
void APPLI_VD56G3_StatusUpdate(void);
#ifdef __cplusplus
}
#endif

#endif /*APPLI_VD56G3_H */
