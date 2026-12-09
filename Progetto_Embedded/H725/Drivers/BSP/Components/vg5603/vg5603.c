/**
******************************************************************************
* @file    vg5603.c
* @author  MCD Application Team
* @brief   This file provides the VG5603 camera driver official chip name is VG56G3
******************************************************************************
* @attention
*
* <h2><center>&copy; COPYRIGHT(c) 2015 STMicroelectronics</center></h2>
*
* Redistribution and use in source and binary forms, with or without modification,
* are permitted provided that the following conditions are met:
*   1. Redistributions of source code must retain the above copyright notice,
*      this list of conditions and the following disclaimer.
*   2. Redistributions in binary form must reproduce the above copyright notice,
*      this list of conditions and the following disclaimer in the documentation
*      and/or other materials provided with the distribution.
*   3. Neither the name of STMicroelectronics nor the names of its contributors
*      may be used to endorse or promote products derived from this software
*      without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
* AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
* DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
* FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
* DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
* SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
* CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
* OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
* OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*
******************************************************************************
*/

/* Includes ------------------------------------------------------------------*/
#include "vg5603.h"
#include "vg5603_configuration.h"

extern uint16_t CameraRegisterValue;
extern uint32_t binning,binning1;

uint8_t cam_format_ctrl;
uint16_t cam_streaming_status[4];
uint16_t mipi_status[12];
uint8_t cam_reg =0;
/** @addtogroup BSP
* @{
*/

/** @addtogroup Components
* @{
*/

/** @addtogroup VG5603
* @brief     This file provides a set of functions needed to drive the
*            VG5603 Camera module.
* @{
*/

/** @defgroup VG5603_Private_TypesDefinitions
* @{
*/

/**
* @}
*/

/** @defgroup VG5603_Private_Defines
* @{
*/
/*allows to get the registers iowrite size*/
#define ARRAY_SIZE(x) (sizeof(x)/sizeof((x[0])))

/**
* @}
*/

/** @defgroup VG5603_Private_Macros
* @{
*/

/**
* @}
*/

/** @defgroup VG5603_Private_FunctionPrototypes
* @{
*/

/**
* @}
*/

/** @defgroup VG5603_Private_Variables
* @{
*/
/*allows to change the pll before the driver init
 *static uint8_t VG5603_DRIVER_CLK_SYS_PLL_MULT = VG5603_DEFAULT_CLK_SYS_PLL_MULT;
  *This variable keep track of the error number
  *The list is defined in the VG5603.h
  */
static uint8_t error = VG5603_OK;

/* standard driver structure from MCD*/
CAMERA_DrvTypeDef   vg5603_drv = {
  vg5603_Init,
  vg5603_ReadID,
  vg5603_Config,
};

/**
* @}
*/

/** @defgroup VG5603_Private_Functions
* @{
*/

/**
* @brief  Configure sensor to SW_STANDBY
* @param  DeviceAddr: Device address on communication Bus.
* @retval 0 if ok error code otherwise
*         see list of error codes in the vg5603.h
*/
uint8_t apply_SW_STBY(uint16_t DeviceAddr) {
  uint16_t index=0;
  uint8_t ret = 0;
  uint8_t timeout = 0;

  /* check sensor version */
  index = CAMERA_IO_Reada16d16(DeviceAddr, VG5603_DEVICE_REVISION);
  if (( index >>8) != VG5603_REV_FB) {
    error = VG5603_INCORRECT_REV;
  }

  timeout = 0; /* arm timeout chck for boot */
  CAMERA_IO_Writea16d8(DeviceAddr, VG5603_BOOT, 0x01); /* BOOT*/
  while((CAMERA_IO_Reada16d8(DeviceAddr, VG5603_BOOT) != VG5603_NO_ERROR_CODE) && (timeout<30)) { /* loop until SW_STANDBY state reached */
    CAMERA_Delay(5);
    timeout++; /* increment timeout*/
  }
  if ((timeout==30) && (error == VG5603_OK)){
    error = VG5603_SW_STANDBY_TIMEOUT;
  }


  ret = CAMERA_IO_Reada16d8(DeviceAddr, VG5603_SYS_FSM);
  if ((ret != VG5603_SW_STDBY) && (error == VG5603_OK)) { /* SW_STDBY not ok*/
    error = VG5603_SW_STDBY_KO;
  }

  /* check no error code */
  ret = CAMERA_IO_Reada16d8(DeviceAddr, VG5603_ERROR_CODE);
  if ((ret != VG5603_NO_ERROR_CODE) && (error == VG5603_OK)) { /* error code must be 0 is no error*/
    error = VG5603_ERROR_CODE_KO;
  }


  return error;
}

