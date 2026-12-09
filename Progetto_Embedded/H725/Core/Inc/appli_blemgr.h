/**
  ******************************************************************************
  * @file    appli_blemgr.h
  * @author  System Research & Applications Team - Catania Lab.
  * @brief   Header for appli_blemgr.c module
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
#ifndef __APPLI_BLEMGR_H__
#define __APPLI_BLEMGR_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_exti.h"

/* Exported macro ------------------------------------------------------------*/
#define MCR_BLUEMS_F2I_1D(in, out_int, out_dec) {out_int = (int32_t)in; out_dec= (int32_t)((in-out_int)*10);};
#define MCR_BLUEMS_F2I_2D(in, out_int, out_dec) {out_int = (int32_t)in; out_dec= (int32_t)((in-out_int)*100);};

/* USER CODE BEGIN EM */
/* Private Macros -------------------------------------------------------------*/

/* Buffer size for BLE command parsing */
#define CMD_BUFFER_SIZE                 64

/* Default image size shared over BLE (in bytes) */
#define DEFAULT_IMAGE_SIZE              307200

/*Camera mode constants*/
#define CAMERA_MODE_SNAPSHOT            0
#define CAMERA_MODE_STREAMING           1
/*************** Debug Defines ******************/
#define SENSOR_DT_ENABLE_PRINTF

/* For enabling connection and notification subscriptions debug */
#define SENSOR_DT_DEBUG_CONNECTION

/* For enabling transmission for notified services (except for quaternions) */
#define SENSOR_DT_NOTIFY_TRAMISSION

/* Error codes */
#define BLEMGR_ERR_NOMEM       -1
#define BLEMGR_ERR_BLE_SEND    -2
#define BLEMGR_ERR_JSON        -3
#define BLEMGR_ERR_NO_DATA     -4
#define BLEMGR_ERR_BUSY        -5

/* Package Version only numbers 0->9 */
#define FW_VERSION_MAJOR '4'
#define FW_VERSION_MINOR '1'
#define FW_VERSION_PATCH '0'

/* Package Name */
#define BLE_FW_PACKAGENAME "X-CUBE-BLEMGR"

/* STM32 board type */
#define STM32_BOARD "STEVAL-ROBKIT1"

#ifdef SENSOR_DT_ENABLE_PRINTF
#define SENSOR_DT_PRINTF(...) printf(__VA_ARGS__)
#else /* SENSOR_DT_ENABLE_PRINTF */
#define SENSOR_DT_PRINTF(...)
#endif /* SENSOR_DT_ENABLE_PRINTF */

/* STM32 MCU_ID */
#define STM32_MCU_ID ((uint32_t *)0xE0042000)
/* USER CODE END EM */

/* Exported Variables --------------------------------------------------------*/
/* USER CODE BEGIN EV */
/* Add your exported variables here if needed */
/* USER CODE END EV */

/* Exported Functions Prototypes ----------------------------------------------*/
extern uint32_t appli_vd56g3_resolution_enum(uint32_t width, uint32_t height, uint32_t res_binning_factor);
/**
  * @brief  Initialize BLE manager module
  */
void mx_blemgr_init(void);

/**
  * @brief  BLE manager background process handler
  */
void mx_blemgr_process(void);

/**
  * @brief  Send battery info over BLE
  */
void ble_send_battery_info(void);

/**
* @brief  Encapsulate TOF data and set flag when done
* @param  p_dev Pointer to the TOF sensor configuration
* @retval int8_t status code
*/
int8_t appli_blemgr_prepare_tof_data(VL53L8CX_Configuration *p_dev);

/**
* @brief  Send encapsulated TOF data in chunks if data is ready, then cleanup
* @retval int8_t status code
*/
int8_t appli_blemgr_send_tof_data_if_ready(void);
/**
  * @brief  Send camera metadata formatted as JSON over BLE
  * @retval Status code (0 success, negative error)
  */
int8_t appli_blemgr_send_cam_metadata(void);

/**
  * @brief  Send camera raw data formatted as binary content over BLE
  * @retval Status code (0 success, negative error)
  */
int8_t appli_blemgr_send_cam_rawdata(uint32_t width, uint32_t height, uint8_t binning, uint8_t mode);
/**
  * @brief  Callback for write requests on robot movement BLE characteristic
  * @param  received_msg Pointer to received data buffer
  * @param  msg_length Length of received data
  */
void write_request_robot_movement_function(uint8_t* received_msg, uint32_t msg_length);

/**
  * @brief  Callback for write requests on odometry BLE characteristic
  * @param  received_msg Pointer to received data buffer
  * @param  msg_length Length of received data
  */
void write_request_odometry_function(uint8_t* received_msg, uint32_t msg_length);

/**
  * @brief  Poll TOF sensor data
  * @param  p_dev Pointer to TOF sensor configuration
  */
void APPLI_VL53L8CX_get_data_polling(VL53L8CX_Configuration *p_dev);

/**
 * @brief Starts the camera with the specified mode.
 * @param mode Operation mode for the camera (e.g., snapshot or continuous).
 *             Typically, use predefined constants like DCMI_MODE_SNAPSHOT or DCMI_MODE_CONTINUOUS.
 */
void BSP_VD56G3_Camera_Start(uint32_t mode);

/**
 * @brief Retrieves the image size in bytes for the specified camera resolution.
 * @param resolution Camera resolution enum value.
 * @return Size of the image buffer in bytes for the given resolution.
 */
uint32_t APPLI_VD56G3_GetSize(uint32_t resolution);

/* USER CODE END EV */
/* Functions Prototypes ------------------------------------------------------*/
void mx_blemgr_init(void);
void mx_blemgr_process(void);
int8_t appli_blemgr_send_tof_data(VL53L8CX_Configuration *p_dev);
void ble_send_battery_info(void);
/* Exported Functions --------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /*APPLI_BLEMGR_H */
