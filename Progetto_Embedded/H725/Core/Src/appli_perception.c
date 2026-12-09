/**
******************************************************************************
* @file    appli_perception.c
* @author  SRA Application Team
* @brief   This file provides code for perception using ToF sensor. It includes
*          a finite state machine (FSM) to handle robot navigation, obstacle
*          detection, and payload building for communication.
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

/** @addtogroup MAIN_GROUP
* @{
*/

/** @defgroup SUB_GROUP
* @brief
* @{
*/


/* Global variables ----------------------------------------------------------*/
int8_t fsm_state = FSM_IDLE;
bool stopped_by_user = false;
bool new_data = false;
bool end_program = false;

int8_t speed_req = 0;
int8_t stat_req = FSM_IDLE;

uint8_t target_status_arr[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION];
float median_range_mm[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION];
float peak_rate[NB_TARGET][NB_SENSORS * SENSORS_RESOLUTION];
uint8_t TempBuffer[200] = {0};

extern VL53L8CX_Configuration 	Dev;
extern ROBO_ModeTypeDef ROBO_Mode;

/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
#define OBSTACLE_DISTANCE       95
#define PAYLD_IDX_START_TS      0
#define PAYLD_IDX_START_DIST    4
#define PAYLD_IDX_START_CD      132
#define PAYLD_IDX_START_OD      136
#define PAYLD_IDX_START_SOD     140
#define PAYLD_IDX_START_FS	144

#define BACKWARD                2
#define FORWARD                 1

#define MOTOR_STATUS_OK         0
#define MOTOR_SPEED_ERROR       1

#define MOTOR_MAX_SPEED         100
#define MOTOR_ROT_SPEED         30
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static uint32_t getBitSelector(int8_t selectedBitIndex);
static void setNthBit(uint32_t *packedValue, int8_t selectedBitIndex);
static uint32_t pack(bool unpacked [32]);
static float angle_to_rotate_deg, prev_angle_to_rotate_deg;

/* Functions Definition ------------------------------------------------------*/

