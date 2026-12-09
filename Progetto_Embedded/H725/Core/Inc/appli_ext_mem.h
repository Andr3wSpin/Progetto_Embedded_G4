/**
  ******************************************************************************
  * @file    appli_ext_mem.h
  * @author  SRA Application Team
  * @brief   Header for appli_ext_mem.c module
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
#ifndef __APPLI_EXT_MEM_H__
#define __APPLI_EXT_MEM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "aps6408.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
/*External PSRAM functions*/
void APPLI_EXTMEM_PSRAM_Init(void);
void APPLI_EXTMEM_PSRAM_PageWrite(void);
void APPLI_EXTMEM_PSRAM_PageRead(void);
void APPI_EXTMEM_NORFlash_Init(void);

#ifdef __cplusplus
}
#endif

#endif /*APPLI_EXT_MEM_H */
