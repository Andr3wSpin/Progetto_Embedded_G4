/**
******************************************************************************
* @file    appli_vd56g3.c
* @author  SRA Application Team
* @brief   This file provides application code for the global shutter VD56G3.
*          It includes initialization, status updates, and utility functions
*          for managing the VD56G3 camera module.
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

/** @addtogroup MAIN_GROUP< OPTIONAL >
* @{
*/

/** @defgroup SUB_GROUP< OPTIONAL >
* @brief
* @{
*/

/* Global variables ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint32_t g_CameraResolution[nbRes] = {
  RESOLUTION_R160x120,
  RESOLUTION_R320x240,
  RESOLUTION_R320x240B2,
  RESOLUTION_R320x240B4,
  RESOLUTION_R480x272,
  RESOLUTION_R480x272B2,
  RESOLUTION_R512x404,
  RESOLUTION_R540x404,
  RESOLUTION_R540x404B2,
  RESOLUTION_R640x480,
  RESOLUTION_R640x480B2,
  RESOLUTION_R800x480, };
int32_t g_CameraResIndex = NUMBER_9; /*default loaded resolution*/
uint16_t g_Camera_Status;
struct shared_data_typedef shared_data;
/* Private function prototypes -----------------------------------------------*/

/* Functions Definition ------------------------------------------------------*/
/**
* @brief  Get the capture size in pixels unit.
* @param  Resolution: the current resolution.
* @retval capture size in pixels unit.
*/
uint32_t APPLI_VD56G3_GetSize(uint32_t Resolution)
{
  uint32_t size = NUMBER_0;
  /* Get capture size */
  /* Determine the capture size based on the resolution */
  switch (Resolution)
  {
  case CAMERA_R160x120:
    /* 4B00  2580 12C0 */
    size = SIZE_R160x120;
    break;

  case CAMERA_R320x240:
    /* 12C00 9600 4B00 */
    size = SIZE_R320x240;
    break;

  case CAMERA_R320x240B2:
    size = SIZE_R320x240B2;
    break;

  case CAMERA_R320x240B4:
    /* 281*341 */
    size = SIZE_R320x240B4;
    break;

  case CAMERA_R512x404:
    /* ie 512*404/4 + 0x200/4 */
    size = SIZE_R512x404;
    break;

  case CAMERA_R540x404:
    /* 35430 1AA18 D50C */
    size = SIZE_R540x404;
    break;

  case CAMERA_R540x404B2:
    size = SIZE_R540x404B2;
    break;

  case CAMERA_R480x272:
    /* 1FE00 FF00 7F80 */
    size = SIZE_R480x272;
    break;

  case CAMERA_R480x272B2:
    size = SIZE_R480x272B2;
    break;

  case CAMERA_R640x480:
    /* 4B000 25800 12C00 */
    size = SIZE_R640x480;
    break;

  case CAMERA_R640x480B2:
    /* 1124*960/4 /4 562 480 */
    size = SIZE_R640x480B2;
    break;

  case CAMERA_R800x480:
    size = SIZE_R800x480;
    break;

  case CAMERA_R280x340B4:
  size = SIZE_R320x240B4;
  break;

  default:
    /*Handle unsupported resolutions*/
    TRACE_E(TF_GENERIC, "Error: Unsupported resolution: %lu\r\n", Resolution);
    break;
  }
  return size; /* Return the calculated size*/
}

/**
 * @brief  Find camera resolution enum for given width, height, and binning factor.
 * @param  width Resolution width in pixels.
 * @param  height Resolution height in pixels.
 * @param  res_binning_factor Resolution binning factor (e.g., 1, 2, 4).
 * @retval Resolution enum if found, 0 otherwise.
 */
