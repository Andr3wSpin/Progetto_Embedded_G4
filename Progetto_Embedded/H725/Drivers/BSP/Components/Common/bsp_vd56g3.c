/**
******************************************************************************
* @file    bsp_vd56g3.c
* @author  SRA Application Team
* @brief   This file provides code for the camera peripherals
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

#include "main.h"
#include "bsp_vd56g3.h"
#include "appli_vd56g3.h"
#include "i2c.h"
#include "dcmi.h"
#include "vg5603.h"
#include "trace.h"

/** @addtogroup BSP
* @{
*/

/** @defgroup Components
* @brief
* @{
*/

/* Global variables ----------------------------------------------------------*/
extern DCMI_HandleTypeDef  hdcmi;
CAMERA_DrvTypeDef   *camera_drv;
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint8_t ofMode = 0;
uint16_t  ofOffsetx = 0;
uint16_t  ofOffsety = 0;
uint16_t *OF_index;
int8_t *OFD_index;
uint32_t binning = 1;
uint32_t binning1 = 1;
/* Camera current resolution naming (QQVGA, VGA, ...) */
static uint32_t CameraCurrentResolution;
/* Camera module I2C HW address */
static uint32_t CameraHwAddress;
uint32_t CameraRotation = CAMERA_ROTATION_INVALID;

/* Private function prototypes -----------------------------------------------*/
static HAL_StatusTypeDef I2Cx_ReadMultiple(uint8_t Addr, uint16_t Reg, uint16_t MemAddSize, uint8_t *Buffer, uint16_t Length);
static HAL_StatusTypeDef I2Cx_WriteMultiple(uint8_t Addr, uint16_t Reg, uint16_t MemAddSize, uint8_t *Buffer, uint16_t Length);
static void I2Cx_Error(uint8_t Addr);
/* Functions Definition ------------------------------------------------------*/
/**
* @brief  Reads multiple data.
* @param  Addr: I2C address
* @param  Reg: Reg address
* @param  MemAddress: memory address
* @param  Buffer: Pointer to data buffer
* @param  Length: Length of the data
* @retval HAL status
*/
static HAL_StatusTypeDef I2Cx_ReadMultiple(uint8_t Addr, uint16_t Reg, uint16_t MemAddress, uint8_t *Buffer, uint16_t Length)
{
  HAL_StatusTypeDef status = HAL_OK;

  status = HAL_I2C_Mem_Read(&hi2c4, Addr, (uint16_t)Reg, MemAddress, Buffer, Length, 1000);

  /* Check the communication status */
  if(status != HAL_OK)
  {
    /* I2C error occurred */
    I2Cx_Error(Addr);
  }
  return status;
}

