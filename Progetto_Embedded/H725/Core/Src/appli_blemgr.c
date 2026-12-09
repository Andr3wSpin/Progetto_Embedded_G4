/**
******************************************************************************
* @file    appli_blemgr.c
* @author  SRA Application Team
* @brief   This file provides code for the blemgr application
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

/** @addtogroup MAIN_GROUP APPLICATION
* @{
*/

/** @defgroup USER
* @brief
* @{
*/


/* Global variables ----------------------------------------------------------*/
extern I2C_HandleTypeDef hi2c3;
extern VL53L8CX_ResultsData Results;
extern ROBO_ModeTypeDef ROBO_Mode;
extern VL53L8CX_Configuration Dev;
extern uint32_t g_CameraResolution[];
extern int32_t g_CameraResIndex;
extern uint8_t RxData[MAX_UART_MSG];
extern osSemaphoreId_t Camera_data_readyHandle;
extern osMutexId_t BLETickSemaphoreHandle;
bool enable_obstacle = false;
bool enable_object = false;
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint32_t JSON_len_command_wTP				= 0;
uint8_t  *JSON_string_command_wTP			= NULL;
int8_t 	 ble_connection_attempt 			= BLE_DISABLE;
static   volatile bool robot_movement_enabled           = FALSE;
volatile bool odometry_enabled                          = FALSE;
volatile bool scene_description_enabled                 = FALSE;
volatile bool send_acc_gyro_mag                         = FALSE;
static   volatile uint8_t robot_movement_status         = 0;
static   volatile uint8_t odometry_status               = 0;
volatile uint32_t send_battery_info                     = 0;
volatile bool tof_data_ready_flag                       = FALSE;
static char *encapsulated_tof_data                      = NULL;
static uint32_t encapsulated_tof_data_len               = 0;
/*Control variables for camera BLE operations*/
volatile bool camera_metadata_send_flag                 = FALSE;
volatile bool camera_rawdata_send_flag                  = FALSE;
volatile uint32_t camera_width                          = 0;
volatile uint32_t camera_height                         = 0;
volatile uint8_t camera_binning                         = 1;
volatile uint8_t camera_mode                            = CAMERA_MODE_SNAPSHOT;
volatile bool cam_metadata_received                     = FALSE;
/* Private function prototypes -----------------------------------------------*/

/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Initializes BLE Module
* @param  None
* @retval None
*/
void mx_blemgr_init(void)
{
  TRACE_I(TF_BLE, "%s:"
          "Version %c.%c.%c\r\n",
          FW_PACKAGENAME,
          FW_VERSION_MAJOR, FW_VERSION_MINOR, FW_VERSION_PATCH);

  /* Initialize the BlueNRG stack and services */
  bluetooth_init();
}


/**
* @brief  BLEMGR background task
* @param  None
* @retval None
*/
void mx_blemgr_process(void)
{
  /* handle BLE event */
  hci_user_evt_proc();
  /* Process of the BLEMGR application */
  if (set_connectable)
  {
    set_connectable = FALSE;
    set_connectable_ble();
  }
  /* Wait next event */
  __WFI();
}


/**
* @brief  This function is called when there is a BLE Connection Complete event.
* @param  uint16_t ConnectionHandle
* @param  uint8_t Address_Type
* @param  uint8_t addr[6]
* @retval None
*/
void connection_completed_function(uint16_t ConnectionHandle, uint8_t Address_Type, uint8_t addr[6])
{
  JSON_string_command_wTP = NULL;
  /*All sensor data available for transmission over BLE*/
  robot_movement_status = TRUE;

  /*BLE connection complete event*/
  TRACE_I(TF_BLE,"Call to ConnectionCompletedFunction\r\n");
  BSP_LED_On(LED_YELLOW);
  HAL_Delay(DELAY_MS_100);
  ble_connection_attempt = BLE_ENABLE;
}

/**
* @brief  This function is called when the peer device get disconnected.
* @param  None
* @retval None
*/
void disconnection_completed_function(void)
{
  /*Expect no string to send using JSON after disconnection*/
  JSON_string_command_wTP = NULL;

  /*All sensor data transmission stopped*/
  robot_movement_status = FALSE;
  send_acc_gyro_mag = FALSE;
  send_battery_info = FALSE;
  scene_description_enabled = FALSE;
  odometry_enabled = FALSE;

  /*After app disconnection, robot stopped*/
  ROBO_Mode = ROBO_IDLE;
  MTR_CTRL_SendCommand_UART("stop_motors", sizeof("stop_motors"));
  TRACE_I(TF_BLE,"Call to DisconnectionCompletedFunction\r\n");
  BSP_LED_Off(LED_YELLOW);
  HAL_Delay(DELAY_MS_100);
  ble_connection_attempt = BLE_DISABLE;

}