uint32_t appli_vd56g3_resolution_enum(uint32_t width, uint32_t height, uint32_t res_binning_factor)
{
  for (uint32_t i = 0; i < sizeof(g_CameraResolution)/sizeof(g_CameraResolution[0]); i++)
  {
    uint32_t res_enum = g_CameraResolution[i];
    uint32_t res_width = 0, res_height = 0;
    uint32_t binning_factor = 1; /* Default binning factor */

    /* Map enum to native width, height, and binning factor */
    switch (res_enum)
    {
      case RESOLUTION_R160x120:
        res_width = 160; res_height = 120; binning_factor = 1;
        break;
      case RESOLUTION_R320x240:
        res_width = 320; res_height = 240; binning_factor = 1;
        break;
      case RESOLUTION_R320x240B2:
        res_width = 320; res_height = 240; binning_factor = 2;
        break;
      case RESOLUTION_R320x240B4:
        res_width = 320; res_height = 240; binning_factor = 4;
        break;
      case RESOLUTION_R480x272:
        res_width = 480; res_height = 272; binning_factor = 1;
        break;
      case RESOLUTION_R480x272B2:
        res_width = 480; res_height = 272; binning_factor = 2;
        break;
      case RESOLUTION_R512x404:
        res_width = 512; res_height = 404; binning_factor = 1;
        break;
      case RESOLUTION_R540x404:
        res_width = 540; res_height = 404; binning_factor = 1;
        break;
      case RESOLUTION_R540x404B2:
        res_width = 540; res_height = 404; binning_factor = 2;
        break;
      case RESOLUTION_R640x480:
        res_width = 640; res_height = 480; binning_factor = 1;
        break;
      case RESOLUTION_R640x480B2:
        res_width = 640; res_height = 480; binning_factor = 2;
        break;
      case RESOLUTION_R800x480:
        res_width = 800; res_height = 480; binning_factor = 1;
        break;
      case RESOLUTION_R280x340B4:
        res_width = 280; res_height = 340; binning_factor = 4;
        break;
      default:
        return 0; /* Unsupported resolution */
    }

    /* Adjust resolution by binning factor */
    uint32_t adj_width = res_width / binning_factor;
    uint32_t adj_height = res_height / binning_factor;

    /* Match width, height, and binning factor */
    if (adj_width == width && adj_height == height && binning_factor == res_binning_factor)
    {
      return res_enum;
    }
  }
  return 0; /* Not found */
}
/**
* @brief  Global shutter initialization sequence
* @retval CAMERA_OK if successful, error code otherwise.
*/
uint8_t APPLI_VD56G3_Camera_Init(void)
{
  HAL_StatusTypeDef vg5603_status = (HAL_StatusTypeDef) CAMERA_OK;
  /* Reset and power down camera to ensure it is off before initialization */
  BSP_CAMERA_PwrDown();
  /* Initialize the camera with the default resolution */
  vg5603_status = (HAL_StatusTypeDef) BSP_CAMERA_Init(SIZE_R640x480);

  if (vg5603_status == CAMERA_OK)
  {
    TRACE_I(TF_GENERIC, "Camera: VD56G3 Initialized\r\n");
  }
  else
  {
    TRACE_E(TF_GENERIC,
            "Camera: VD56G3 Initialization unsuccessful with error: %d\r\n",
            vg5603_status);
    Error_Handler();
  }
  return vg5603_status;
}
/**
* @brief  program for the global shutter
* @retval None
*/
void APPLI_VD56G3_Camera_Start(void)
{
  /*Start camera in continuous mode or snapshot mode as needed*/
  BSP_VD56G3_Camera_Start(DCMI_MODE_SNAPSHOT);
#if 0
  APPLI_VD56G3_StatusUpdate();
#endif

}

/**
* @brief  Update the status of global shutter
* @retval None
*/
void APPLI_VD56G3_StatusUpdate(void)
{
  g_Camera_Status = BSP_CAMERA_ReadReg(VG5603_SYS_FSM);
  if (g_Camera_Status == NUMBER_3)
  {
    TRACE_I(TF_CAMERA, "Camera feed enabled, data stored in external RAM\r\n");
  }
  else if (g_Camera_Status == NUMBER_2)
  {
     TRACE_I(TF_CAMERA, "Camera read disabled\r\n");
  }
}
/**
* @}
*/

/**
* @}
*/