/**
* @brief  Writes a value in a register of the device through BUS in using DMA mode.
* @param  Addr: Device address on BUS Bus.
* @param  Reg: The target register address to write
* @param  MemAddress: memory address
* @param  Buffer: The target register value to be written
* @param  Length: buffer size to be written
* @retval HAL status
*/
static HAL_StatusTypeDef I2Cx_WriteMultiple(uint8_t Addr, uint16_t Reg, uint16_t MemAddress, uint8_t *Buffer, uint16_t Length)
{
  HAL_StatusTypeDef status = HAL_OK;

  status = HAL_I2C_Mem_Write(&hi2c4, Addr, (uint16_t)Reg, MemAddress, Buffer, Length, 1000);

  /* Check the communication status */
  if(status != HAL_OK)
  {
    /* Re-Initiaize the I2C Bus */
    I2Cx_Error(Addr);
  }
  return status;
}
/**
* @brief  Manages error callback by re-initializing I2C.
* @param  Addr: I2C Address
* @retval None
*/
static void I2Cx_Error(uint8_t Addr)
{
  /* De-initialize the I2C comunication bus */
  HAL_I2C_DeInit(&hi2c4);

  /* Re-Initialize the I2C communication bus */
  MX_I2C4_Init();
}
/******************************************************************************
Handling Camera Functions
******************************************************************************/
/**
* @brief  Camera Power down function
* @param  None
* @retval None
*/
int32_t BSP_CAMERA_PwrDown(void)
{
  /* Assert the camera POWER_DOWN pin (active high) */
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_2, GPIO_PIN_RESET);
  HAL_Delay(DELAY_MS_300);     /* POWER_DOWN de-asserted during 3ms */

  return 0;
}
/******************************************************************************
Handling Camera Functions
******************************************************************************/
/**
* @brief  Initializes the camera.
* @param  Resolution : camera sensor requested resolution (x, y) : standard resolution
*         naming QQVGA, QVGA, VGA ...
* @retval Camera status
*/
uint8_t BSP_CAMERA_InitMipi(uint32_t Resolution) {
  uint8_t status = CAMERA_ERROR;

  /* Initialize the camera driver structure */
  camera_drv = &vg5603_drv;
  CameraHwAddress = CAMERA_I2C_ADDRESS;
  return status;
}
/**
* @brief  Camera Power down function
* @param  None
* @retval None
*/
int32_t BSP_CAMERA_PwrUp(void)
{
  /* Assert the imaging board PWR_EN */
  HAL_GPIO_WritePin(PB9_IMG_BRD_GPIO_PWR_EN_GPIO_Port, PB9_IMG_BRD_GPIO_PWR_EN_Pin, GPIO_PIN_SET);
  HAL_Delay(DELAY_MS_100);
  /* Assert the camera POWER_DOWN pin (active high) */
  HAL_GPIO_WritePin(PG2_IMG_BRD_GPIO_XSDN_GPIO_Port, PG2_IMG_BRD_GPIO_XSDN_Pin, GPIO_PIN_SET);
  HAL_Delay(DELAY_MS_500);     /* POWER_DOWN de-asserted during 3ms */

  return 0;
}

uint8_t BSP_CAMERA_Init(uint32_t Resolution)
{
  uint8_t status = CAMERA_ERROR;

  BSP_CAMERA_PwrUp();

  vg5603_ReadID(CAMERA_I2C_ADDRESS);
  vg5603_ReadID(MIPI_I2C_ADDRESS);

  /* fake read due to spurious i2c start seen at reset*/
  if (vg5603_ReadID(CAMERA_I2C_ADDRESS) == VG5603_ID)
  {
    /* Initialize the camera driver structure */
    camera_drv = &vg5603_drv;
    CameraHwAddress = CAMERA_I2C_ADDRESS;

    /* DCMI Initialization */
    MX_DCMI_Init();

    /*Apply patch, mipi setup and start streaming*/
    vg5603_Init(CAMERA_I2C_ADDRESS, CameraCurrentResolution);

    /* Return CAMERA_OK status */
    status = CAMERA_OK;
  }
  else
  {
    /* Return CAMERA_NOT_SUPPORTED status */
    status = CAMERA_NOT_SUPPORTED;
    TRACE_E(TF_CAMERA,"Camera Error: %d\r\n", status);
  }
  return status;
}

uint32_t BSP_CAMERA_Remaining(void)
{
  DCMI_HandleTypeDef *dcmi;
  /* Get the DCMI handle structure */
  dcmi = &hdcmi;
  return ((DMA_Stream_TypeDef *)(dcmi->DMA_Handle->Instance))->NDTR;
}
/**
* @brief  Starts the camera capture in snapshot mode.
* @param  buff: pointer to the camera output buffer
* @retval None
*/
void BSP_CAMERA_SnapshotStart(uint8_t *buff)
{
  /* Start the camera capture in Snapshot Mode */
  uint8_t status;
  status = HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_SNAPSHOT, (uint32_t)buff, APPLI_VD56G3_GetSize(CameraCurrentResolution));
  if (status !=  HAL_OK)
  {
    TRACE_E(TF_CAMERA, "Error in camera capture: %d\n", status);
  }
  else
  {
    TRACE_I(TF_CAMERA, "Snapshot Captured\n");
  }
}

/**
* @brief Suspend the CAMERA capture
* @retval None
*/
void BSP_CAMERA_Suspend(void)
{
  /* Suspend the Camera Capture */
  HAL_DCMI_Suspend(&hdcmi);
}