/**
* @brief  Push a configuration in the VG5603 CAMERA component.
* @param  addrDataTypeDef: Device address on communication Bus.
* @param  DeviceAddr: addrDataTypeDef array of couple address data to be writtien in registers.
* @param  lenght: number of write to be performed.
* @retval None
*/
void vg5603_WConfig(uint16_t DeviceAddr, const addrDataTypeDef WConfig[], uint16_t lenght) {
  uint8_t data;   /* i2c data value*/
  uint16_t index; /* i2c write table index value*/
  uint16_t addr;  /* i2c adress index value*/
  for(index=0; index<lenght; index++) {
    addr = WConfig[index].addr;
    data = WConfig[index].data;
    CAMERA_IO_Writea16d8(DeviceAddr, addr, data);
    CAMERA_Delay(10);
  }
}


/**
* @brief  Set Resolution of the VG5603 CAMERA component.
* @param  DeviceAddr: Device address on communication Bus.
* @param  resolution: Camera resolution (see in .h supported resolutions)
* @retval None
*/
void vg5603_SetResolution(uint16_t DeviceAddr, uint32_t resolution) {
  CAMERA_IO_Writea16d8(DeviceAddr, VG56G3_BINNING , 0); /* binning 0 */
  CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x800);
  binning =2;
  binning1 =1;
  /* Set specific parameters for each resolution */
  switch (resolution) {
  case CAMERA_R160x120: {
    vg5603_WriteROI(DeviceAddr, 160, 120);
    break;
  }
  case CAMERA_R320x240: {
    CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x170);
    vg5603_WriteROI(DeviceAddr, 320, 240);
    break;
  }
  case CAMERA_R320x240B2: {
    binning =4;
    binning1 =2;
    CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x250);
    vg5603_WriteROI(DeviceAddr, 640, 480);
    break;
  }
  case CAMERA_R320x240B4: {
    binning =4;
    binning1 =4;
    CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x400);
    CAMERA_IO_Writea16d8(DeviceAddr, VG56G3_BINNING , 2);
    vg5603_WriteROI(DeviceAddr, 1124, 960);
    break;
  }
  case CAMERA_R280x340B4: {
    binning =4;
    binning1 =4;
    CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x200);
    CAMERA_IO_Writea16d8(DeviceAddr, VG56G3_BINNING , 2);
    vg5603_WriteROI(DeviceAddr, 1124, 1360);
    break;
  }
  case CAMERA_R480x272: {
    CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x200);
    vg5603_WriteROI(DeviceAddr, 480, 272);
    break;
  }
  case CAMERA_R480x272B2: {
    binning1 =2;
    vg5603_WriteROI(DeviceAddr, 960, 544);
    break;
  }
  case CAMERA_R512x404: {
    vg5603_WriteROI(DeviceAddr, 512, 404);
    break;
  }
  case CAMERA_R540x404: {
    vg5603_WriteROI(DeviceAddr, 540, 404);
    break;
  }
  case CAMERA_R540x404B2: {
    binning1 =2;
    vg5603_WriteROI(DeviceAddr, 1080, 808);
    break;
  }
  case CAMERA_R640x480: {
    vg5603_WriteROI(DeviceAddr, 640, 480);
    break;
  }
  case CAMERA_R640x480B2: { /* 640 * 2 = 1280 > max res*/
    binning1 =2;
    vg5603_WriteROI(DeviceAddr, 1124, 960);/*1124/2 = 562*/
    break;
  }
  case CAMERA_R800x480: {
    binning =1; /*OF > 640*480 autobinning 2 */
    CAMERA_IO_Writea16d16(DeviceAddr, BRIEF_MAX_DESCRIPTORS , 0x800);
    vg5603_WriteROI(DeviceAddr, 800, 480);
    break;
  }

  default: {
    if (error == VG5603_OK) {
      error = VG5603_INVALID_RESOLUTION;
    }
    break;
  }
  }
  if (binning1 == 2) {
    CAMERA_IO_Writea16d8(DeviceAddr, VG56G3_BINNING , 1);
  }
}

