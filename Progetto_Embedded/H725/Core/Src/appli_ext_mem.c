/**
******************************************************************************
* @file    appli_ex_mem.c
* @author  SRA Application Team
* @brief   This file provides code for the external flash application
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

/* Global variables ----------------------------------------------------------*/
extern OSPI_HandleTypeDef hospi2;
/* Private typedef -----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
#define SIZE_KB                 1U                    /*The size in kilobytes */
#define SIZE_BYTES (SIZE_KB * 1024U)                  /* Convert size to bytes*/
/* Private variables ---------------------------------------------------------*/
uint8_t aRxBuffer[1024];       /*128 byte buffer to store data read from PSRAM*/
uint8_t aTxBuffer[] = "External PSRAM initialised and working with STM32H725IGT6";
uint8_t buffer[SIZE_BYTES];
/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/
/**
* @brief  Function to initialise the external flash
* @param  None
* @retval None
*/
void APPLI_EXTMEM_PSRAM_Init(void)
{
  /*Set the OctoSPI Reset Pin*/
  HAL_GPIO_WritePin(PG3_OCTO_P1_RST_GPIO_Port, PG3_OCTO_P1_RST_Pin, GPIO_PIN_SET);
  Psram_Init();                       /*Function call for psram initialisation*/
  TRACE_I(TF_GENERIC, "External PSRAM: APS6408L initialised succesfully\r\n");
}
/**
* @brief  Function for external PSRAM Page Write
* @param  None
* @retval None
*/
void APPLI_EXTMEM_PSRAM_PageWrite(void)
{
  /* Driver function for Page write with EnabledMemMapped function disabled
  * Comment the EnabledMemMapped() function in Psram_Init function in order to use this function
  * Using this function along with EnabledMemMapped() will lead to deadlock
  * Refer STM32H725IGT6 errata for more details
  */
  /*Driver function for Page write with EnabledMemMapped function*/
  Psram_MapWrite_U8((uint8_t *)aTxBuffer, 0, ((sizeof(aTxBuffer) / sizeof(*(aTxBuffer)))-1));
}
/**
* @brief  Function for external PSRAM Page Read
* @param  None
* @retval None
*/
void APPLI_EXTMEM_PSRAM_PageRead(void)
{
  /* Driver function for Page write with EnabledMemMapped function disabled
  * Comment the EnabledMemMapped() function in Psram_Init function in order to use this function
  * Using this function along with EnabledMemMapped() will lead to deadlock
  * Refer STM32H725IGT6 errata for more details
  */
  /*Driver function for Page Read with EnabledMemMapped function*/
  Psram_MapRead_U8((uint8_t *)aRxBuffer, 0, ((sizeof(aTxBuffer) / sizeof(*(aTxBuffer)))-1));
}
/**
* @brief  Initializes the external NOR Flash memory.
*         This function performs a series of checks to verify the
*         Manufacturer/Device ID, Unique ID, and JEDEC ID of the NOR Flash.
*         If all checks are successful, it enables the memory-mapped mode.
* @param  None
* @retval None
*/
void APPI_EXTMEM_NORFlash_Init(void)
{
    int32_t status = W25Q128J_OK;

    /* Read Manufacturer/Device ID */
    if (w25q128j_ReadDeviceID(&hospi2) != W25Q128J_OK)
    {
        status = W25Q128J_ERROR;
    }

    /* Read Unique ID */
    if (w25q128j_ReadUniqueID(&hospi2) != W25Q128J_OK)
    {
        status = W25Q128J_ERROR;
    }

    /* Read JEDEC ID */
    if (w25q128j_ReadJEDECID(&hospi2) != W25Q128J_OK)
    {
        status = W25Q128J_ERROR;
    }

    /* status check */
    if (status == W25Q128J_OK)
    {
      TRACE_I(TF_GENERIC, "External NOR Flash: W25Q128JV initialised succesfully\r\n");
    }
    else
    {
      TRACE_I(TF_GENERIC, "External NOR Flash: W25Q128JV initialisation failed\r\n");
    }
}