/***************************************************************************
* Battery Feature *
**************************************************************************/
/**
* @brief  Callback Function for Un/Subscription Battery Feature
* @param  ble_notify_event_t Event Sub/Unsub
* @retval None
*/
void notify_event_battery(ble_notify_event_t Event)
{
  /* Battery Feature */
  if (Event == BLE_NOTIFY_SUB)
  {
    send_battery_info = TRUE;
    TRACE_I(TF_BLE, "Battery feature enabled");
  }

  else if (Event == BLE_NOTIFY_UNSUB)
  {
    send_battery_info = FALSE;
  }
}

/**
* @brief  Send Battery Info Data (Voltage/Current/Soc) to BLE
* @param  None
* @retval None
*/
void ble_send_battery_info(void)
{
  float batt_volt = 0;
  uint32_t BatteryLevel = 0;
  int32_t Current = 0;
  uint32_t Status = 0x04; /* Unknown */

  /* Using ADC to get the battery voltage */
  batt_volt = BSP_Battery_State();
  TRACE_I(TF_BLE, "Battery Voltage: %d.%02d \n\r",
          (int)batt_volt, (int)((batt_volt - (int)batt_volt) * 100));

  batt_volt = batt_volt * 1000;

  BLE_ACI_PROTECTED(ble_battery_update(BatteryLevel, (uint32_t)batt_volt, Current, Status));
}
/***************************************************************************
* Inertial Feature *
**************************************************************************/
/**
* @brief  Callback Function for Un/Subscription Inertial Feature
* @param  ble_notify_event_t Event Sub/Unsub
* @retval None
*/
void notify_event_inertial(ble_notify_event_t Event)
{
  if (Event == BLE_NOTIFY_SUB)
  {
    send_acc_gyro_mag = TRUE;
  }
  else if (Event == BLE_NOTIFY_UNSUB)
  {
    send_acc_gyro_mag = FALSE;
  }
}
/***************************************************************************
* Robot Movement Feature *
**************************************************************************/
/**
* @brief  Callback Function for Un/Subscription Robot Movement Feature
* @param  ble_notify_event_t Event Sub/Unsub
* @retval None
*/
void notify_event_robot_movement(ble_notify_event_t Event)
{
  /* Robot Movement Features */
  if (Event == BLE_NOTIFY_SUB)
  {
    robot_movement_enabled = TRUE;
    TRACE_I(TF_BLE, "Robot Movement feature enabled");
  }

  if (Event == BLE_NOTIFY_UNSUB)
  {
    robot_movement_enabled = FALSE;
  }
}

/**
* @brief  Callback called when there is a write on Robot Movement feature
* @param  uint8_t* received_msg received message
* @param  uint8_t msg_length message length
* @retval None
*/
void write_request_robot_movement_function(uint8_t* received_msg, uint32_t msg_length)
{
  MTR_CTRL_DataParsing(received_msg, msg_length);
  /* Update the Robot movement feature */
  if (robot_movement_enabled)
  {
    /*Add implementation here*/
  }
}
/***************************************************************************
* Scene Description Feature *
**************************************************************************/
/**
* @brief  Callback Function for Un/Subscription Robot Movement Feature
* @param  ble_notify_event_t Event Sub/Unsub
* @retval None
*/
void notify_event_scene_description(ble_notify_event_t Event)
{
  /* Robot Movement Features */
  if (Event == BLE_NOTIFY_SUB)
  {
    scene_description_enabled = TRUE;
    TRACE_I(TF_BLE, "Scene Description feature enabled");
  }

  if (Event == BLE_NOTIFY_UNSUB)
  {
    scene_description_enabled = FALSE;
  }
}