void vg5603_WriteROI (uint16_t DeviceAddr, uint16_t x, uint16_t y) {
  /*------------OUT_ROI-------------- */
  vg5603_WriteReg(DeviceAddr,VG5603_OUT_ROI_X_START,(VG5603_XSIZE-x)/2);
  vg5603_WriteReg(DeviceAddr,VG5603_OUT_ROI_X_END,(VG5603_XSIZE+x)/2-1);
  vg5603_WriteReg(DeviceAddr,VG5603_OUT_ROI_Y_START,(VG5603_YSIZE-y)/2);
  vg5603_WriteReg(DeviceAddr,VG5603_OUT_ROI_Y_END,(VG5603_YSIZE+y)/2-1);
  /*----------------AE ROI----------------------*/
  vg5603_WriteReg(DeviceAddr,VG5603_AE_ROI_START_H,(VG5603_XSIZE-x)/2);
  vg5603_WriteReg(DeviceAddr,VG5603_AE_ROI_END_H,(VG5603_XSIZE+x)/2-1);
  vg5603_WriteReg(DeviceAddr,VG5603_AE_ROI_START_V,(VG5603_YSIZE-y)/2);
  vg5603_WriteReg(DeviceAddr,VG5603_AE_ROI_END_V,(VG5603_YSIZE+y)/2-1);
  vg5603_WriteOFROI(DeviceAddr, x, y);
}

/*----------------OF ROI-------------------------*/
void vg5603_WriteOFROI (uint16_t DeviceAddr, uint16_t x, uint16_t y) {
  /* y mult of 16*/
  /*x mult of 16 32 64*/
  uint16_t shift;
  uint16_t t;
  if (binning1 == 2) {
    shift = 5;
  }
  if (binning1 == 1) {
    shift = 4;
  }
  if (binning1 == 4) {
    shift = 6;
  }
  /* 1 _> 16 2^4  2 _>32 2^5 4 _> 64 2^6*/
  x = ((x >> shift) << shift);
  y = ((y >> shift) << shift);
  t=(VG5603_XSIZE-x)/2;
  vg5603_WriteReg(DeviceAddr,VG5603_OF_ROI_START_X,t);
  t=(VG5603_XSIZE+x)/2-1;
  vg5603_WriteReg(DeviceAddr,VG5603_OF_ROI_END_X,t);
  t=(VG5603_YSIZE-y)/2;
  vg5603_WriteReg(DeviceAddr,VG5603_OF_ROI_START_Y,t);
  t=(VG5603_YSIZE+y)/2-1;
  vg5603_WriteReg(DeviceAddr,VG5603_OF_ROI_END_Y,t);
}

/**
* @brief  Change the exposition in the VG5603 camera depending of current mode.
* @param  DeviceAddr: Device address on communication Bus.
* @param  expo: Expo in line number to be configured
* @retval None
*/
void vg5603_ChangeExpo(uint16_t DeviceAddr, uint16_t expo) {
}

