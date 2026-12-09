/**
******************************************************************************
* @file    vg5603.h
* @author  IMG Application Team
* @brief   This file contains all the functions prototypes for the vg5603.c
*          driver.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __VG5603_H
#define __VG5603_H

#ifdef __cplusplus
extern "C" {
#endif

  /* Includes ------------------------------------------------------------------*/
#include "camera.h"

  /** @addtogroup BSP
  * @{
  */

  /** @addtogroup Components
  * @{
  */

  /** @addtogroup vg5603
  * @{
  */

  /** @defgroup VG5603_Exported_Types
  * @{
  */

  /**
  * @}
  */

  /** @defgroup VG5603_Exported_Constants
  * @{
  */
  /**
  * @brief  VG5603 ID
  */

  /* base references values */
#define  VG5603_I2C                     ((uint16_t)0x20)
#define  VG5603_ID                      ((uint16_t)0x5603)
#define  VG5603_BASE_CLOCK              1000000000

  /**
  * @brief  VG5603 Registers
  */

  /*control registers location */
#define VG5603_BOOT                     ((uint16_t)0x0200)
#define VG5603_STDBY                    ((uint16_t)0x0201)
#define VG5603_STBY                     ((uint16_t)0x0201)
#define VG5603_STREAMING                ((uint16_t)0x0202)

  /*status registers location */
#define VG5603_INFO_CHIPID_LSB          ((uint16_t)0x0000)
#define VG5603_INFO_CHIPID_MSB          ((uint16_t)0x0001)
#define VG5603_DEVICE_REVISION          ((uint16_t)0x0002)
#define VG5603_SYS_FSM                  ((uint16_t)0x0028)
#define VG5603_BOOT_FSM                 ((uint16_t)0x0021)
#define VG5603_STREAMING_FSM            ((uint16_t)0x0022)
#define VG5603_ERROR_CODE               ((uint16_t)0x001C)
#define ST_VG5603_CLK_SYS_PLL_PREDIV    ((uint16_t)0x0044)
#define ST_VG5603_CLK_SYS_PLL_MULT      ((uint16_t)0x0045)
#define ST_VG5603_EXT_CLOCK             ((uint16_t)0x0034)

#define ST_APPLIED_COARSE_EXPOSURE      ((uint16_t)0x0064)
#define VG5603_APPLIED_ANALOG_GAIN      ((uint16_t)0x0068)
#define VG5603_STATUS_FRAME_LENGTH      ((uint16_t)0x0078)
#define VG5603_STATUS_LINE_LENGTH       ((uint16_t)0x0076)

  /*status state machine values */
#define VG5603_READY_TO_BOOT              ((uint8_t)0x01)
#define VG5603_SW_STDBY                   ((uint8_t)0x02)
#define VG5603_SW_STREAMING               ((uint8_t)0x03)
#define VG5603_NO_ERROR_CODE              ((uint8_t)0x00)

  /*registers values */
#define VG5603_PWL_BYPASS                    0x00
#define VG5603_PWL_DEFAULT                   0x01
#define VG5603_NOISL                         0x00
#define VG5603_ISL                           0x01
#define VG5603_AE                            0x00
#define VG5603_NOAE                          0x01
#define VG5603_NOF                           0x01
#define VG5603_OF                            0x02
#define VG5603_OF_ONLY                       0x00

#define NOFLIP       0
#define XFLIP        1
#define YFLIP        2
#define XYFLIP       3

  /*status and error management values */
#define VG5603_OK                         ((uint8_t)0x0)
#define VG5603_SW_STDBY_KO                ((uint8_t)0x2)
#define VG5603_ERROR_CODE_KO              ((uint8_t)0x3)
#define VG5603_INVALID_RESOLUTION         ((uint8_t)0x6)
#define VG5603_INVALID_EXPOSITION         ((uint8_t)0x7)
#define VG5603_SW_STREAMING_KO            ((uint8_t)0x8)
#define VG5603_SW_STANDBY_TIMEOUT         ((uint8_t)0x9)
#define VG5603_INCORRECT_REV              ((uint8_t)0xA)

  /*reference registers values*/
#define VG5603_DEFAULT_CLK_SYS_PLL_MULT   ((uint8_t)0x28)
#define VG5603_FRAME_LEN_MIN                    1188
#define VG5603_FRAME_LEN_PEDESTAL               1266
#define VG5603_MIN_EXPO                 ((uint16_t)10)
#define VG5603_MAX_EXPO                 ((uint16_t)3000)
#define VG5603_REV_FB              	((uint16_t)0x31)

  /*demo values remove ? */