/**
* @brief  Callback called when there is a write on Scene Description feature
* @param  uint8_t* received_msg received message
* @param  uint8_t msg_length message length
* @retval None
*/
void write_request_scene_description_function(uint8_t* received_msg, uint32_t msg_length)
{
  char cmd_buffer[CMD_BUFFER_SIZE] = {NUMBER_0};
  uint32_t width, height = NUMBER_0;
  uint8_t binning = NUMBER_1;
  uint32_t copy_len = (msg_length < (CMD_BUFFER_SIZE - NUMBER_1)) ? msg_length : (CMD_BUFFER_SIZE - NUMBER_1);

  /* Copy received message to local buffer and null-terminate to prevent overflow */
  memcpy(cmd_buffer, received_msg, copy_len);
  cmd_buffer[copy_len] = '\0';

  /* Debug print received command */
  TRACE_I(TF_BLE, "Received BLE command: %s\n", cmd_buffer);

  /* Check for get_cam_metadata command */
  if (strncmp(cmd_buffer, "get_cam_metadata", NUMBER_16) == NUMBER_0)
  {
    /* Prevent duplicate metadata response */
    if (cam_metadata_received)
    {
      TRACE_E(TF_BLE, "Camera meta data command received and responsed already, ignore duplication\n");
      return;
    }
    TRACE_I(TF_BLE, "Received command: get_cam_metadata\n");

    /* Set flag and release semaphore for camera task to send metadata */
    camera_metadata_send_flag = TRUE;
    osSemaphoreRelease(Camera_data_readyHandle);
  }
  /* Check for get_cam_rawdata command prefix */
  else if (strncmp(cmd_buffer, "get_cam_rawdata(", NUMBER_16) == NUMBER_0)
  {
    /* Ensure metadata was sent before raw data */
    if (!cam_metadata_received)
    {
      TRACE_E(TF_GENERIC, "Error: Raw data command received before metadata - sequence error\n");
      return;
    }
    else
    {
      /* Parse resolution parameters from command string */
      int32_t parsed = sscanf(cmd_buffer, "get_cam_rawdata(%lu,%lu,%hhu)", &width, &height, &binning);

      if (parsed == NUMBER_3)
      {
        TRACE_I(TF_BLE, "Parsed get_cam_rawdata command: width=%u, height=%u, binning=%u\n", width, height, binning);

        /* Set parameters and flag, then release semaphore for camera task to send raw data */
        camera_width = width;
        camera_height = height;
        camera_binning = binning;
        camera_mode = CAMERA_MODE_SNAPSHOT; /* Set the mode as needed */
        camera_rawdata_send_flag = TRUE;
        osSemaphoreRelease(Camera_data_readyHandle);
      }
      else
      {
        TRACE_E(TF_BLE, "Invalid get_cam_rawdata command format\n");
      }
    }
  }
  else if (strstr(cmd_buffer, "sceneDescriptorConfigCommand") != NULL)
  {
    TRACE_I(TF_BLE, "Received command: sceneDescriptorConfigCommand\n");

    /*Reset all flags to false initially*/
    enable_obstacle = false;
    enable_object = false;

    /*Find the start of the params array*/
    char* params_start = strstr(cmd_buffer, "\"params\"");
    if (params_start != NULL)
    {
      /*Find the opening bracket '[' of params array*/
      char* array_start = strchr(params_start, '[');
      if (array_start != NULL)
      {
        /*Find the closing bracket ']' of params array*/
        char* array_end = strchr(array_start, ']');
        if (array_end != NULL)
        {
          /*Extract substring containing params array content*/
          size_t params_len = array_end - array_start - NUMBER_1;
          if (params_len > 0 && params_len < CMD_BUFFER_SIZE)
          {
            char params_content[CMD_BUFFER_SIZE] = {NUMBER_0};
            strncpy(params_content, array_start + NUMBER_1, params_len);
            params_content[params_len] = '\0';

            /*Parse keys and set flags*/
            if (strstr(params_content, "\"obstacle\": 1") != NULL)
              enable_obstacle = true;

            if (strstr(params_content, "\"object\": 1") != NULL)
              enable_object = true;
          }
          else
          {
            TRACE_E(TF_BLE, "Empty or too large params array in sceneDescriptorConfigCommand\n");
          }
        }
        else
        {
          TRACE_E(TF_BLE, "Malformed sceneDescriptorConfigCommand: missing closing ']' for params\n");
        }
      }
      else
      {
        TRACE_E(TF_BLE, "Malformed sceneDescriptorConfigCommand: missing '[' for params\n");
      }
    }
    else
    {
      /* Unknown command received */
      TRACE_E(TF_GENERIC, "Unknown command received: %s\n", cmd_buffer);
    }
  }
}
/**
* @brief  Encapsulate TOF data and set flag when done
* @param  p_dev Pointer to the TOF sensor configuration
* @retval int8_t status code
*/
int8_t appli_blemgr_prepare_tof_data(VL53L8CX_Configuration *p_dev)
{
  int8_t ret = BLE_STATUS_SUCCESS;
  if (tof_data_ready_flag) {
    /*Previous data not sent yet, skip preparation to avoid overwrite*/
    return BLEMGR_ERR_BUSY;
  }
  JSON_Value *tempJSON = NULL;
  JSON_Object *tempJSON_Obj = NULL;
  JSON_Value *tof_zones_value = NULL;
  JSON_Array *tof_zones_array = NULL;
  JSON_Value *zone_value = NULL;
  JSON_Array *zone_array = NULL;

  char *JSON_string_command = NULL;
  uint32_t JSON_size = 0;
  int32_t MaxLengthMinus1 = 0;
  uint32_t length_wTP = 0;

  /* Update TOF sensor data */
  APPLI_VL53L8CX_get_data_polling(p_dev);

  /* Initialize root JSON object */
  tempJSON = json_value_init_object();
  if (tempJSON == NULL)
  {
    TRACE_E(TF_GENERIC, "Failed to allocate JSON object\n");
    return BLEMGR_ERR_NOMEM;
  }
  tempJSON_Obj = json_value_get_object(tempJSON);

  /* Initialize JSON array for TOF zones */
  tof_zones_value = json_value_init_array();
  if (tof_zones_value == NULL)
  {
    TRACE_E(TF_GENERIC, "Failed to allocate JSON array\n");
    json_value_free(tempJSON);
    return BLEMGR_ERR_NOMEM;
  }
  tof_zones_array = json_value_get_array(tof_zones_value);

  /* Build 8x8 TOF zones array */
  for (uint32_t i = 0; i < 8; i++)
  {
    zone_value = json_value_init_array();
    if (zone_value == NULL)
    {
      TRACE_E(TF_GENERIC, "Failed to allocate zone JSON array\n");
      ret = BLEMGR_ERR_NOMEM;
      goto cleanup;
    }
    zone_array = json_value_get_array(zone_value);

    for (uint32_t j = 0; j < 8; j++)
    {
      int32_t distance = abs(Results.distance_mm[i * 8 + j]);

      if (json_array_append_number(zone_array, (double)distance) != JSONSuccess)
      {
        TRACE_E(TF_GENERIC, "Failed to append distance at j: %lu\r\n", j);
        json_value_free(zone_value);
        ret = BLEMGR_ERR_JSON;
        goto cleanup;
      }
    }

    if (json_array_append_value(tof_zones_array, zone_value) != JSONSuccess)
    {
      TRACE_E(TF_GENERIC, "Failed to append zone array\r\n");
      json_value_free(zone_value);
      ret = BLEMGR_ERR_JSON;
      goto cleanup;
    }
  }

  if (json_object_set_value(tempJSON_Obj, "tof_zones", tof_zones_value) != JSONSuccess)
  {
    TRACE_E(TF_GENERIC, "Failed to append tof_zones\r\n");
    ret = BLEMGR_ERR_JSON;
    goto cleanup;
  }

  /* Serialize JSON object */
  JSON_string_command = json_serialize_to_string(tempJSON);
  if (JSON_string_command == NULL)
  {
    TRACE_E(TF_GENERIC, "Failed to serialize JSON\n");
    ret = BLEMGR_ERR_JSON;
    goto cleanup;
  }
  JSON_size = strlen(JSON_string_command);

  TRACE_I(TF_BLE, "JSON String Command: %s\n", JSON_string_command);

  /* Calculate buffer size for transport protocol encapsulation */
  MaxLengthMinus1 = DEFAULT_NOTIFICATION_CHAR_LEN - 1;
  length_wTP = (JSON_size % MaxLengthMinus1 == 0) ?
    (JSON_size / MaxLengthMinus1 + JSON_size) :
    (JSON_size / MaxLengthMinus1 + 1 + JSON_size);

    /* Allocate buffer for encapsulated JSON */
    encapsulated_tof_data = BLE_MALLOC_FUNCTION(sizeof(uint8_t) * length_wTP);
    if (encapsulated_tof_data == NULL)
    {
      TRACE_E(TF_GENERIC, "Memory allocation failed for encapsulated JSON\n");
      ret = BLEMGR_ERR_NOMEM;
      goto cleanup_json_string;
    }

    /* Encapsulate JSON string for BLE transmission */
    encapsulated_tof_data_len = ble_command_tp_encapsulate((uint8_t *)encapsulated_tof_data,
                                                           (uint8_t *)JSON_string_command,
                                                           JSON_size,
                                                           DEFAULT_SD_NOTIFY_CHAR_LEN);

    /* Set flag indicating data is ready */
    tof_data_ready_flag = true;

cleanup_json_string:
  BLE_FREE_FUNCTION(JSON_string_command);

cleanup:
  json_value_free(tempJSON);
  return ret;
}

