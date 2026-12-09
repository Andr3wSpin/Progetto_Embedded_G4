/* USER CODE BEGIN Header */
/**
******************************************************************************
* File Name          : freertos.c
* Description        : Code for freertos applications
******************************************************************************
* @attention
*
* Copyright (c) 2025 STMicroelectronics.
* All rights reserved.
*
* This software is licensed under terms that can be found in the LICENSE file
* in the root directory of this software component.
* If no LICENSE file comes with this software, it is provided AS-IS.
*
******************************************************************************
*/
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct
{
  CUSTOM_MOTION_SENSOR_Axes_t acc;
  CUSTOM_MOTION_SENSOR_Axes_t gyro;
  CUSTOM_MOTION_SENSOR_Axes_t mag;
} MOTION_SENSOR_DATA_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
osThreadState_t ThreadState;
MOTION_SENSOR_DATA_t MotionSensorData;
extern volatile bool send_acc_gyro_mag;
extern volatile bool scene_description_enabled;
extern VL53L8CX_Configuration Dev;
extern volatile uint32_t send_battery_info;
extern int8_t ble_connection_attempt;
extern uint8_t RxData[MAX_UART_MSG];
extern volatile bool odometry_enabled;
extern volatile bool tof_data_ready_flag;
extern volatile bool camera_metadata_send_flag;
extern volatile bool camera_rawdata_send_flag;
extern volatile uint32_t camera_width;
extern volatile uint32_t camera_height;
extern volatile uint8_t camera_binning;
extern volatile uint8_t camera_mode;
extern volatile bool cam_metadata_received;
extern float heading;
/* USER CODE END Variables */
/* Definitions for OS_Task_Default */
osThreadId_t OS_Task_DefaultHandle;
const osThreadAttr_t OS_Task_Default_attributes = {
  .name = "OS_Task_Default",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for OS_Task_UI */
osThreadId_t OS_Task_UIHandle;
const osThreadAttr_t OS_Task_UI_attributes = {
  .name = "OS_Task_UI",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for OS_Task_Snsr */
osThreadId_t OS_Task_SnsrHandle;
const osThreadAttr_t OS_Task_Snsr_attributes = {
  .name = "OS_Task_Snsr",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for OS_Task_Odomtry */
osThreadId_t OS_Task_OdomtryHandle;
const osThreadAttr_t OS_Task_Odomtry_attributes = {
  .name = "OS_Task_Odomtry",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for OS_Task_Camera */
osThreadId_t OS_Task_CameraHandle;
const osThreadAttr_t OS_Task_Camera_attributes = {
  .name = "OS_Task_Camera",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for OS_Queue_Sensor_Data */
osMessageQueueId_t OS_Queue_Sensor_DataHandle;
const osMessageQueueAttr_t OS_Queue_Sensor_Data_attributes = {
  .name = "OS_Queue_Sensor_Data"
};
/* Definitions for BLETickSemaphore */
osMutexId_t BLETickSemaphoreHandle;
const osMutexAttr_t BLETickSemaphore_attributes = {
  .name = "BLETickSemaphore"
};
/* Definitions for Odometry_data_ready */
osSemaphoreId_t Odometry_data_readyHandle;
const osSemaphoreAttr_t Odometry_data_ready_attributes = {
  .name = "Odometry_data_ready"
};
/* Definitions for Camera_data_ready */
osSemaphoreId_t Camera_data_readyHandle;
const osSemaphoreAttr_t Camera_data_ready_attributes = {
  .name = "Camera_data_ready"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void PrintRunTimeStats(void);
void ConfigureTimerForRunTimeStats(void);
uint32_t ReadTimerCount(void);
/* USER CODE END FunctionPrototypes */

void OS_Task_Default_Start(void *argument);
void OS_Task_Start_UI(void *argument);
void OS_Task_Snsr_Start(void *argument);
void OS_Task_Odomtry_Start(void *argument);
void OS_Task_Camera_Start(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationIdleHook(void);
void vApplicationTickHook(void);
void vApplicationStackOverflowHook(xTaskHandle xTask, signed char *pcTaskName);
void vApplicationMallocFailedHook(void);

/* USER CODE BEGIN 2 */
void vApplicationIdleHook( void )
{
  /* vApplicationIdleHook() will only be called if configUSE_IDLE_HOOK is set
  to 1 in FreeRTOSConfig.h. It will be called on each iteration of the idle
  task. It is essential that code added to this hook function never attempts
  to block in any way (for example, call xQueueReceive() with a block time
  specified, or call vTaskDelay()). If the application makes use of the
  vTaskDelete() API function (as this demo application does) then it is also
  important that vApplicationIdleHook() is permitted to return to its calling
  function, because it is the responsibility of the idle task to clean up
  memory allocated by the kernel to any task that has since been deleted. */
}
/* USER CODE END 2 */

/* USER CODE BEGIN 3 */
void vApplicationTickHook( void )
{
  /* This function will be called by each tick interrupt if
  configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
  added here, but the tick hook is called from an interrupt context, so
  code must not attempt to block, and only the interrupt safe FreeRTOS API
  functions can be used (those that end in FromISR()). */
}
/* USER CODE END 3 */

/* USER CODE BEGIN 4 */
void vApplicationStackOverflowHook(xTaskHandle xTask, signed char *pcTaskName)
{
  /* Run time stack overflow checking is performed if
  configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2. This hook function is
  called if a stack overflow is detected. */
}
/* USER CODE END 4 */

/* USER CODE BEGIN 5 */
void vApplicationMallocFailedHook(void)
{
  /* vApplicationMallocFailedHook() will only be called if
  configUSE_MALLOC_FAILED_HOOK is set to 1 in FreeRTOSConfig.h. It is a hook
  function that will get called if a call to pvPortMalloc() fails.
  pvPortMalloc() is called internally by the kernel whenever a task, queue,
  timer or semaphore is created. It is also called by various parts of the
  demo application. If heap_1.c or heap_2.c are used, then the size of the
  heap available to pvPortMalloc() is defined by configTOTAL_HEAP_SIZE in
  FreeRTOSConfig.h, and the xPortGetFreeHeapSize() API function can be used
  to query the size of free heap space that remains (although it does not
  provide information on how the remaining heap might be fragmented). */
}
/* USER CODE END 5 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of BLETickSemaphore */
  BLETickSemaphoreHandle = osMutexNew(&BLETickSemaphore_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of Odometry_data_ready */
  Odometry_data_readyHandle = osSemaphoreNew(1, 1, &Odometry_data_ready_attributes);

  /* creation of Camera_data_ready */
  Camera_data_readyHandle = osSemaphoreNew(1, 1, &Camera_data_ready_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of OS_Queue_Sensor_Data */
  OS_Queue_Sensor_DataHandle = osMessageQueueNew (64, sizeof(MOTION_SENSOR_DATA_t), &OS_Queue_Sensor_Data_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of OS_Task_Default */
  OS_Task_DefaultHandle = osThreadNew(OS_Task_Default_Start, NULL, &OS_Task_Default_attributes);

  /* creation of OS_Task_UI */
  OS_Task_UIHandle = osThreadNew(OS_Task_Start_UI, NULL, &OS_Task_UI_attributes);

  /* creation of OS_Task_Snsr */
  OS_Task_SnsrHandle = osThreadNew(OS_Task_Snsr_Start, NULL, &OS_Task_Snsr_attributes);

  /* creation of OS_Task_Odomtry */
  OS_Task_OdomtryHandle = osThreadNew(OS_Task_Odomtry_Start, NULL, &OS_Task_Odomtry_attributes);

  /* creation of OS_Task_Camera */
  OS_Task_CameraHandle = osThreadNew(OS_Task_Camera_Start, NULL, &OS_Task_Camera_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_OS_Task_Default_Start */
/**
* @brief  Function implementing the defaultTask thread.
* @param  argument: Not used
* @retval None
*/
/* USER CODE END Header_OS_Task_Default_Start */
void OS_Task_Default_Start(void *argument)
{
  /* USER CODE BEGIN OS_Task_Default_Start */
  /* Infinite loop */
  for(;;)
  {
#ifdef RUNTIME_STATS
    PrintRunTimeStats();
#endif
    osDelay(1);
  }
  /* USER CODE END OS_Task_Default_Start */
}

/* USER CODE BEGIN Header_OS_Task_Start_UI */
/**
* @brief Function implementing the OS_Task_UI thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_OS_Task_Start_UI */
void OS_Task_Start_UI(void *argument)
{
  /* USER CODE BEGIN OS_Task_Start_UI */
  osStatus_t status;
  uint8_t sensor_data_available = 0;

  /* Infinite loop */
  for(;;)
  {
    ROBO_Process();

    /* Take the semaphore to avoid that other ACI functions can interrupt the
    execution of mx_blemgr_process();   */
    osMutexAcquire(BLETickSemaphoreHandle, osWaitForever);

    /* handle BLE event */
    mx_blemgr_process();

    osMutexRelease(BLETickSemaphoreHandle);

    sensor_data_available = osMessageQueueGetCount(OS_Queue_Sensor_DataHandle);
    if (sensor_data_available)
    {
      status = osMessageQueueGet(OS_Queue_Sensor_DataHandle, &MotionSensorData, NULL, 500);
      if(status != osOK)
      {
        TRACE_I(TF_OS, "OS Queue Error: %d\n\r", status);
      }
      else
      {
        if (send_acc_gyro_mag) {
          TRACE_I(TF_OS, "Sending Acc data using Queue \n\r");
          BLE_ACI_PROTECTED(ble_acc_gyro_mag_update((ble_manager_inertial_axes_t*)&MotionSensorData.acc,
                                  (ble_manager_inertial_axes_t*)&MotionSensorData.gyro,
                                  (ble_manager_inertial_axes_t*)&MotionSensorData.mag));
        }
      }
    }

    /* Check if we need to send a Chunck of Data for Scene Description */
    if (tof_data_ready_flag)
    {
      int8_t ret = appli_blemgr_send_tof_data_if_ready();
      if (ret != BLE_STATUS_SUCCESS && ret != BLEMGR_ERR_NO_DATA)
      {
        TRACE_E(TF_OS, "TOF data send error: %d\n", ret);
      }
    }
    /*Ready to connect indication*/
    if(!ble_connection_attempt){
      BSP_LED_Toggle(LED_YELLOW);
    }
    MX_MEMS_Process();
  /*  TRACE_I(TF_GENERIC, "Heading deg: %.2f\n", heading); */
    osDelay(100);
  }
  /* USER CODE END OS_Task_Start_UI */
}

/* USER CODE BEGIN Header_OS_Task_Snsr_Start */
/**
* @brief Function implementing the OS_Task_Snsr thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_OS_Task_Snsr_Start */
void OS_Task_Snsr_Start(void *argument)
{
  /* USER CODE BEGIN OS_Task_Snsr_Start */
  osStatus_t os_status;
  int32_t bsp_status;

  /* Infinite loop */
  for(;;)
  {
    HAL_UART_Receive_IT(&huart4, (uint8_t*)RxData, MAX_UART_MSG);
    if (scene_description_enabled)
    {
      int8_t ret = appli_blemgr_prepare_tof_data(&Dev);
      if (ret != BLE_STATUS_SUCCESS && ret != BLEMGR_ERR_BUSY)
      {
        TRACE_E(TF_OS, "TOF data preparation error: %d\n", ret);
      }
    }
    /*Get data from motion sensors*/
    bsp_status = CUSTOM_MOTION_SENSOR_GetAxes(CUSTOM_LSM6DSV16BX_0, MOTION_ACCELERO, (CUSTOM_MOTION_SENSOR_Axes_t*)&MotionSensorData.acc);
    if(bsp_status != BSP_ERROR_NONE){
      TRACE_I(TF_OS, "Acc Read Error: %d\n\r", bsp_status);
    }
    bsp_status = CUSTOM_MOTION_SENSOR_GetAxes(CUSTOM_LSM6DSV16BX_0, MOTION_GYRO, (CUSTOM_MOTION_SENSOR_Axes_t*)&MotionSensorData.gyro);
    if(bsp_status != BSP_ERROR_NONE){
      TRACE_I(TF_OS, "Gyro Read Error: %d\n\r", bsp_status);
    }
    bsp_status = CUSTOM_MOTION_SENSOR_GetAxes(CUSTOM_LIS2MDL_0, MOTION_MAGNETO, (CUSTOM_MOTION_SENSOR_Axes_t*)&MotionSensorData.mag);
    if(bsp_status != BSP_ERROR_NONE){
      TRACE_I(TF_OS, "Magn Read Error: %d\n\r", bsp_status);
    }
    os_status = osMessageQueuePut(OS_Queue_Sensor_DataHandle, &MotionSensorData, 0, 2000);
    if(os_status != osOK){
      TRACE_I(TF_OS, "OS Queue Error: %d\n\r", os_status);
    }
    /* Check if we need to send Odometry data */
    if(odometry_enabled){
      MTR_CTRL_CommandHdlr(MTR_CMD_GET_POSITION);
    }
    /* Send Battery Info */
    if(send_battery_info)
    {
      ble_send_battery_info();
    }
    osDelay(500);
  }
  /* USER CODE END OS_Task_Snsr_Start */
}

/* USER CODE BEGIN Header_OS_Task_Odomtry_Start */
/**
* @brief Function implementing the OS_Task_Odomtry thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_OS_Task_Odomtry_Start */
void OS_Task_Odomtry_Start(void *argument)
{
  /* USER CODE BEGIN OS_Task_Odomtry_Start */

  /* Interrupt-based UART4 receive operation initialization */
  HAL_UART_Receive_IT(&huart4, (uint8_t*)RxData, MAX_UART_MSG);
  HAL_NVIC_EnableIRQ(UART4_IRQn);
  /* Infinite loop */
  for(;;)
  {
    osSemaphoreAcquire(Odometry_data_readyHandle, osWaitForever);

    /* Check if we need to send Data for Odometry */
    if(odometry_enabled)
    {
      float x_axis, y_axis, theta;

      /* Parse */
      if (sscanf((const char *)RxData, "%f,%f,%f", &x_axis, &y_axis, &theta) == 3)
      {
        TRACE_I(TF_MTR_CTRL, "Received: x=%.2f, y=%.2f, theta=%.2f\n", x_axis, y_axis, theta);

        BLE_ACI_PROTECTED(ble_odometry_update(x_axis, y_axis, theta, heading));
      }
      else
      {
        TRACE_I(TF_MTR_CTRL, "could not parse data\n");
      }
    }
  }
  /* USER CODE END OS_Task_Odomtry_Start */
}

/* USER CODE BEGIN Header_OS_Task_Camera_Start */
/**
* @brief Function implementing the OS_Task_Camera thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_OS_Task_Camera_Start */
void OS_Task_Camera_Start(void *argument)
{
  /* USER CODE BEGIN OS_Task_Camera_Start */
  /* Infinite loop */
  for(;;)
  {
    /* Wait for semaphore to be released by BLE command or other event */
    osSemaphoreAcquire(Camera_data_readyHandle, osWaitForever);

    /* Check if camera metadata needs to be sent */
    if (camera_metadata_send_flag)
    {
      int8_t ret = appli_blemgr_send_cam_metadata();
      if (ret == BLE_STATUS_SUCCESS)
      {
        cam_metadata_received = TRUE;
        TRACE_I(TF_BLE, "Camera metadata sent successfully\n");
      }
      else
      {
        TRACE_E(TF_BLE, "Failed to send camera metadata, error %d\n", ret);
      }
      camera_metadata_send_flag = FALSE; /* Reset flag */
    }

    /* Check if camera raw data needs to be sent */
    if (camera_rawdata_send_flag)
    {
      int8_t ret = appli_blemgr_send_cam_rawdata(camera_width, camera_height, camera_binning, camera_mode);
      if (ret == BLE_STATUS_SUCCESS)
      {
        TRACE_I(TF_BLE, "Camera raw data sent successfully\n");
      }
      else
      {
        TRACE_E(TF_BLE, "Failed to send camera raw data, error %d\n", ret);
      }
      camera_rawdata_send_flag = FALSE; /* Reset flag */
    }
  }
  /* USER CODE END OS_Task_Camera_Start */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
#ifdef RUNTIME_STATS

/**
* @brief Function to print tasks for the run time stats of tasks - For Debugging.
* @param argument: NA
* @retval None
*/
void PrintRunTimeStats(void)
{
  char statsBuffer[512];
  vTaskGetRunTimeStats(statsBuffer);
  TRACE_I(TF_OS, "%s\n", statsBuffer);
}
#endif
/* USER CODE END Application */