#define VG5603_SCALE_EXPO                       5
#define VG5603_TRESHOLD_EXPO                    120
#define VG5603_TRESHOLD_EXPO2                   600
#define EXPO_PAS                                10
#define EXPO_BASE                               400

  /*FOX Array SIZE values*/
#define VG5603_XSIZE           1124
#define VG5603_YSIZE           1364

  /* --------setup---------------------*/
  /* VT TIMING scan array location*/
#define VG5603_XSTART         0x0304
#define VG5603_XEND           0x0306
#define VG5603_YSTART         0x045A
#define VG5603_YEND           0x045C

  /*------------OUT_ROI--------------*/
#define VG5603_OUT_ROI_X_START 0x45E
#define VG5603_OUT_ROI_X_END   0x460
#define VG5603_OUT_ROI_Y_START 0x462
#define VG5603_OUT_ROI_Y_END   0x464

  /*----------------AE ROI----------------------*/
#define VG5603_AE_ROI_START_H  0x432
#define VG5603_AE_ROI_END_H    0x436
#define VG5603_AE_ROI_START_V  0x434
#define VG5603_AE_ROI_END_V    0x438

  //----------------OF ROI--------------------------------------
#define VG5603_OF_ROI_START_X  0x482
#define VG5603_OF_ROI_END_X    0x484
#define VG5603_OF_ROI_START_Y  0x486
#define VG5603_OF_ROI_END_Y    0x488

  //testpattern control location
#define VG5603_PATGEN_CTRL           0x0400
#define VG5603_PATGEN_CURSOR_H       0x0404
#define VG5603_PATGEN_CURSOR_V       0x0408

  //control location
#define VG5603_EXT_CLOCK             0x0220
#define VG5603_CLK_PLL_PREDIV        0x0224
#define VG5603_CLK_SYS_PLL_MULT      0x0226
#define VG5603_VT_CLK_DIV            0x0227
#define VG5603_ORIENTATION           0x0302

#define VG5603_FORMAT_CTRL           0x030A
#define VG5603_OIF_IMG_CTRL          0x030F
#define VG5603_OIF_ISL_CTRL          0x0310
#define VG5603_OIF_OF_CTRL           0x0311
#define VG5603_OIF_CSI_BITRATE       0x0312
#define VG5603_ISL_CTRL              0x0333
#define VG5603_OF_CTRL               0x0335
#define OF_ROI_X_START               VG5603_OF_ROI_START_X
#define OF_ROI_Y_START               VG5603_OF_ROI_START_Y
#define VG5603_AE_CTRL               0x044C
#define VG56G3_BINNING               0x047E // was 48E

  // exposure manual control
#define VG5603_COARSE_EXPOSURE       0x044E

#define VG5603_ANALOG_GAIN           0x0508
#define VG5603_FRAME_LENGTH          0x0458
#define VG5603_LINE_LENGTH           0x0300

#define DEVICE_OF_SKIP_FRAMES				0x0478
#define DEVICE_OF_FAST_INIT_THRESHOLD			0x047a
#define DEVICE_OF_FAST_CORNER_VAL			0x047c
#define DEVICE_OF_SPATIALFILTER_POINTSLIMIT		0x047d
#define DEVICE_OF_HAMMING_THRESHOLD			0x047f
#define DEVICE_OF_HAMMING_DISP_THRESHOLD		0x0480

#define DEVICE_EXP_COARSE_INTG_MARGIN			0x0946
#define DEVICE_OF_INTERLEAVED				0x095d
#define DEVICE_OF_MIN_FAST_THRESHOLD			0x0965
#define DEVICE_OF_TARGET_BRIEF_DESCRIPTORS		0x0966
#define DEVICE_OF_MAX_FAST_THRESHOLD			0x0968
#define DEVICE_OF_PACKET_SIZE				0x0974
#define DEVICE_OF_MAX_BRIEF_DESCRIPTORS			0x0980
#define BRIEF_MAX_DESCRIPTORS                           0x0966

  /* configuration functions values*/
  /*also part of camera.h for ODE  */
