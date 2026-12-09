/**
  ******************************************************************************
  * @file    appli_perception.h
  * @author  SRA Application Team
  * @brief   Header for   appli_perception.c module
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
#ifndef __APPLI_PERCEPTION_H__
#define __APPLI_PERCEPTION_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
  
//typedef enum
//{
//    FSM_EXIT,
//    FSM_IDLE,
//    FSM_GO_AHEAD,
//    FSM_GO_BACK,
//    FSM_STOP,
//    FSM_ROTATE
//} fsm_state_list;
//
//typedef enum
//{
//    NORMAL_SPEED_STATE,
//    SLOW_SPEED_STATE,
//    NO_SPEED_STATE
//} speed_state_list;

/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void APPLI_Percep_FSM(void);


#ifdef __cplusplus
}
#endif

#endif /*__APPLI_PERCEPTION_H__ */
