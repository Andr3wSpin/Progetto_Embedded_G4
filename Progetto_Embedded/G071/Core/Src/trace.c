/**
  ******************************************************************************
  * @file    trace.c
  * @author  SRA-SAIL Application Team
  * @brief   This file handles the printing of various debug traces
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
#include "trace.h"
#include "stm32g0xx_hal.h"

/** @addtogroup User
  * @{
  */

/** @defgroup User
  * @brief
  * @{
  */

/* Global variables ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/
/**
* @brief  TraceHeader: This function is used print the timestamp , function name
*         depends on the flag.
* @param  func_name: function pointer.
* @param  mode: Flag
* @retval void
*/ 
void TraceHeader(const char* func_name, int mode)
{
  if (mode >= 0)
#if defined (__CC_ARM) || defined(__ARMCC_VERSION)
    printf("%d %s - ", HAL_GetTick(), func_name);
	#else
		printf("%lu %s - ", HAL_GetTick(), func_name);
#endif /* __CC_ARM */
  else
#if defined (__CC_ARM) || defined(__ARMCC_VERSION)
	printf("%d %s - <<<ERROR>>>", HAL_GetTick(), func_name);
#else
    printf("%lu %s - <<<ERROR>>>", HAL_GetTick(), func_name);
#endif /* __CC_ARM */
}

void TraceDumpHex(const char *message, const uint8_t* array, int size) {
    int i;
    unsigned char *p = (unsigned char *)array;
    printf("%s:", message);
    for (i = 0; i < size; i++) {
        if (i % 16 == 0 && i != 0)
            printf("\n\r");
        printf("0x%02x ", p[i]);
    }
    printf("\n\r");
}

/**
* @}
*/

/**
* @}
*/
/******************* (C) COPYRIGHT 2024 STMicroelectronics *****END OF FILE****/