/**
* @brief Resume the CAMERA capture
* @retval None
*/
void BSP_CAMERA_Resume(void)
{
  /* Start the Camera Capture */
  HAL_DCMI_Resume(&hdcmi);
}
/**
* @brief  Stop the CAMERA capture
* @retval Camera status
*/
uint8_t BSP_CAMERA_Stop(void)
{
  uint8_t status = CAMERA_ERROR;

  if(HAL_DCMI_Stop(&hdcmi) == HAL_OK)
  {
    status = CAMERA_OK;
  }
  return status;
}

void BSP_VD56G3_Camera_Start(uint32_t dcmi_mode)
{
  BSP_get_modes();

  BSP_CAMERA_SetResolution(RESOLUTION_R320x240);

  ofOffsetx  = (VG5603_XSIZE / binning1) / 2 + BSP_CAMERA_ReadReg(OF_ROI_X_START) / binning1;
  ofOffsety  = (VG5603_YSIZE / binning1) / 2 + BSP_CAMERA_ReadReg(OF_ROI_Y_START) / binning1;
  OF_index   = (uint16_t *)(CAMERA_FRAME_BUFFER + APPLI_VD56G3_GetSize(g_CameraResolution[g_CameraResIndex]) * 4);
  OFD_index  = (int8_t *)OF_index;

  if (dcmi_mode == DCMI_MODE_SNAPSHOT)
  {
    /* Start snapshot mode capturing into the camera frame buffer*/
    BSP_CAMERA_SnapshotStart((uint8_t *)CAMERA_FRAME_BUFFER);
  }
  else if (dcmi_mode == DCMI_MODE_CONTINUOUS)
  {
    /* Start continuous mode capturing*/
    if ((ofMode & 0x0008) == 0x0008)
    {
      BSP_CAMERA_ContinuousStart((uint8_t *)OFD_index);
    }
    else
    {
      BSP_CAMERA_ContinuousStart((uint8_t *)CAMERA_FRAME_BUFFER);
    }
  }
  else
  {
    TRACE_E(TF_CAMERA, "Invalid DCMI mode requested: %lu\n", dcmi_mode);
  }
}

void BSP_get_modes(void)
{

  /*manage state of current camera modes*/
  if((BSP_CAMERA_ReadReg(VG5603_OF_CTRL) & 0x0003) != VG5603_NOF)
  {
    ofMode =1; /* case 0 or 1 of or of plus image*/
  }
  else
  {
    ofMode =0; /*image only*/
    if((BSP_CAMERA_ReadReg(VG5603_ISL_CTRL) & 0x0001) == VG5603_ISL )
    {
      ofMode = ofMode + 2;
    }
  }
  if((BSP_CAMERA_ReadReg(VG5603_AE_CTRL) & 0x0001) == VG5603_AE )
  {
    ofMode = ofMode + 4;
  }
  if((BSP_CAMERA_ReadReg(VG5603_OF_CTRL) & 0x0003) == VG5603_OF_ONLY )
  {
    ofMode = ofMode + 8; /* case 0 of only*/
  }

}

/**
* @brief  Starts the camera capture in continuous mode.
* @param  buff: pointer to the camera output buffer
* @retval None
*/
void BSP_CAMERA_ContinuousStart(uint8_t *buff)
{
  /* Start the camera capture and add offset */
  HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_CONTINUOUS, (uint32_t)buff, (APPLI_VD56G3_GetSize(CameraCurrentResolution)));
}


uint16_t BSP_CAMERA_ReadReg(uint16_t Reg)
{
  return vg5603_ReadReg(CameraHwAddress, Reg);
}

uint16_t BSP_MIPI_ReadReg(uint16_t Reg)
{
  return vg5603_ReadReg(MIPI_I2C_ADDRESS, Reg);
}
/**
* @brief  Initializes Camera low level.
* @retval None
*/
void CAMERA_IO_Init(void)
{
  MX_I2C4_Init();
}

uint8_t CAMERA_IO_Reada16d8(uint8_t Addr, uint16_t Reg){
  static uint8_t Read_Value = 0;
  I2Cx_ReadMultiple(Addr, Reg, I2C_MEMADD_SIZE_16BIT, (uint8_t*)&Read_Value, 1);
  return Read_Value;
}

void CAMERA_IO_Writea16d8(uint8_t Addr, uint16_t Reg, uint8_t Value)
{
  I2Cx_WriteMultiple(Addr, (uint16_t)Reg, I2C_MEMADD_SIZE_16BIT,(uint8_t*)&Value, 1);
}