/**
* @brief  Configures the VG5603 camera feature.
* @param  DeviceAddr: Device address on communication Bus.
* @param  feature: Camera feature to be configured
*                  CAMERA_START_STREAMING
*                  CAMERA_STOP_STREAMING
*                  CAMERA_SET_RESOLUTION
*                  CAMERA_CHANGE_AG
*                  CAMERA_CHANGE_EXPO
** @param  value: Value to be configured
* @param  brightness_value: Brightness value to be configured
* @retval None
*/
void vg5603_Config(uint16_t DeviceAddr, uint32_t feature, uint32_t value, uint32_t brightness_value) {
  if (feature == CAMERA_START_STREAMING) {
    vg5603_StartStream(DeviceAddr);
  }
  if (feature == CAMERA_STOP_STREAMING) {
    vg5603_StopStream(DeviceAddr);
  }
  if (feature == CAMERA_SET_RESOLUTION) {
    vg5603_SetResolution(DeviceAddr, value);
  }
  if (feature == CAMERA_CHANGE_EXPO) {
    vg5603_ChangeExpo(DeviceAddr, value);
  }
  if (feature == CAMERA_TOGGLE_AE) {
    vg5603_toggle_AE(DeviceAddr);
  }
  if (feature == CAMERA_TOGGLE_ISL) {
    vg5603_toggle_ISL(DeviceAddr);
  }
  if (feature == CAMERA_TOGGLE_OF) {
    vg5603_toggle_OF(DeviceAddr);
  }
}

/**
* @brief  Write a 16 bit register in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @param  Reg: Register address 16 bit
* @param  Value: Register Value 16 bit
* @retval None
*/
void vg5603_WriteReg(uint16_t DeviceAddr, uint16_t Reg, uint16_t Value) {
  CAMERA_IO_Writea16d16(DeviceAddr, Reg, Value);
}

/**
* @brief  Read a 16 bit register in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @param  Reg: Register address 16 bit
* @retval Register Value 16 bit
*/
uint16_t vg5603_ReadReg(uint16_t DeviceAddr, uint16_t Reg) {
  return CAMERA_IO_Reada16d16(DeviceAddr, Reg);
}

/**
* @brief  Toggle OpticalFlow mode in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @retval None
*/
void vg5603_toggle_OF(uint16_t DeviceAddr) {
  uint16_t mode;
  mode = CAMERA_IO_Reada16d8(DeviceAddr, VG5603_OF_CTRL);
  vg5603_StopStream(DeviceAddr); /* need stop start because static*/
  if (mode == VG5603_OF) {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_OF_CTRL, VG5603_NOF);
  } else if (mode == VG5603_NOF) {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_ISL_CTRL, VG5603_NOISL); /* force no isl*/
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_OF_CTRL, VG5603_OF_ONLY);
  } else {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_ISL_CTRL, VG5603_NOISL); /* force no isl*/
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_OF_CTRL, VG5603_OF);
  }
  vg5603_StartStream(DeviceAddr);
}

/**
* @brief  Toggle AutoExposure mode in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @retval None
*/
void vg5603_toggle_AE(uint16_t DeviceAddr) {
  uint16_t mode;
  mode = CAMERA_IO_Reada16d8(DeviceAddr, VG5603_AE_CTRL);
  if (mode == VG5603_AE) {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_AE_CTRL, VG5603_NOAE);
  } else {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_AE_CTRL, VG5603_AE);
  }
}

/**
* @brief  Toggle Intelligent Status Lines mode in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @retval None
*/
void vg5603_toggle_ISL(uint16_t DeviceAddr) {
  uint16_t mode;
  vg5603_StopStream(DeviceAddr); /* need stop start because static*/
  mode = CAMERA_IO_Reada16d8(DeviceAddr, VG5603_ISL_CTRL);
  if (mode == VG5603_ISL) {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_ISL_CTRL, VG5603_NOISL);
  } else {
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_OF_CTRL, VG5603_NOF);/* force no OF*/
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_ISL_CTRL, VG5603_ISL);
  }
  vg5603_StartStream(DeviceAddr);
}

