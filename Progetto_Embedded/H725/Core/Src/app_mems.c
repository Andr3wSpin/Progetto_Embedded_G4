/**
  ******************************************************************************
  * File Name          : app_mems.c
  * Description        : This file provides code for the configuration
  *                      of the STMicroelectronics.X-CUBE-MEMS1.11.3.0 instances.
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

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "app_mems.h"
#include "main.h"
#include <stdio.h>

#include "stm32h7xx_hal.h"
#include "motion_mc_manager.h"
#include "motion_ec_manager.h"
#include "serial_protocol.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define DWT_LAR_KEY  0xC5ACCE55 /* DWT register unlock key */
#define ALGO_FREQ  50U /* Algorithm frequency >= 50Hz */
#define ACC_ODR  ((float)ALGO_FREQ)
#define MAG_ODR  ((float)ALGO_FREQ)
#define ACC_FS  2 /* FS = <-2g, 2g> */

/* Enable sensor masks */
#define PRESSURE_SENSOR       0x00000001U
#define TEMPERATURE_SENSOR    0x00000002U
#define HUMIDITY_SENSOR       0x00000004U
#define UV_SENSOR             0x00000008U /* for future use */
#define ACCELEROMETER_SENSOR  0x00000010U
#define GYROSCOPE_SENSOR      0x00000020U
#define MAGNETIC_SENSOR       0x00000040U
#define GAS_SENSOR            0x00000080U

#define OFFLINE_DATA_SIZE  8
/* Public variables ----------------------------------------------------------*/
typedef struct
{
  uint8_t hours;
  uint8_t minutes;
  uint8_t seconds;
  uint8_t subsec;
  float pressure;
  float humidity;
  float temperature;
  int32_t acceleration_x_mg;
  int32_t acceleration_y_mg;
  int32_t acceleration_z_mg;
  int32_t angular_rate_x_mdps;
  int32_t angular_rate_y_mdps;
  int32_t angular_rate_z_mdps;
  int32_t magnetic_field_x_mgauss;
  int32_t magnetic_field_y_mgauss;
  int32_t magnetic_field_z_mgauss;
} offline_data_t;
volatile uint8_t DataLoggerActive = 0;
volatile uint32_t SensorsEnabled = 0xFFFFFFFFU;
char LibVersion[35];
int32_t LibVersionLen;
volatile uint8_t SensorReadRequest = 0;
uint8_t UseOfflineData = 0;
offline_data_t OfflineData[OFFLINE_DATA_SIZE];
int32_t OfflineDataReadIndex = 0;
int32_t OfflineDataWriteIndex = 0;
int32_t OfflineDataCount = 0;
uint32_t AlgoFreq = ALGO_FREQ;
float heading;
/* Extern variables ----------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static MOTION_SENSOR_Axes_t AccValue;
static MOTION_SENSOR_Axes_t GyrValue;
static MOTION_SENSOR_Axes_t MagValue;
static const uint32_t ReportInterval = 1000U / ALGO_FREQ;
static volatile uint32_t TimeStamp = 0;
static MOTION_SENSOR_Axes_t MagValueComp; /* Compensated magnetometer data [mGauss] */


/* Private function prototypes -----------------------------------------------*/
static void MX_ECompass_Init(void);
static void MX_ECompass_Process(void);
static void MC_Data_Handler(Msg_t *Msg);
static void EC_Data_Handler(Msg_t *Msg);
static void Accelero_Sensor_Handler(Msg_t *Msg);
static void Gyro_Sensor_Handler(Msg_t *Msg);
static void Magneto_Sensor_Handler(Msg_t *Msg);
static void DWT_Init(void);
static void DWT_Start(void);
static uint32_t DWT_Stop(void);

#ifdef BSP_IP_MEMS_INT1_PIN_NUM
static void MEMS_INT1_Force_Low(void);
static void MEMS_INT1_Init(void);
#endif

void MX_MEMS_Init(void)
{
  /* USER CODE BEGIN SV */

  /* USER CODE END SV */

  /* USER CODE BEGIN MEMS_Init_PreTreatment */

  /* USER CODE END MEMS_Init_PreTreatment */

  /* Initialize the peripherals and the MEMS components */

  MX_ECompass_Init();

  /* USER CODE BEGIN MEMS_Init_PostTreatment */

  /* USER CODE END MEMS_Init_PostTreatment */
}