uint16_t CAMERA_IO_Reada16d16(uint8_t Addr, uint16_t Reg){
  static uint16_t Read_Value = 0;
  I2Cx_ReadMultiple(Addr, Reg, I2C_MEMADD_SIZE_16BIT, (uint8_t*)&Read_Value, 2);
  return Read_Value;
}

void CAMERA_IO_Writea16d16(uint8_t Addr, uint16_t Reg, uint16_t Value)
{
  I2Cx_WriteMultiple(Addr, (uint16_t)Reg, I2C_MEMADD_SIZE_16BIT,(uint8_t*)&Value, 2);
}

/**
* @brief  Camera delay
* @param  Delay: Delay in ms
* @retval None
*/
void CAMERA_Delay(uint32_t Delay)
{
  HAL_Delay(Delay);
}
void BSP_CAMERA_ClockConfig(uint8_t mult)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_CHANGE_DEFAULT_CLK_SYS_PLL_MULT, (uint32_t) mult, 0);
  }
}

/**
* @brief  Configures the camera contrast and brightness.
* @param  contrast_level: Contrast level
*          This parameter can be one of the following values:
*            @arg  CAMERA_CONTRAST_LEVEL4: for contrast +2
*            @arg  CAMERA_CONTRAST_LEVEL3: for contrast +1
*            @arg  CAMERA_CONTRAST_LEVEL2: for contrast  0
*            @arg  CAMERA_CONTRAST_LEVEL1: for contrast -1
*            @arg  CAMERA_CONTRAST_LEVEL0: for contrast -2
* @param  brightness_level: Contrast level
*          This parameter can be one of the following values:
*            @arg  CAMERA_BRIGHTNESS_LEVEL4: for brightness +2
*            @arg  CAMERA_BRIGHTNESS_LEVEL3: for brightness +1
*            @arg  CAMERA_BRIGHTNESS_LEVEL2: for brightness  0
*            @arg  CAMERA_BRIGHTNESS_LEVEL1: for brightness -1
*            @arg  CAMERA_BRIGHTNESS_LEVEL0: for brightness -2
*/
void BSP_CAMERA_ContrastBrightnessConfig(uint32_t contrast_level, uint32_t brightness_level)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_CONTRAST_BRIGHTNESS, contrast_level, brightness_level);
  }
}

void BSP_CAMERA_WriteReg(uint16_t Reg, uint16_t Value)
{
  vg5603_WriteReg(CameraHwAddress, Reg, Value);
}

void BSP_CAMERA_TOGGLE_AE(void)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_TOGGLE_AE, 0, 0);
  }
}
void BSP_CAMERA_TOGGLE_ISL(void)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_TOGGLE_ISL, 0, 0);
  }
}

void BSP_CAMERA_TOGGLE_OF(void)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_TOGGLE_OF, 0, 0);
  }
}

void BSP_CAMERA_LDR(void)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_CHANGE_LDR, 0, 0);
  }
}

/*void BSP_CAMERA_HDR(void)
{
if(camera_drv->Config != NULL)
{
camera_drv->Config(CameraHwAddress, CAMERA_CHANGE_HDR, 0, 0);
  }
}*/

void BSP_CAMERA_ChangeExpo(uint32_t expo)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_CHANGE_EXPO, expo, 0);
  }
}

/**
* @brief  Configures the camera white balance.
* @param  Mode: black_white mode
*          This parameter can be one of the following values:
*            @arg  CAMERA_BLACK_WHITE_BW
*            @arg  CAMERA_BLACK_WHITE_NEGATIVE
*            @arg  CAMERA_BLACK_WHITE_BW_NEGATIVE
*            @arg  CAMERA_BLACK_WHITE_NORMAL
*/
void BSP_CAMERA_BlackWhiteConfig(uint32_t Mode)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_BLACK_WHITE, Mode, 0);
  }
}

void BSP_CAMERA_StopStreaming(void)
{
  if(camera_drv->Config != NULL)
  {
    /*camera_drv->Config(CameraHwAddress, CAMERA_STOP_STREAMING, 0, 0);*/
    camera_drv->Config(CAMERA_I2C_ADDRESS, CAMERA_STOP_STREAMING, 0, 0);
  }
}