/**
* @brief  Send encapsulated TOF data in chunks if data is ready, then cleanup
* @retval int8_t status code
*/
int8_t appli_blemgr_send_tof_data_if_ready(void)
{
  int8_t ret = BLE_STATUS_SUCCESS;

  if (!tof_data_ready_flag || encapsulated_tof_data == NULL)
  {
    TRACE_I(TF_BLE, "No TOF data ready to send\n");
    return BLEMGR_ERR_NO_DATA;
  }

  uint32_t offset = 0;

  while (offset < encapsulated_tof_data_len)
  {
    uint32_t chunk = MIN(DEFAULT_SD_NOTIFY_CHAR_LEN, encapsulated_tof_data_len - offset);
    BLE_ACI_PROTECTED(ret = ble_scene_description_update((uint8_t *)(encapsulated_tof_data + offset), chunk));
    if (ret != BLE_STATUS_SUCCESS)
    {
      TRACE_E(TF_GENERIC, "Failed to send TOF data chunk over BLE\n");
      ret = BLEMGR_ERR_BLE_SEND;
      break;
    }

    BLE_MANAGER_DELAY(DELAY_MS_20);
    offset += chunk;
  }

  /* Cleanup */
  BLE_FREE_FUNCTION(encapsulated_tof_data);
  encapsulated_tof_data = NULL;
  encapsulated_tof_data_len = 0;
  tof_data_ready_flag = false;

  TRACE_I(TF_BLE, "TOF data sent and resources cleaned up\n");

  return ret;
}
/**
* @brief  Format Camera meta data into the required format and send using BLE
* @param
* @retval None
*/
int8_t appli_blemgr_send_cam_metadata(void)
{
  int8_t ret = BLE_STATUS_SUCCESS;

  /* Create root object */
  JSON_Value *rootJSON = json_value_init_object();
  if (rootJSON == NULL)
  {
    TRACE_E(TF_BLE, "Failed to allocate root JSON object\n");
    return BLEMGR_ERR_NOMEM;
  }
  JSON_Object *rootObj = json_value_get_object(rootJSON);

  /* Create camera metadata object */
  JSON_Value *metaJSON = json_value_init_object();
  if (metaJSON == NULL)
  {
    TRACE_E(TF_BLE, "Failed to allocate camera metadata JSON object\n");
    json_value_free(rootJSON);
    return BLEMGR_ERR_NOMEM;
  }
  JSON_Object *metaObj = json_value_get_object(metaJSON);

  json_object_set_string(metaObj, "type", "camera");
  json_object_set_string(metaObj, "default_res", "640x480");

  /* Create available_res array */
  JSON_Value *avail_res_val = json_value_init_array();
  if (avail_res_val == NULL)
  {
    TRACE_E(TF_BLE, "Failed to allocate available_res JSON array\n");
    json_value_free(metaJSON);
    json_value_free(rootJSON);
    return BLEMGR_ERR_NOMEM;
  }
  JSON_Array *avail_res_arr = json_value_get_array(avail_res_val);

  if (json_array_append_string(avail_res_arr, "160x120") != JSONSuccess ||
      json_array_append_string(avail_res_arr, "320x240") != JSONSuccess ||
        json_array_append_string(avail_res_arr, "280x340B4") != JSONSuccess ||
          json_array_append_string(avail_res_arr, "640x480") != JSONSuccess ||
            json_array_append_string(avail_res_arr, "640x480B2") != JSONSuccess)
  {
    TRACE_E(TF_BLE, "Failed to append available resolutions\n");
    json_value_free(avail_res_val);
    json_value_free(metaJSON);
    json_value_free(rootJSON);
    return BLEMGR_ERR_JSON;
  }

  if (json_object_set_value(metaObj, "available_res", avail_res_val) != JSONSuccess)
  {
    TRACE_E(TF_BLE, "Failed to set available_res array\n");
    json_value_free(avail_res_val);
    json_value_free(metaJSON);
    json_value_free(rootJSON);
    return BLEMGR_ERR_JSON;
  }

  json_object_set_number(metaObj, "default_image_size", DEFAULT_IMAGE_SIZE);
  json_object_set_string(metaObj, "format", "monochrome");

  /* Create camera_metadata array and add the metadata object */
  JSON_Value *metaArrayVal = json_value_init_array();
  if (metaArrayVal == NULL)
  {
    TRACE_E(TF_BLE, "Failed to allocate camera_metadata array\n");
    json_value_free(metaJSON);
    json_value_free(rootJSON);
    return BLEMGR_ERR_NOMEM;
  }
  JSON_Array *metaArray = json_value_get_array(metaArrayVal);
  if (json_array_append_value(metaArray, metaJSON) != JSONSuccess)
  {
    TRACE_E(TF_BLE, "Failed to append metadata object to array\n");
    json_value_free(metaJSON);
    json_value_free(metaArrayVal);
    json_value_free(rootJSON);
    return BLEMGR_ERR_JSON;
  }

  if (json_object_set_value(rootObj, "camera_metadata", metaArrayVal) != JSONSuccess)
  {
    TRACE_E(TF_BLE, "Failed to set camera_metadata array\n");
    json_value_free(metaArrayVal);
    json_value_free(rootJSON);
    return BLEMGR_ERR_JSON;
  }

  /* Serialize root JSON */
  char *metaString = json_serialize_to_string(rootJSON);
  if (metaString == NULL)
  {
    TRACE_E(TF_BLE, "Failed to serialize JSON\n");
    json_value_free(rootJSON);
    return BLEMGR_ERR_JSON;
  }

  uint32_t metaSize = strlen(metaString);

  /* Calculate length with transport protocol overhead */
  uint32_t metaLengthWithTP = metaSize + (metaSize / (DEFAULT_NOTIFICATION_CHAR_LEN - NUMBER_1)) + NUMBER_1;

  /* Allocate buffer for encapsulated metadata */
  char *metaString_wTP = BLE_MALLOC_FUNCTION(metaLengthWithTP);
  if (metaString_wTP == NULL)
  {
    TRACE_E(TF_BLE, "Memory allocation failed for metadata\n");
    json_free_serialized_string(metaString);
    json_value_free(rootJSON);
    return BLEMGR_ERR_NOMEM;
  }

  /* Encapsulate metadata JSON for BLE transmission */
  uint32_t metaDataLength = ble_command_tp_encapsulate((uint8_t *)metaString_wTP,
                                                       (uint8_t *)metaString,
                                                       metaSize,
                                                       DEFAULT_SD_NOTIFY_CHAR_LEN);

  /* Send metadata in chunks over BLE */
  uint32_t offset = NUMBER_0;
  while (offset < metaDataLength)
  {
    uint32_t chunk = (metaDataLength - offset) > DEFAULT_SD_NOTIFY_CHAR_LEN ? DEFAULT_SD_NOTIFY_CHAR_LEN : (metaDataLength - offset);
    if (ble_scene_description_update((uint8_t *)(metaString_wTP + offset), chunk) != BLE_STATUS_SUCCESS)
    {
      TRACE_E(TF_BLE, "Failed to send metadata chunk over BLE\n");
      ret = BLEMGR_ERR_BLE_SEND;
      break;
    }
    BLE_MANAGER_DELAY(DELAY_MS_20);
    offset += chunk;
  }

  /* Free metadata buffers */
  BLE_FREE_FUNCTION(metaString_wTP);
  json_free_serialized_string(metaString);
  json_value_free(rootJSON);

  return ret;
}