/*
 * LM background task
 */
void MX_MEMS_Process(void)
{
  /* USER CODE BEGIN MEMS_Process_PreTreatment */

  /* USER CODE END MEMS_Process_PreTreatment */

  MX_ECompass_Process();

  /* USER CODE BEGIN MEMS_Process_PostTreatment */

  /* USER CODE END MEMS_Process_PostTreatment */
}
/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Initialize the application
  * @retval None
  */
static void MX_ECompass_Init(void)
{
#ifdef BSP_IP_MEMS_INT1_PIN_NUM
  /* Force MEMS INT1 pin of the sensor low during startup in order to disable I3C and enable I2C. This function needs
   * to be called only if user wants to disable I3C / enable I2C and didn't put the pull-down resistor to MEMS INT1 pin
   * on his HW setup. This is also the case of usage X-NUCLEO-IKS4A1 or X-NUCLEO-IKS01A3 expansion board together with
   * sensor in DIL24 adapter board where the LDO with internal pull-up is used.
   */
  MEMS_INT1_Force_Low();
#endif

#ifdef BSP_IP_MEMS_INT1_PIN_NUM
  /* Initialize MEMS INT1 pin back to it's default state after I3C disable / I2C enable */
  MEMS_INT1_Init();
#endif

  /* Magnetometer Calibration API initialization function */
  MotionMC_manager_init(ReportInterval, 1);

  /* E-Compass API initialization function */
  MotionEC_manager_init((float)ALGO_FREQ);

  /* OPTIONAL */
  /* Get library version */
  MotionEC_manager_get_version(LibVersion, &LibVersionLen);

  DWT_Init();

  HAL_Delay(500);
}

/**
  * @brief  Process of the application
  * @retval None
  */
static void MX_ECompass_Process(void)
{
  static Msg_t msg_dat;
  {
    SensorReadRequest = 0;

    /* Acquire data from enabled sensors and fill Msg stream */
    Accelero_Sensor_Handler(&msg_dat);
    Gyro_Sensor_Handler(&msg_dat);
    Magneto_Sensor_Handler(&msg_dat);

    /* Magnetometer Calibration specific part */
    MC_Data_Handler(&msg_dat);

    /* E-Compass specific part */
    EC_Data_Handler(&msg_dat);
  }
}

/**
  * @brief  Magnetometer Calibration data handler
  * @param  Msg the Magnetometer Calibration data part of the stream
  * @retval None
  */
static void MC_Data_Handler(Msg_t *Msg)
{
  MMC_Input_t data_in;
  MMC_Output_t data_out;

  if ((SensorsEnabled & MAGNETIC_SENSOR) != MAGNETIC_SENSOR)
  {
    return;
  }

  /* Convert magnetometer data from [mGauss] to [uT] */
  data_in.Mag[0] = (float)MagValue.x / 10.0f;
  data_in.Mag[1] = (float)MagValue.y / 10.0f;
  data_in.Mag[2] = (float)MagValue.z / 10.0f;

  /* Time stamp [ms] */
  data_in.TimeStamp = (int)TimeStamp;
  TimeStamp += ReportInterval;

  /* Run Magnetometer Calibration algorithm */
  MotionMC_manager_update(&data_in);

  /* Get the magnetometer compensation for hard/soft iron */
  MotionMC_manager_get_params(&data_out);

  /* Do hard & soft iron calibration */
  MotionMC_manager_compensate(&MagValue, &MagValueComp);

  /* Calibrated data */
  /* NOTE: Magnetometer data unit is [mGauss] */
  Serialize_s32(&Msg->Data[43], MagValueComp.x, 4);
  Serialize_s32(&Msg->Data[47], MagValueComp.y, 4);
  Serialize_s32(&Msg->Data[51], MagValueComp.z, 4);

  /* Calibration quality */
  Msg->Data[124] = (uint8_t)data_out.CalQuality;
}

/**
  * @brief  E-Compass data handler
  * @param  Msg the E-Compass data part of the stream
  * @retval None
  */