/**
* @brief  get frame rate.
* @param  DeviceAddr: Device address on communication Bus.
* @retval float frame rate in frame per second
*/
float vg5603_GetFrameRate(uint16_t DeviceAddr) {
  float Fr, VG5603_PIXEL_CLOCK, ext_clock;
  ext_clock =  CAMERA_IO_Reada16d16(DeviceAddr, VG5603_EXT_CLOCK) +
    CAMERA_IO_Reada16d16(DeviceAddr,VG5603_EXT_CLOCK+0x2) * 65536 ; /*2^16*/
  VG5603_PIXEL_CLOCK = VG5603_BASE_CLOCK /
    (float)((ext_clock/(CAMERA_IO_Reada16d16(DeviceAddr, VG5603_CLK_PLL_PREDIV)& 0xFF))*
            (CAMERA_IO_Reada16d16(DeviceAddr, VG5603_CLK_SYS_PLL_MULT)& 0xFF)/
              (CAMERA_IO_Reada16d16(DeviceAddr, VG5603_VT_CLK_DIV)& 0xFF)
                );
  Fr =  VG5603_BASE_CLOCK/
    (float)(CAMERA_IO_Reada16d16(DeviceAddr, VG5603_STATUS_FRAME_LENGTH) *
            CAMERA_IO_Reada16d16(DeviceAddr,VG5603_STATUS_LINE_LENGTH) *
              VG5603_PIXEL_CLOCK
                );
  return Fr;
}

/**
* @brief  StartStream in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @retval None
*/
void vg5603_StartStream(uint16_t DeviceAddr) {
  uint8_t timeout = 0;
  if (CAMERA_IO_Reada16d8(DeviceAddr, VG5603_SYS_FSM) == VG5603_SW_STDBY) { /* MUST be in standBY*/
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_STBY, 0x1); /* 1 start stream */
    while((CAMERA_IO_Reada16d8(DeviceAddr, VG5603_STBY) != VG5603_OK)&&(timeout<30)){ /* loop for consuming command*/
      CAMERA_Delay(100); /* wait for command consume*/
      timeout++;
    }
    timeout = 0;
    while((CAMERA_IO_Reada16d8(DeviceAddr, VG5603_SYS_FSM) != VG5603_SW_STREAMING)&&(timeout<30)){ /* loop for streaming fsm*/
      CAMERA_Delay(100); /* wait for steaming state */
      timeout++;
    }
    if ((timeout==30) && (error == VG5603_OK)){
      /*remove command potentially no  consumed*/
      CAMERA_IO_Writea16d8(DeviceAddr, VG5603_STBY, 0x0);
      error = VG5603_SW_STREAMING_KO;/* we have not been able to put the vg5603 in streaming */
    }
  } else {
    error = VG5603_SW_STREAMING_KO;/* we have not been able to put the vg5603 in streaming because not in stby*/
  }
}

/**
* @brief  StopStream in the VG5603 camera.
* @param  DeviceAddr: Device address on communication Bus.
* @retval None
*/
void vg5603_StopStream(uint16_t DeviceAddr) {
  uint8_t timeout = 0;
  if (CAMERA_IO_Reada16d8(DeviceAddr, VG5603_SYS_FSM) == VG5603_SW_STREAMING) { /* Must be in STREAMING*/
    CAMERA_IO_Writea16d8(DeviceAddr, VG5603_STREAMING, 0x1); /*  1 stop stream*/
    while((CAMERA_IO_Reada16d8(DeviceAddr, VG5603_STREAMING) != VG5603_OK)&&(timeout<30)){ /* loop for streaming fsm 4*/
      CAMERA_Delay(100); /* wait for stop*/
      timeout++;
    }
    timeout = 0;
    while((CAMERA_IO_Reada16d8(DeviceAddr, VG5603_SYS_FSM) != VG5603_SW_STDBY)&&(timeout<30)){ /* loop for streaming fsm*/
      CAMERA_Delay(100); /* wait for standBy state */
      timeout++;
    }
    if ((timeout==30) && (error == VG5603_OK)){
      error = VG5603_SW_STDBY_KO;
    }
  } else {
    error = VG5603_SW_STDBY_KO;
  }
}