/**
* @brief Send raw camera data over BLE using Binary Content feature.
* @param width Resolution width requested
* @param height Resolution height requested
* @param mode Camera mode: 0 = snapshot, 1 = streaming
* @retval int8_t Status code (0 = success, negative = error)
*/
int8_t appli_blemgr_send_cam_rawdata(uint32_t width, uint32_t height, uint8_t binning, uint8_t mode)
{
  if (mode != CAMERA_MODE_SNAPSHOT && mode != CAMERA_MODE_STREAMING)
  {
    printf("Unsupported camera mode %u\n", mode);
    return BLEMGR_ERR_JSON;
  }

  uint32_t res_enum = appli_vd56g3_resolution_enum(width, height, binning);
  if (res_enum == 0)
  {
    TRACE_E(TF_CAMERA, "Unsupported resolution: %ux%u with binning %hhu\n", width, height, binning);
    return BLEMGR_ERR_JSON;
  }

  BSP_CAMERA_SetResolution(res_enum);

  if (mode == CAMERA_MODE_SNAPSHOT)
    BSP_VD56G3_Camera_Start(DCMI_MODE_SNAPSHOT);
  else
    BSP_VD56G3_Camera_Start(DCMI_MODE_CONTINUOUS);

  uint32_t total_size = APPLI_VD56G3_GetSize(res_enum);

  uint32_t offset = 0;
  uint16_t max_chunk = ble_binary_content_get_max_char_length();

  while (offset < total_size)
  {
    uint32_t chunk_size = (total_size - offset) > max_chunk ? max_chunk : (total_size - offset);
    if (ble_binary_content_update(CAMERA_FRAME_BUFFER + offset, (uint8_t)chunk_size) != BLE_STATUS_SUCCESS)
    {
      TRACE_E(TF_CAMERA, "Failed to send chunk at offset %lu\n", offset);
      return BLEMGR_ERR_BLE_SEND;
    }
    offset += chunk_size;
    BLE_MANAGER_DELAY(DELAY_MS_20);
  }

  TRACE_I(TF_CAMERA, "Camera data transmission completed\n");
  return BLE_STATUS_SUCCESS;
}