static void EC_Data_Handler(Msg_t *Msg)
{
  uint32_t elapsed_time_us = 0U;
  MEC_input_t  data_in;
  MEC_output_t data_out;

  if ((SensorsEnabled & ACCELEROMETER_SENSOR) != ACCELEROMETER_SENSOR)
  {
    return;
  }

  if ((SensorsEnabled & MAGNETIC_SENSOR) != MAGNETIC_SENSOR)
  {
    return;
  }

  /* Do sensor orientation transformation */
  MotionEC_manager_transform_orientation(&AccValue, &MagValueComp, data_in.acc, data_in.mag);

  /* Convert raw accelerometer data from [mg] to [g] */
  data_in.acc[0] = data_in.acc[0] / 1000.0f; /* East */
  data_in.acc[1] = data_in.acc[1] / 1000.0f; /* North */
  data_in.acc[2] = data_in.acc[2] / 1000.0f; /* Up */

  /* Convert compensated magnetometer data from [mGauss] to [uT / 50], [mGauss / 5] */
  data_in.mag[0] = data_in.mag[0] / 5.0f; /* East */
  data_in.mag[1] = data_in.mag[1] / 5.0f; /* North */
  data_in.mag[2] = data_in.mag[2] / 5.0f; /* Up */

  /* Delta time [s] */
  data_in.deltatime_s = (float)ReportInterval / 1000.0f;

  /* Run E-Compass algorithm */
  DWT_Start();
  MotionEC_manager_run(&data_in, &data_out);
  elapsed_time_us = DWT_Stop();

  /* Write data to output stream */
  FloatToArray(&Msg->Data[55], data_out.quaternion[0]);
  FloatToArray(&Msg->Data[59], data_out.quaternion[1]);
  FloatToArray(&Msg->Data[63], data_out.quaternion[2]);
  FloatToArray(&Msg->Data[67], data_out.quaternion[3]);

  FloatToArray(&Msg->Data[71], data_out.euler[0]);
  FloatToArray(&Msg->Data[75], data_out.euler[1]);
  FloatToArray(&Msg->Data[79], data_out.euler[2]);

  FloatToArray(&Msg->Data[83], data_out.i_gyro[0]);
  FloatToArray(&Msg->Data[87], data_out.i_gyro[1]);
  FloatToArray(&Msg->Data[91], data_out.i_gyro[2]);

  FloatToArray(&Msg->Data[95], data_out.gravity[0]);
  FloatToArray(&Msg->Data[99], data_out.gravity[1]);
  FloatToArray(&Msg->Data[103], data_out.gravity[2]);

  FloatToArray(&Msg->Data[107], data_out.linear[0]);
  FloatToArray(&Msg->Data[111], data_out.linear[1]);
  FloatToArray(&Msg->Data[115], data_out.linear[2]);

  int32_t heading_valid;

  MotionEC_manager_calc_heading(data_out.quaternion, &heading, &heading_valid);
  
  /* Following transformation is done to compensate magnetometer X, Y coordinates placement alignment with Robkit X, Y Coordinates.*/
  heading = 180.0f + heading;
  if (heading >= 360.0f) 
  {
    heading = heading - 360.0f;
  }

  FloatToArray(&Msg->Data[119], heading);
  Msg->Data[123] = (uint8_t)heading_valid;

  Serialize_s32(&Msg->Data[125], (int32_t)elapsed_time_us, 4);
}

/**
  * @brief  Handles the ACC axes data getting/sending
  * @param  Msg the ACC part of the stream
  * @retval None
  */
static void Accelero_Sensor_Handler(Msg_t *Msg)
{
  if ((SensorsEnabled & ACCELEROMETER_SENSOR) == ACCELEROMETER_SENSOR)
  {
    if (UseOfflineData == 1)
    {
      AccValue.x = OfflineData[OfflineDataReadIndex].acceleration_x_mg;
      AccValue.y = OfflineData[OfflineDataReadIndex].acceleration_y_mg;
      AccValue.z = OfflineData[OfflineDataReadIndex].acceleration_z_mg;
    }
    else
    {
      BSP_SENSOR_ACC_GetAxes(&AccValue);
    }

    Serialize_s32(&Msg->Data[19], (int32_t)AccValue.x, 4);
    Serialize_s32(&Msg->Data[23], (int32_t)AccValue.y, 4);
    Serialize_s32(&Msg->Data[27], (int32_t)AccValue.z, 4);
  }
}