/**
* @brief  Return the VG5603 Camera driver status (error).
* @param  none
* @retval the VG5603 error driver status (see values in .h)
*/
uint16_t vg5603_GetStatus(void) {
  return error;
}

/**
* @brief  Read the VG5603 Camera identifier.
* @param  DeviceAddr: Device address on communication Bus.
* @retval the VG5603 ID
*/
uint16_t vg5603_ReadID(uint16_t DeviceAddr) {

  /* Initialize I2C */
  CAMERA_IO_Init();
  /*CAMERA_Delay(100);*/
  /* Get the camera ID */
  /* work even without clock ! */
  return vg5603_ReadReg(DeviceAddr, VG5603_INFO_CHIPID_LSB);
}

/**
* @brief  Initializes the VG5603 CAMERA component.
* @param  DeviceAddr: Device address on communication Bus.
* @param  resolution: Camera resolution (see .h for supported resolutions)
* @retval None
* initialize i2c communication bus
* stop streaming if relevant
* check resolution in range
* set SW_STANDBY state
* apply common parameters look at .h
* apply resolution setup for all rois
* configure a test pattern (cross bar but transparent for image)
* configure mipiD02 for csi decoding to parallel
* start streaming
*/
void vg5603_Init(uint16_t DeviceAddr, uint32_t resolution) {

  uint8_t ret = 0; /* hold i2c read value*/

  /* Initialize I2C */
  CAMERA_IO_Init();

  /* try stop streaming in case driver ok and streaming (ease driver integration)*/
  ret = CAMERA_IO_Reada16d8(DeviceAddr, VG5603_SYS_FSM); /* SYS_FSM*/

  if ((ret == VG5603_SW_STREAMING)&&(error==VG5603_OK)) {
    vg5603_StopStream(DeviceAddr);
  }
  if (error == VG5603_OK) {
    if ((resolution == CAMERA_R320x240)    ||    /* Check if resolution is supported */
        (resolution == CAMERA_R160x120)    ||
          (resolution == CAMERA_R320x240B2)  ||
            (resolution == CAMERA_R320x240B4)  ||
              (resolution == CAMERA_R280x340B4)  ||
                (resolution == CAMERA_R480x272)    ||
                  (resolution == CAMERA_R480x272B2)  ||
                    (resolution == CAMERA_R512x404)    ||
                      (resolution == CAMERA_R540x404)    ||
                        (resolution == CAMERA_R540x404B2)  ||
                          (resolution == CAMERA_R640x480)    ||
                            (resolution == CAMERA_R640x480B2))
    {

      ret = apply_SW_STBY(DeviceAddr);

      /* Set common parameters for all resolutions */
      vg5603_WConfig(DeviceAddr, VG5603_Common, ARRAY_SIZE(VG5603_Common));
      cam_reg = vg5603_ReadReg(0x20, 0x0335);

      /* set the resolution and roi */
      vg5603_SetResolution(DeviceAddr, resolution);

      /* set the streaming mode */

      /*set a test pattern*/
      vg5603_WConfig(DeviceAddr, VG5603_TP, ARRAY_SIZE(VG5603_TP));

      /*push a correct exposition*/
      /*no need here since AE in init*/
      /*vg5603_ChangeExpo(DeviceAddr, 400); */

      /* push the mipid02 setup */
      vg5603_WConfig(0x28, VG5603_MIPI, ARRAY_SIZE(VG5603_MIPI));

      /**/
      vg5603_StartStream(DeviceAddr);

    } else {
      if (error == VG5603_OK) {
        error = VG5603_INVALID_RESOLUTION;
      }
    }
  }
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