/***************************************************************************
* Odometry Feature *
**************************************************************************/
/**
* @brief  Callback Function for Un/Subscription Odometry Feature
* @param  ble_notify_event_t Event Sub/Unsub
* @retval None
*/
void notify_event_odometry(ble_notify_event_t Event)
{
  /* Odometry Feature */
  if (Event == BLE_NOTIFY_SUB)
  {
    odometry_enabled = TRUE;
    TRACE_I(TF_BLE, "Odometry feature enabled");
  }

  if (Event == BLE_NOTIFY_UNSUB)
  {
    odometry_enabled = FALSE;
    TRACE_I(TF_BLE, "Odometry feature disabled");
  }
}

/**
* @brief  Callback called when there is a write on Odometry feature
* @param  uint8_t* received_msg received message
* @param  uint8_t msg_length message length
* @retval None
*/
void write_request_odometry_function(uint8_t* received_msg, uint32_t msg_length)
{
  MTR_CTRL_OdometryDataParsing(received_msg, msg_length);
}

/***************************************************************************
* Debug Console Feature *
**************************************************************************/
/**
* @brief  This function makes the parsing of the Debug Console
* @param  uint8_t *att_data attribute data
* @param  uint8_t data_length length of the data
* @retval uint32_t send_back_data true/false
*/
uint32_t debug_console_parsing(uint8_t *att_data, uint8_t data_length)
{
  uint32_t send_back_data = 1;

  /* Help Command */
  if (!strncmp("help", (char *)(att_data), 4))
  {
    /* Print Legend */
    send_back_data = 0;

    bytes_to_write = sprintf((char *)buffer_to_write,
                             "Command:\r\n"
                               "info-> System Info\r\n"
                                 "versionBle-> Ble Version\r\n"
                                   "uid-> STM32 UID value\r\n"
                                     );
    term_update(buffer_to_write, bytes_to_write);
  }
  else if (!strncmp("info", (char *)(att_data), 4))
  {
    send_back_data = 0;

    bytes_to_write = sprintf((char *)buffer_to_write,
                             "\r\nSTMicroelectronics %s:\r\n"
                               "\tVersion %c.%c.%c\r\n"
                                 "\r\nHardware Info:\r\n"
                                   "\tSTEVAL-ROBKIT1: Robotics Kit"
                                     "\r\n",
                                     BLE_FW_PACKAGENAME,
                                     BLE_VERSION_FW_MAJOR,
                                     BLE_VERSION_FW_MINOR,
                                     BLE_VERSION_FW_PATCH
                                       );

    term_update(buffer_to_write, bytes_to_write);

    bytes_to_write = sprintf((char *)buffer_to_write,
                             "\t(HAL %ld.%ld.%ld_%ld)\r\n"
                               "\tCompiled %s %s"
#if defined (__IAR_SYSTEMS_ICC__)
                                 " (IAR)\r\n",
#elif defined (__CC_ARM) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) /* For ARM Compiler 5 and 6 */
                                 " (KEIL)\r\n",
#elif defined (__GNUC__)
                                 " (STM32CubeIDE)\r\n",
#endif /* IDE */
                                 HAL_GetHalVersion() >> 24,
                                 (HAL_GetHalVersion() >> 16) & 0xFF,
                                 (HAL_GetHalVersion() >> 8) & 0xFF,
                                 HAL_GetHalVersion()      & 0xFF,
                                 __DATE__, __TIME__
                                   );

    term_update(buffer_to_write, bytes_to_write);

    bytes_to_write = sprintf((char *)buffer_to_write,
                             "\r\nFirmware Info:\r\n"
                               "\tFirmware Package: %s\r\n"
                                 "\tVersion %c.%c.%c\r\n",
                                 FW_PACKAGENAME,
                                 FW_MAJOR, FW_MINOR, FW_PATCH
                                   );

    term_update(buffer_to_write, bytes_to_write);
  }
  else if (!strncmp("versionBle", (char *)(att_data), 10))
  {
    uint8_t  hwVersion;
    uint16_t fwVersion;
    /* get the BlueNRG HW and FW versions */
    get_blue_nrg_version(&hwVersion, &fwVersion);
    bytes_to_write = sprintf((char *)buffer_to_write,
                             "%s_%d.%d.%c\r\n",
                             "BlueNRG2",
                             (fwVersion >> 8) & 0xF,
                             (fwVersion >> 4) & 0xF,
                             ('a' + (fwVersion & 0xF))
                               );
    term_update(buffer_to_write, bytes_to_write);
    send_back_data = 0;
  }
  else if ((att_data[NUMBER_0] == 'u') & (att_data[NUMBER_1] == 'i') & (att_data[NUMBER_2] == 'd'))
  {
    /* Write back the STM32 UID */
    uint8_t *uid = (uint8_t *)BLE_STM32_UUID;
    uint32_t MCU_ID = BLE_STM32_MCU_ID[NUMBER_0] & 0xFFF;
    bytes_to_write = sprintf((char *)buffer_to_write,
                             "%.2X%.2X%.2X%.2X%.2X%.2X%.2X%.2X%.2X%.2X%.2X%.2X_%.3lX\r\n",
                             uid[NUMBER_3], uid[NUMBER_2],
                             uid[ NUMBER_1], uid[ NUMBER_0],
                             uid[NUMBER_7], uid[ NUMBER_6],
                             uid[ NUMBER_5], uid[ NUMBER_4],
                             uid[NUMBER_11], uid[ NUMBER_10],
                             uid[NUMBER_9], uid[NUMBER_8],
                             MCU_ID
                               );
    term_update(buffer_to_write, bytes_to_write);
    send_back_data = NUMBER_0;
  }
  else
  {
    /*This code is used to control Kit using the debug console*/
    switch (att_data[NUMBER_0])
    {
    case 'F':
    case 'f':
      MTR_CTRL_CommandHdlr(MTR_CMD_START);
      BSP_LED_On(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    case 'B':
    case 'b':
      MTR_CTRL_CommandHdlr(MTR_CMD_BACKWARD);
      BSP_LED_On(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    case 'S':
    case 's':
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
      BSP_LED_Off(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    case 'L':
    case 'l':
      MTR_CTRL_CommandHdlr(MTR_CMD_ANGLE_CONTROL_LEFT);
      BSP_LED_On(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    case 'R':
    case 'r':
      MTR_CTRL_CommandHdlr(MTR_CMD_ANGLE_CONTROL_RIGHT);
      BSP_LED_On(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    case 'P':
    case 'p':
      MTR_CTRL_CommandHdlr(MTR_CMD_GO_CURVE_LEFT);
      BSP_LED_On(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    case 'Q':
    case 'q':
      MTR_CTRL_CommandHdlr(MTR_CMD_GO_CURVE_RIGHT);
      BSP_LED_On(LED_GREEN);
      send_back_data = NUMBER_0;
      break;
    default:
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
      BSP_LED_Off(LED_GREEN);
    }
  }
  return send_back_data;
}
/**
* @brief  Set Board Name.
* @param  None
* @retval None
*/
void set_board_name(void)
{
  sprintf(ble_stack_value.board_name,"%s","ROBKIT1");
}

/***************************************************************************
* Extended COnfiguration Feature *
**************************************************************************/
/**
* @brief  Callback Function for answering to VersionFw command
* @param  uint8_t *Answer Return String
* @retval None
*/
void ext_config_version_fw_command_callback(uint8_t *Answer)
{
  sprintf((char *)Answer, "%s_%s_%c.%c.%c",
          STM32_MICRO,
          FW_PACKAGENAME,
          FW_MAJOR,
          FW_MINOR,
          FW_PATCH);
}
/**
* @brief  Callback Function for answering to Info command
* @param  uint8_t *Answer Return String
* @retval None
*/
void ext_config_info_command_callback(uint8_t *Answer)
{
  uint8_t  hwVersion;
  uint16_t fwVersion;

  /* get the BlueNRG HW and FW versions */
  get_blue_nrg_version(&hwVersion, &fwVersion);

  sprintf((char *)Answer,
          "STMicroelectronics %s:\n"
            "Version %c.%c.%c\n"
              "%s board\n"
                "BlueNRG-2 HW ver%d.%d\n"
                  "BlueNRG-2 FW ver%d.%d.%c\n"
                    "(HAL %ld.%ld.%ld_%ld)\n"
                      "Compiled %s %s"
#if defined (__IAR_SYSTEMS_ICC__)
                        " (IAR)",
#elif defined (__CC_ARM) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) /* For ARM Compiler 5 and 6 */
                        " (KEIL)",
#elif defined (__GNUC__)
                        " (STM32CubeIDE)",
#endif /* IDE */
                        FW_PACKAGENAME,
                        FW_VERSION_MAJOR,
                        FW_VERSION_MINOR,
                        FW_VERSION_PATCH,
                        STM32_BOARD,
                        ((hwVersion >> 4) & 0x0F),
                        (hwVersion & 0x0F),
                        (fwVersion >> 8) & 0xF,
                        (fwVersion >> 4) & 0xF,
                        ('a' + (fwVersion & 0xF)),
                        HAL_GetHalVersion() >> 24,
                        (HAL_GetHalVersion() >> 16) & 0xFF,
                        (HAL_GetHalVersion() >> 8) & 0xFF,
                        HAL_GetHalVersion()      & 0xFF,
                        __DATE__, __TIME__
                          );
}

void ble_set_custom_advertise_data(uint8_t *manuf_data)
{
#ifndef BLE_MANAGER_SDKV2
  /**
  * For only SDKV1, user can add here the custom advertize data setting for the selected BLE features.
  * For example for the environmental features:
  *
  * ble_set_custom_advertise_data(manuf_data);
  */

#else /* BLE_MANAGER_SDKV2 */
  manuf_data[BLE_MANAGER_CUSTOM_FIELD1] = 0xC0; /* Custom Firmware */
  manuf_data[BLE_MANAGER_CUSTOM_FIELD2] = 0x00;
  manuf_data[BLE_MANAGER_CUSTOM_FIELD3] = 0x00;
  manuf_data[BLE_MANAGER_CUSTOM_FIELD4] = 0x00;
#endif /* BLE_MANAGER_SDKV2 */
}
/**
* @}
*/

/**
* @}
*/