void BSP_CAMERA_StartStreaming(void)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_START_STREAMING, 0, 0);
  }
}
/**
* @brief  Configures the camera color effect.
* @param  Effect: Color effect
*          This parameter can be one of the following values:
*            @arg  CAMERA_COLOR_EFFECT_ANTIQUE
*            @arg  CAMERA_COLOR_EFFECT_BLUE
*            @arg  CAMERA_COLOR_EFFECT_GREEN
*            @arg  CAMERA_COLOR_EFFECT_RED
* @retval None
*/
void BSP_CAMERA_ColorEffectConfig(uint32_t Effect)
{
  if(camera_drv->Config != NULL)
  {
    camera_drv->Config(CameraHwAddress, CAMERA_COLOR_EFFECT, Effect, 0);
  }
}
/**
* @brief  Line event callback
* @param  hdcmi: pointer to the DCMI handle
* @retval None
*/
void HAL_DCMI_LineEventCallback(DCMI_HandleTypeDef *hdcmi)
{
  BSP_CAMERA_LineEventCallback();
}

/**
* @brief  Line Event callback.
* @retval None
*/
__weak void BSP_CAMERA_LineEventCallback(void)
{
  /* NOTE : This function Should not be modified, when the callback is needed,
  the HAL_DCMI_LineEventCallback could be implemented in the user file
  */
}

/**
* @brief  VSYNC event callback
* @param  hdcmi: pointer to the DCMI handle
* @retval None
*/
void HAL_DCMI_VsyncEventCallback(DCMI_HandleTypeDef *hdcmi)
{
  BSP_CAMERA_VsyncEventCallback();
}

/**
* @brief  VSYNC Event callback.
* @retval None
*/
__weak void BSP_CAMERA_VsyncEventCallback(void)
{
  /* NOTE : This function Should not be modified, when the callback is needed,
  the HAL_DCMI_VsyncEventCallback could be implemented in the user file
  */
}

/**
* @brief  Frame event callback
* @param  hdcmi: pointer to the DCMI handle
* @retval None
*/
void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi)
{
  BSP_CAMERA_FrameEventCallback();
}

/**
* @brief  Frame Event callback.
* @retval None
*/
void BSP_CAMERA_FrameEventCallback(void)
{
  TRACE_I(TF_CAMERA,"Camera frame event\r\n");
  if ( shared_data.status == 0 )
  {
    shared_data.status = 1;
  }
}

/**
* @brief  Error callback
* @param  hdcmi: pointer to the DCMI handle
* @retval None
*/
void HAL_DCMI_ErrorCallback(DCMI_HandleTypeDef *hdcmi)
{
  BSP_CAMERA_ErrorCallback();
}

/**
* @brief  Error callback.
* @retval None
*/
__weak void BSP_CAMERA_ErrorCallback(void)
{
  /* NOTE : This function Should not be modified, when the callback is needed,
  the HAL_DCMI_ErrorCallback could be implemented in the user file
  */
}

/**
* @brief  Set Camera image rotation on LCD Displayed frame buffer.
* @param  rotation : uint32_t rotation of camera image in preview buffer sent to LCD
*         need to be of type Camera_ImageRotationTypeDef
* @retval Camera status
*/
uint8_t BSP_CAMERA_SetRotation(uint32_t rotation)
{
  uint8_t status = CAMERA_ERROR;

  if(rotation < CAMERA_ROTATION_INVALID)
  {
    /* Set Camera image rotation on LCD Displayed frame buffer */
    CameraRotation = rotation;
    status = CAMERA_OK;
  }

  return status;
}

/**
* @brief  Get Camera image rotation on LCD Displayed frame buffer.
* @retval rotation : uint32_t value of type Camera_ImageRotationTypeDef
*/
uint32_t BSP_CAMERA_GetRotation(void)
{
  return(CameraRotation);
}

void BSP_CAMERA_SetResolution(uint32_t Resolution){
  if(camera_drv->Config != NULL) {
    CameraCurrentResolution = Resolution;
    camera_drv->Config(CameraHwAddress, CAMERA_SET_RESOLUTION, Resolution, 0);
  }
}
/**
* @}
*/

/**
* @}
*/
