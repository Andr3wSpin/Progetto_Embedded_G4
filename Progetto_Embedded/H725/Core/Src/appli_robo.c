/**
******************************************************************************
* @file    appli_robo.c
* @author  SRA Application Team
* @brief   This file provides code for the Robotics Application. It includes
*          initialization of sensors, BLE, and camera, as well as the main
*          process logic for handling robot modes and peripherals.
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
extern Switch_TypeDef SW_State;
extern uint8_t RxData[MAX_UART_MSG];
ROBO_ModeTypeDef ROBO_Mode = ROBO_IDLE;

/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
#define HZ_TO_MHZ               1000000U /* Converting Hz to MHz */
#define CAMERA_START_THRESHOLD  10U       /* 5 seconds if called every 500 ms */
#define CAMERA_STOP_THRESHOLD   20U       /* 10 seconds total, 5 seconds after start */

/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void ROBO_Info_Print(void);
static void ROBO_Welcome_Tone(void);
static void ROBO_Camera_StreamControl(void);
static void ROBO_SwitchHandler(void);
void Appli_Error_Handler(uint8_t error_code);

/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Robo Kit Application Initialization Function
* @param  None
* @retval None
*/
void ROBO_Appli_Init(void)
{
  int32_t retVal = BSP_ERROR_NONE;

  /* Disabling Ext Int before devices initialization */
  HAL_NVIC_DisableIRQ(EXTI15_10_IRQn);

  /* Print system information */
  ROBO_Info_Print();

  /* Play welcome tone and blink LEDs */
  ROBO_Welcome_Tone();

  /* Initialize IMU sensor */
  retVal = APPLI_SENSOR_IMU_Init();
  if (retVal)
  {
    TRACE_E(TF_GENERIC, "\r\nIMU: LSM6DSV16BX Initialization Failed: %ld\r\n",
            retVal);
  }
  else if (!retVal)
  {
    TRACE_I(TF_GENERIC, "\r\nIMU: LSM6DSV16BX Initialized\r\n");
  }
  else
  {
    /*Do nothing*/
  }

  /* Initialize magnetometer */
  APPLI_SENSOR_Mag_Init();
  if (retVal)
  {
    TRACE_E(TF_GENERIC, "Magnetometer: LIS2MDL Initialization Failed: %ld\r\n",
            retVal);
  }
  else if (!retVal)
  {
    TRACE_I(TF_GENERIC, "Magnetometer: LIS2MDL Initialized\r\n");
  }
    else
  {
    /*Do nothing*/
  }
  /* Initialize the external memory: PSRAM and NOR FLASH */
  APPLI_EXTMEM_PSRAM_Init();
  APPI_EXTMEM_NORFlash_Init();

  /* Call TOF init function to set and start ranging */
  retVal = APPLI_VL53L8CX_SPI_Check();
  if (retVal)
  {
    TRACE_E(TF_GENERIC, "ToF: VL53L8CX Communication Failed: %ld\r\n",
            retVal);
  }
  else
  {
    /*Do nothing*/
  }
  retVal = APPLI_VL53L8CX_Sensor_Init();
  if (retVal)
  {
    TRACE_E(TF_GENERIC, "ToF: VL53L8CX Initialization Failed: %ld\r\n",
            retVal);
  }
  else if (!retVal)
  {
    TRACE_I(TF_GENERIC, "ToF: VL53L8CX Initialized\r\n");
  }
  else
  {
    /*Do nothing*/
  }
  /* Initialize camera */
  APPLI_VD56G3_Camera_Init();

  /* Initialize BLE Manager */
  mx_blemgr_init();

  /* Initialize algorithms */
  cliffd_init();
  SOD_init();
  MX_MEMS_Init();
}

/**
* @brief  Robo Kit process Function
* @param  None
* @retval None
*/
void ROBO_Process(void)
{
  /* Handle switch inputs */
  ROBO_SwitchHandler();

  /* Process robot modes */
  switch (ROBO_Mode)
  {
  case ROBO_IDLE:
    break;

  case ROBO_DRIVE:
    break;

  case ROBO_AUTOPILOT:
  case ROBO_FOLLOWME:
    APPLI_Percep_FSM();
    break;

  default:
    TRACE_E(TF_GENERIC, "Unexpected ROBO_Mode: %d\n",
            ROBO_Mode);
    ROBO_Mode = ROBO_IDLE;
    break;
  }

  /* Control camera streaming */
  ROBO_Camera_StreamControl();
}

