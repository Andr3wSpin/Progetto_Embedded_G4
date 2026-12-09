/**
  ******************************************************************************
  * @file    ble_scene_description.h
  * @author  SRA Application Team
  * @brief   Robot Scene Description service APIs.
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
#ifndef _BLE_SCENE_DESCRIPTION_H_
#define _BLE_SCENE_DESCRIPTION_H_

#ifdef __cplusplus
extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include "ble_manager.h"
/* Exported Defines ----------------------------------------------------------*/
  #ifndef DEFAULT_NOTIFICATION_CHAR_LEN
#define DEFAULT_NOTIFICATION_CHAR_LEN  220U
#define DEFAULT_SD_NOTIFY_CHAR_LEN  210U
#endif /* DEFAULT_NOTIFICATION_CHAR_LEN */

/* PnP-Like commands codes*/
/*CMD TYPE*/
#define SCENE_DESCRIPTION_CMD_GET                               (uint8_t)(0x10)
#define SCENE_DESCRIPTION_CMD_GET_CMD_SET                       (uint8_t)(0x20)
#define SCENE_DESCRIPTION_CMD_GET_CMD_UPDATE_DEVICE             (uint8_t)(0x21)
#define SCENE_DESCRIPTION_CMD_GET_CMD_COMMAND                   (uint8_t)(0x30)
#define SCENE_DESCRIPTION_CMD_GET_CMD_SYSTEM_CONFIG             (uint8_t)(0x40)
#define SCENE_DESCRIPTION_CMD_GET_CMD_SYSTEM_INFO               (uint8_t)(0x50)
#define SCENE_DESCRIPTION_CMD_GET_CMD_COMPUTE_STREAM_IDS        (uint8_t)(0x60)
#define SCENE_DESCRIPTION_CMD_GET_CMD_ERROR                     (uint8_t)(0x70)
/* Exported typedef --------------------------------------------------------- */

/* Exported Variables ------------------------------------------------------- */

/* Exported functions ------------------------------------------------------- */

/**
  * @brief  Init Scene Description service
  * @param  None
  * @retval ble_char_object_t* ble_char_pointer: Data structure pointer for Scene Description service
  */
extern ble_char_object_t *ble_init_scene_description_service(void);
/**
  * @brief  Update the Scene Description Characteristic with the provided buffer.
  * @param  buffer: Pointer to the data buffer containing the scene description.
  * @param  len: Length of the data buffer.
  * @retval ble_status_t: Status of the characteristic update operation.
  */
extern ble_status_t ble_scene_description_update(uint8_t *buffer, uint32_t len);

/**
  * @brief  SceneDescription Set Max Char Length
  * @param  uint16_t max_char_length
  * @retval none
  */
extern void ble_scene_description_set_max_char_length(uint16_t max_char_length);

/**
  * @brief  SceneDescription Get Max Char Length
  * @param  None
  * @retval uint16_t max_char_length
  */
extern uint16_t ble_scene_description_get_max_char_length(void);

/**
  * @brief  SceneDescription Reset Status
  * @param  Nones
  * @retval None
  */
extern void ble_scene_description_rseset(void);
#ifdef __cplusplus
}
#endif

/************************************************************
  * Callback function prototype to manage the notify events *
  ***********************************************************/
extern void notify_event_scene_description(ble_notify_event_t event);
#endif /* _BLE_SCENE_DESCRIPTION_H_ */