#define CAMERA_CONTRAST_BRIGHTNESS      0x00   /* Camera contrast brightness features  */
#define CAMERA_BLACK_WHITE              0x01   /* Camera black white feature           */
#define CAMERA_COLOR_EFFECT             0x03   /* Camera color effect feature          */
#define CAMERA_START_STREAMING          0x04   /* Camera color effect feature          */
#define CAMERA_STOP_STREAMING           0x05   /* Camera color effect feature          */
#define CAMERA_SET_RESOLUTION           0x06   /* Camera color effect feature          */
#define CAMERA_CHANGE_EXPO              0x07   /* Camera color effect feature          */
#define CAMERA_READ_REG                 0x08   /* Camera color effect feature          */
#define CAMERA_CHANGE_LDR               0x09
#define CAMERA_TOGGLE_AE                0x0A
#define CAMERA_CHANGE_AG                0x0B
#define CAMERA_TOGGLE_ISL               0x0C
#define CAMERA_TOGGLE_OF                0x0D
#define CAMERA_CHANGE_DEFAULT_CLK_SYS_PLL_MULT 0x0E

  /*supported resolutions in demo*/
#define CAMERA_R160x120                 0x00   /**/

#define CAMERA_R320x240                 0x01   /* QVGA Resolution        QVGA capture   */
#define CAMERA_R320x240B2               0x04   /* VGA Resolution bx2     QVGA capture   */
  /* 640X480 in sensor*/
#define CAMERA_R320x240B4               0x05   /* UGA Resolution bx4     QVGA capture   */
  /* 1280X960 in sensor*/

#define CAMERA_R512x404                 0x0B   /* XGA Resolution         XGA capture    */

#define CAMERA_R540x404                 0x06   /* XGA Resolution         XGA capture    */
#define CAMERA_R540x404B2               0x07   /* XGA Resolution         XGA capture    */
  /* 1080X808 in sensor*/

#define CAMERA_R640x480                 0x03   /* VGA Resolution         VGA capture    */
#define CAMERA_R640x480B2               0x08   /* UVGA Resolution bx2    VGA capture    */
  /* 1280X960 in sensor*/

#define CAMERA_R480x272                 0x02   /* 480x272 bx0     capture    */
#define CAMERA_R480x272B2               0x09   /* 480x272 bx2     capture    */
  /* 960X544 in sensor*/
#define CAMERA_R800x480                 0x0A

#define CAMERA_R280x340B4               0x0C   /*280x340 bx4 capture*/
  /** @defgroup VG5603_Exported_Functions
  * @{
  */
  /*API*/
  uint16_t    vg5603_ReadID(uint16_t DeviceAddr);
  void        vg5603_Init(uint16_t DeviceAddr, uint32_t resolution);
  void        vg5603_Config(uint16_t DeviceAddr, uint32_t feature, uint32_t value, uint32_t BR_value);
  uint16_t    vg5603_GetStatus(void);
  uint16_t    vg5603_ReadReg(uint16_t DeviceAddr, uint16_t Reg);
  void        vg5603_WriteReg(uint16_t DeviceAddr, uint16_t Reg , uint16_t Value);

  /*Not API*/
  void        vg5603_StartStream(uint16_t DeviceAddr);
  void        vg5603_StopStream(uint16_t DeviceAddr);
  void        vg5603_ChangeAG(uint16_t DeviceAddr, uint16_t Value);
  void        vg5603_toggle_AE(uint16_t DeviceAddr);
  void        vg5603_toggle_ISL(uint16_t DeviceAddr);
  void        vg5603_toggle_OF(uint16_t DeviceAddr);
  void        vg5603_SetClockMult(uint8_t value);
  void        vg5603_WriteROI (uint16_t DeviceAddr, uint16_t x, uint16_t y);
  void        vg5603_WriteOFROI (uint16_t DeviceAddr, uint16_t x, uint16_t y);

  /*function supplied by environment*/
  uint8_t  apply_SW_STBY(uint16_t DeviceAddr);
  void     CAMERA_IO_Init(void);
  void     CAMERA_IO_Writea16d8(uint8_t addr, uint16_t reg, uint8_t value);
  uint8_t  CAMERA_IO_Reada16d8(uint8_t addr, uint16_t reg);
  void     CAMERA_IO_Writea16d16(uint8_t addr, uint16_t reg, uint16_t value);
  uint16_t CAMERA_IO_Reada16d16(uint8_t addr, uint16_t reg);
  void     CAMERA_Delay(uint32_t delay);

  /* CAMERA driver structure */
  extern CAMERA_DrvTypeDef   vg5603_drv;

  /**
  * @}
  */
#ifdef __cplusplus
}
#endif

#endif /* __VG5603_H */
/**
* @}
*/

/**
* @}
*/

/**
* @}
*/

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