/**
* @brief  Prints the Robotic Kit Main board Firmware information.
*         Includes details about the hardware, firmware, and system clock frequencies.
* @note   None
* @param  None
* @retval None
*/
static void ROBO_Info_Print(void)
{
  /* Print basic information about the Robotics Evaluation Kit */
  TRACE_I(TF_GENERIC, "Robotics Eval Kit: (%s)\n\r", STM32_BOARD);
  TRACE_I(TF_GENERIC, "Main board HW: %s and Main board FW: %s \n\r",
          MAIN_BRD_HW, MAIN_BRD_FW);
  TRACE_I(TF_GENERIC, "Main board FW version info: v%c.%c.%c \n\r\n\r",
          FW_MAJOR, FW_MINOR, FW_PATCH);

  /* Print compilation details and HAL version */
  TRACE_I(TF_GENERIC, "Compiled %s %s"
#if defined (__IAR_SYSTEMS_ICC__)
          " (IAR)"
#elif defined (__CC_ARM) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) /* For ARM Compiler 5 and 6 */
          " (KEIL)"
#elif defined (__GNUC__)
          " (STM32CubeIDE)"
#endif /* IDE */
          "(HAL %ld.%ld.%ld_%ld)\r\n",
          __DATE__, __TIME__,
          HAL_GetHalVersion() >> 24,
          (HAL_GetHalVersion() >> 16) & 0xFF,
          (HAL_GetHalVersion() >> 8) & 0xFF,
          HAL_GetHalVersion() & 0xFF);

  /* Retrieve and print system clock frequencies */
  uint32_t sysClockFreq = HAL_RCC_GetHCLKFreq();
  uint32_t d1SysClockFreq = HAL_RCCEx_GetD1SysClockFreq();
  uint32_t pclk1Freq = HAL_RCC_GetPCLK1Freq();
  uint32_t pclk2Freq = HAL_RCC_GetPCLK2Freq();

  TRACE_I(TF_GENERIC, "CPU running at %luMHz\r\n",
          d1SysClockFreq / HZ_TO_MHZ);
  TRACE_I(TF_GENERIC, "Peripherals at %luMHz/%luMHz\r\n",
          pclk1Freq / HZ_TO_MHZ, pclk2Freq / HZ_TO_MHZ);
  TRACE_I(TF_GENERIC, "System Clock Frequency => %ld \r\n",
          sysClockFreq);
}

/**
* @brief  Welcome Tone and LED blink
* @note   None
* @param  None
* @retval None
*/
static void ROBO_Welcome_Tone(void)
{
  /* Turn on all LEDs to indicate the start of the welcome sequence */
  BSP_LED_On(LED_RED);
  BSP_LED_On(LED_YELLOW);
  BSP_LED_On(LED_GREEN);
  /* Play the welcome tone using the buzzer */
  BSP_Buzzer_Ctrl(BZ_START_TONE);
  /* Turn off all LEDs after the tone is played */
  BSP_LED_Off(LED_RED);
  BSP_LED_Off(LED_YELLOW);
  BSP_LED_Off(LED_GREEN);
}

/**
* @brief  Camera Snapshot function
* @note   None
* @param  None
* @retval None
*/
static void ROBO_Camera_StreamControl(void)
{
  static uint32_t camera_state = 0, camera_cntr = 0, cam_flag = 0;

  /* Update the camera status (e.g., check for errors or updates) */
  APPLI_VD56G3_StatusUpdate();

  /* Increment the counter to track time */
  camera_cntr++;

  /* Check if the counter exceeds the threshold to start streaming */
  if (camera_cntr > CAMERA_START_THRESHOLD)
  {
    /* If the camera is not already streaming, start streaming */
    if (!camera_state)
    {
      BSP_CAMERA_StartStreaming();
      camera_state = 1; /* Update the camera state to indicate streaming is active */
    }
    else
    {
      /*Do nothing*/
    }
  }
  else
  {
    /*Do nothing*/
  }

  /* Check if the counter exceeds the threshold to stop streaming */
  if (camera_cntr > CAMERA_STOP_THRESHOLD)
  {
    BSP_CAMERA_StopStreaming();
    camera_state = 0; /* Update the camera state to indicate streaming is inactive */
    camera_cntr = 0;  /* Reset the counter for the next cycle */
  }
  else
  {
    /*Do nothing*/
  }

  /* Ensure the camera is initialized and started only once */
  if (!cam_flag)
  {
    APPLI_VD56G3_Camera_Start();
    cam_flag = 1;
  }
  else
  {
    /*Do nothing*/
  }
}

/**
* @brief  Switches handler function
* @note   None
* @param  None
* @retval None
*/
static void ROBO_SwitchHandler(void)
{
  Switch_TypeDef switch_pressed;

  /* Get the current state of the switch */
  switch_pressed = BSP_PB_GetState();

  /* Check which switch is pressed and update the robot mode */
  if (switch_pressed == SW3_PRESSED)
  {
    ROBO_Mode = ROBO_AUTOPILOT;
  }
  else if (switch_pressed == SW4_PRESSED)
  {
    ROBO_Mode = ROBO_FOLLOWME;
  }
  else if (switch_pressed == SW5_PRESSED)
  {
    ROBO_Mode = ROBO_IDLE;
  }
  else
  {
    /*Do nothing*/
  }
}

/**
* @brief  Application error handler function
* @note   Handles specific error codes and triggers the error handling routine
* @param  error_code: The error code to be checked
* @retval None
*/
void Appli_Error_Handler(uint8_t error_code)
{
  if (error_code == ERROR_FW_VER_MISMATCH)
  {
    TRACE_I(TF_GENERIC, "Error Code: %d\n",
            ERROR_FW_VER_MISMATCH);
    Error_Handler();
  }
  else
  {
    /*Add further error codes*/
  }
}

/**
* @}
*/
/**
* @}
*/