/**
  * @brief  Handles the GYR axes data getting/sending
  * @param  Msg the GYR part of the stream
  * @retval None
  */
static void Gyro_Sensor_Handler(Msg_t *Msg)
{
  if ((SensorsEnabled & GYROSCOPE_SENSOR) == GYROSCOPE_SENSOR)
  {
    if (UseOfflineData == 1)
    {
      GyrValue.x = OfflineData[OfflineDataReadIndex].angular_rate_x_mdps;
      GyrValue.y = OfflineData[OfflineDataReadIndex].angular_rate_y_mdps;
      GyrValue.z = OfflineData[OfflineDataReadIndex].angular_rate_z_mdps;
    }
    else
    {
      BSP_SENSOR_GYR_GetAxes(&GyrValue);
    }

    Serialize_s32(&Msg->Data[31], GyrValue.x, 4);
    Serialize_s32(&Msg->Data[35], GyrValue.y, 4);
    Serialize_s32(&Msg->Data[39], GyrValue.z, 4);
  }
}

/**
  * @brief  Handles the MAG axes data getting/sending
  * @param  Msg the MAG part of the stream
  * @retval None
  */
static void Magneto_Sensor_Handler(Msg_t *Msg)
{
  if ((SensorsEnabled & MAGNETIC_SENSOR) == MAGNETIC_SENSOR)
  {
    if (UseOfflineData == 1)
    {
      MagValue.x = OfflineData[OfflineDataReadIndex].magnetic_field_x_mgauss;
      MagValue.y = OfflineData[OfflineDataReadIndex].magnetic_field_y_mgauss;
      MagValue.z = OfflineData[OfflineDataReadIndex].magnetic_field_z_mgauss;
    }
    else
    {
      BSP_SENSOR_MAG_GetAxes(&MagValue);
    }

    Serialize_s32(&Msg->Data[43], MagValue.x, 4);
    Serialize_s32(&Msg->Data[47], MagValue.y, 4);
    Serialize_s32(&Msg->Data[51], MagValue.z, 4);
  }
}
#ifdef BSP_IP_MEMS_INT1_PIN_NUM
/**
  * @brief  Force MEMS INT1 pin low
  * @param  None
  * @retval None
  */
static void MEMS_INT1_Force_Low(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = BSP_IP_MEMS_INT1_PIN_NUM;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BSP_IP_MEMS_INT1_GPIOX, &GPIO_InitStruct);

  HAL_GPIO_WritePin(BSP_IP_MEMS_INT1_GPIOX, BSP_IP_MEMS_INT1_PIN_NUM, GPIO_PIN_RESET);
}

/**
  * @brief  Configure MEMS INT1 pin to the default state
  * @param  None
  * @retval None
  */
static void MEMS_INT1_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = BSP_IP_MEMS_INT1_PIN_NUM;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BSP_IP_MEMS_INT1_GPIOX, &GPIO_InitStruct);
}
#endif

/**
  * @brief  Initialize DWT register for counting clock cycles purpose
  * @param  None
  * @retval None
  */
static void DWT_Init(void)
{
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  __DSB();
  DWT->LAR = DWT_LAR_KEY; /* Unlock access to register */
  __DSB();
  DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; /* Disable counter */
}

/**
  * @brief  Start counting clock cycles
  * @param  None
  * @retval None
  */
static void DWT_Start(void)
{
  DWT->CYCCNT = 0; /* Clear count of clock cycles */
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk; /* Enable counter */
}

/**
  * @brief  Stop counting clock cycles and calculate elapsed time in [us]
  * @param  None
  * @retval Elapsed time in [us]
  */
static uint32_t DWT_Stop(void)
{
  volatile uint32_t cycles_count = 0U;
  uint32_t system_core_clock_mhz = 0U;

  DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; /* Disable counter */
  cycles_count = DWT->CYCCNT; /* Read count of clock cycles */

  /* Calculate elapsed time in [us] */
  system_core_clock_mhz = SystemCoreClock / 1000000U;
  return cycles_count / system_core_clock_mhz;
}

#ifdef __cplusplus
}
#endif