/**
* @brief  Finite state machine for Perception
* @param  None
* @retval None
*/
void APPLI_Percep_FSM(void)
{
  uint8_t p_data_ready;
  uint8_t status = vl53l8cx_check_data_ready(&Dev, &p_data_ready);
  if (p_data_ready && status == VL53L8CX_STATUS_OK)
  {
    VL53L8CX_ResultsData Results;
    status = vl53l8cx_get_ranging_data(&Dev, &Results);
    if (status == VL53L8CX_STATUS_OK)
    {
      /* Data transformation*/
      for (int8_t row = 0; row < SENSORS_NB_ROW; ++row)
      {
        for (int8_t col = 0; col < SENSORS_NB_COL; ++col)
        {
          int16_t idx = row * SENSORS_NB_COL + col;
          int16_t rotated_idx = idx;
          /* Status Array handling */
          target_status_arr[0][rotated_idx] = Results.target_status[idx * VL53L8CX_NB_TARGET_PER_ZONE];
          /* Ranging Array handling */
          median_range_mm[0][rotated_idx] =
            (float)Results.distance_mm[idx * VL53L8CX_NB_TARGET_PER_ZONE];
          /* Peak Rate */
          peak_rate[0][rotated_idx] = (float)Results.signal_per_spad[idx * VL53L8CX_NB_TARGET_PER_ZONE];
        }
      }

    }

    for (int8_t row = 0; row < SENSORS_NB_ROW; ++row)
    {
      for (int8_t col = 0; col < SENSORS_NB_COL; ++col)
      {
        int16_t idx = row * SENSORS_NB_COL + col;
        (void)idx;  /*used to suppress the warning*/
        TRACE_I(TF_PERCEPTION,"%d\t",(int)median_range_mm[0][idx]);
      }
      TRACE_I(TF_PERCEPTION,"\n");
    }

    new_data = true;
  }
  else
  {
    HAL_Delay(DELAY_MS_5);
  }

  int8_t speed_req = 0;
  int8_t stat_req = FSM_IDLE;

  /* FSM START */
  if (new_data)
  {
    switch (fsm_state)
    {
    case FSM_IDLE:
#if DISPLAY_INFO
      TRACE_I(TF_PERCEPTION,"FSM STATE: FSM_IDLE\n");
#endif
      if (!stopped_by_user)
      {

#if RUN_CLIFF_DETECT
        cliffd_run(median_range_mm);
#endif	/* RUN_CLIFF_DETECT*/

#if RUN_SMALL_OBJ_DETECT
        SOD_run(peak_rate, target_status_arr);
#endif /* RUN_SMALL_OBJ_DETECT */

        /* Update the robot speed and state */
        if (ROBO_Mode == ROBO_AUTOPILOT)
        {
          navigation(median_range_mm[0], &speed_req, &stat_req);
        }
        else if (ROBO_Mode == ROBO_FOLLOWME)
        {
          follow_me(median_range_mm[0], &stat_req);
        }

        if (stat_req == FSM_GO_AHEAD)
        {
          fsm_state = stat_req;
          /* Start moving */
          MTR_CTRL_CommandHdlr(MTR_CMD_START);
        }
        else
        {
          fsm_state = stat_req;
        }
      }
      else
      {
        TRACE_I(TF_PERCEPTION,"Stop requested by user\n-->EXIT PROGRAM\n");
        fsm_state = FSM_EXIT;
      }
      break;

    case FSM_GO_AHEAD:
#if DISPLAY_INFO
      TRACE_I(TF_PERCEPTION,"FSM STATE: FSM_GO_AHEAD\n");
#endif

#if RUN_CLIFF_DETECT
      cliffd_run(median_range_mm);
#endif	/* RUN_CLIFF_DETECT*/

#if RUN_SMALL_OBJ_DETECT
      SOD_run(peak_rate, target_status_arr); /* TODO: fix*/
#endif /* RUN_SMALL_OBJ_DETECT*/

      /* Update the robot speed and state */
      if (ROBO_Mode == ROBO_AUTOPILOT)
      {
        navigation(median_range_mm[0], &speed_req, &stat_req);
      }
      else if (ROBO_Mode == ROBO_FOLLOWME)
      {
        follow_me(median_range_mm[0], &stat_req);
      }
      MTR_CTRL_CommandHdlr(MTR_CMD_START);
      if (stat_req != FSM_GO_AHEAD)
      {
        fsm_state = FSM_STOP;
      }
      /* Movement stop requested by user */
      if (stopped_by_user)
      {
        fsm_state = FSM_STOP;

        stat_req = FSM_EXIT;
        TRACE_I(TF_PERCEPTION,"Stop requested by user from FSM_GO_AHEAD\n-->EXIT PROGRAM\n");
      }
      break;

    case FSM_GO_BACK:

#if RUN_CLIFF_DETECT
      cliffd_run(median_range_mm);
#endif /* RUN_CLIFF_DETECT*/

#if RUN_SMALL_OBJ_DETECT
      SOD_run(peak_rate, target_status_arr); /* TODO: fix*/
#endif /*RUN_SMALL_OBJ_DETECT*/

      /* Movement stop requested by user */
      if (stopped_by_user)
      {
        fsm_state = FSM_STOP;
        TRACE_I(TF_PERCEPTION,"Stop requested by user from FSM_GO_BACK\n-->EXIT PROGRAM\n");

        stat_req = FSM_EXIT;
      }
      break;

    case FSM_ROTATE:; /* TODO: fix*/
#if DISPLAY_INFO
    TRACE_I(TF_PERCEPTION,"FSM STATE: FSM_ROTATE\n");
#endif
    /* Choose which direction to take */
    if (ROBO_Mode == ROBO_AUTOPILOT)
    {
      MTR_CTRL_CommandHdlr(MTR_CMD_ANGLE_CONTROL_RIGHT);
    }
    else if (ROBO_Mode == ROBO_FOLLOWME)
    {
      uint8_t cmd_rotate[5];
      cmd_rotate[0] = 0x25;
      cmd_rotate[1] = 0x00;

      prev_angle_to_rotate_deg = angle_to_rotate_deg;
      angle_to_rotate_deg = follow_me_get_angle();
      if(prev_angle_to_rotate_deg == angle_to_rotate_deg)
      {
        if (angle_to_rotate_deg > 0)
        {
          cmd_rotate[2] = 'R';
        }
        else
        {
          cmd_rotate[2] = 'L';
        }
        cmd_rotate[4] = abs((int)angle_to_rotate_deg);
        MTR_CTRL_DataParsing(cmd_rotate, sizeof(cmd_rotate));
        TRACE_I(TF_PERCEPTION,"Angle: %f\n", angle_to_rotate_deg);
      }
    }

    if (stopped_by_user)
    {
      fsm_state = FSM_EXIT;
      TRACE_I(TF_PERCEPTION,"Stop requested by user from FSM_GO_ROTATE\n-->EXIT PROGRAM\n");

    }
    else
    {
      fsm_state = FSM_IDLE; /* After rotation, we go back to the beginning of a movement*/
    }
    break;

    case FSM_STOP:
#if DISPLAY_INFO
      TRACE_I(TF_PERCEPTION,"FSM STATE: FSM_STOP\n");
#endif
      /* Stop motor */
      MTR_CTRL_CommandHdlr(MTR_CMD_STOP);
      if (stopped_by_user)
      {
        fsm_state = FSM_EXIT;
        TRACE_I(TF_PERCEPTION,"Stop requested by user from FSM_STOP\n-->EXIT PROGRAM\n");

        break;
      }
      /* RUN_CLIFF_DETECT */
#if RUN_CLIFF_DETECT
      cliffd_run(median_range_mm);
#endif

#if RUN_SMALL_OBJ_DETECT
      SOD_run(peak_rate, target_status_arr);
#endif /* RUN_SMALL_OBJ_DETECT*/

      /* Once the robot is stopped, we can rotate it to avoid the obstacle */
      fsm_state = stat_req;
      break;

    case FSM_EXIT:
      end_program = true;
      TRACE_I(TF_PERCEPTION,"FSM EXIT ==> LEAVING\n");
      break;
    }
    new_data = false;
    HAL_Delay(DELAY_MS_5);

    /* Build payload */
    /* Build Timestamp Payload */
    uint32_t timestamp = HAL_GetTick();
    TempBuffer[PAYLD_IDX_START_TS] = (timestamp >> 24) & 0xFF;
    TempBuffer[PAYLD_IDX_START_TS+1] = (timestamp >> 16) & 0xFF;
    TempBuffer[PAYLD_IDX_START_TS+2] = (timestamp >> 8) & 0xFF;
    TempBuffer[PAYLD_IDX_START_TS+3] = timestamp & 0xFF;

    /* Build Range Payload */
    uint32_t range_idx_offset = 0;
    for(uint8_t idx = 0; idx<SENSORS_RESOLUTION; ++idx)
    {
      uint16_t zone_range =  (uint16_t)median_range_mm[0][idx];
      TempBuffer[PAYLD_IDX_START_DIST+range_idx_offset] = (zone_range >> 8) & 0xFF;
      TempBuffer[PAYLD_IDX_START_DIST+range_idx_offset+1] = zone_range & 0xFF;
      range_idx_offset = range_idx_offset + 2;
    }

    /* Build Cliff Detect Payload */
    bool cd_bool_flag[32];
    for(int8_t cd_flag_zone_idx= 0; cd_flag_zone_idx< 32; ++cd_flag_zone_idx) /* TODO: Fix Hard Coded */
    {
      cd_bool_flag[cd_flag_zone_idx] = cliffd_get_detection_flag_zone(cd_flag_zone_idx);
    }
    uint32_t cliffd_value = pack(cd_bool_flag);

    TempBuffer[PAYLD_IDX_START_CD] = (cliffd_value >> 24) & 0xFF;
    TempBuffer[PAYLD_IDX_START_CD+1] = (cliffd_value >> 16) & 0xFF;
    TempBuffer[PAYLD_IDX_START_CD+2] = (cliffd_value >> 8) & 0xFF;
    TempBuffer[PAYLD_IDX_START_CD+3] = cliffd_value & 0xFF;

    /* Build Obstacle Detect Payload */
    bool od_bool_flag[32];
    for(int8_t od_flag_idx= 0; od_flag_idx< 32; ++od_flag_idx) /* TODO: Fix Hard Coded */
    {
      if(median_range_mm[0][od_flag_idx] < OBSTACLE_DISTANCE)
      {
        od_bool_flag[od_flag_idx] = true;
      }
      else
      {
        od_bool_flag[od_flag_idx] = false;
      }

    }

    uint32_t od_value = pack(od_bool_flag);
    TempBuffer[PAYLD_IDX_START_OD] = (od_value >> 24) & 0xFF;
    TempBuffer[PAYLD_IDX_START_OD+1] = (od_value >> 16) & 0xFF;
    TempBuffer[PAYLD_IDX_START_OD+2] = (od_value >> 8) & 0xFF;
    TempBuffer[PAYLD_IDX_START_OD+3] = od_value & 0xFF;

    /* Build Small Object Detect Payload */
    bool sod_bool_flag[32];
    for(int8_t sod_row_idx= 0; sod_row_idx< 4; ++sod_row_idx)
    {
      for(int8_t sod_col_idx= 0; sod_col_idx< 8; ++sod_col_idx)
      {
        bool detectionFlag = false;
        SOD_get_zone_detection_flag(0, sod_col_idx, sod_row_idx, &detectionFlag);
        sod_bool_flag[31-(sod_row_idx*8+(7-sod_col_idx))] = detectionFlag;
      }
    }

    uint32_t sod_value = pack(sod_bool_flag);

    TempBuffer[PAYLD_IDX_START_SOD] = (sod_value >> 24) & 0xFF;
    TempBuffer[PAYLD_IDX_START_SOD+1] = (sod_value >> 16) & 0xFF;
    TempBuffer[PAYLD_IDX_START_SOD+2] = (sod_value >> 8) & 0xFF;
    TempBuffer[PAYLD_IDX_START_SOD+3] = sod_value & 0xFF;

    /* Build Floor Sensing Payload */
    uint8_t FS_predict = 2;
    uint8_t FS_proba[3] = {(uint8_t)10,(uint8_t)20,(uint8_t)70};
    TempBuffer[PAYLD_IDX_START_FS] = FS_proba[0];
    TempBuffer[PAYLD_IDX_START_FS+1] = FS_proba[1];
    TempBuffer[PAYLD_IDX_START_FS+2] = FS_proba[2];
    TempBuffer[PAYLD_IDX_START_FS+3] = FS_predict;
  }
  /********************************* END OF FSM *********************************/

  /* USER CODE END WHILE */

  /* USER CODE BEGIN 3 */
  TRACE_I(TF_PERCEPTION,"robot demo done.\n-->END PROGRAM\n\r\n");
}

static uint32_t getBitSelector(int8_t selectedBitIndex){
  return 1<<selectedBitIndex;
};

static void setNthBit(uint32_t *packedValue, int8_t selectedBitIndex)
{
  *packedValue = *packedValue | getBitSelector(selectedBitIndex);
}

static uint32_t pack(bool unpacked [32])
{
  uint32_t packedValue=0;
  for(int8_t idx=0; idx<32; ++idx)
  {
    if(unpacked[idx])
    {
      setNthBit(&packedValue, idx);
    }
  }
  return packedValue;
}
/**
* @}
*/

/**
* @}
*/
