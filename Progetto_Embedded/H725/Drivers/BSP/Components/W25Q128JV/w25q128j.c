/**
  ******************************************************************************
  * @file    w25q128j.c
  * @author  MCD Application Team
  * @brief   This file provides the W25Q128JV FLASH driver.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.s
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <stddef.h>
#include <stdint.h>
#include "stm32h725xx.h"
#include "stm32h7xx_hal.h"
#include "octospi.h"
#include "w25q128j.h"


/**
* @breif This function read the Manufacturer/Device ID
* @param Ctx OSPI handle
*
*/

int32_t w25q128j_ReadDeviceID(OSPI_HandleTypeDef *Ctx)
{

  uint8_t ID_DEVICE[2];
  OSPI_RegularCmdTypeDef  sCommand = {0};

  sCommand.OperationType         = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

#if(READ_DATA)
  sCommand.Instruction   	   = W25Q128J_READ_ID_CMD;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.Instruction   	   = W25Q128J_READ_ID_DUAL_CMD;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.Instruction       = W25Q128J_READ_ID_QUAD_CMD;
#endif
  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

#if(READ_DATA)
  sCommand.AddressMode   	   = HAL_OSPI_ADDRESS_1_LINE;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.AddressMode   	   = HAL_OSPI_ADDRESS_2_LINES;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.AddressMode       = HAL_OSPI_ADDRESS_4_LINES;
#endif
  sCommand.Address               = 0x000000;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;


#if(READ_DATA)
  sCommand.DataMode              = HAL_OSPI_DATA_1_LINE;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.DataMode          = HAL_OSPI_DATA_2_LINES;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.DataMode          = HAL_OSPI_DATA_4_LINES;
#endif


  sCommand.NbData                = 2U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;

#if(READ_DATA)
  sCommand.DummyCycles       = 16U;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.DummyCycles       = 4U;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.DummyCycles       = 6U;
#endif

  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  /*Send the command*/
  if(HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  /* Read function */

  if(HAL_OSPI_Receive(Ctx,ID_DEVICE, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @breif This function read the Unique ID
* @param Ctx OSPI handle
*
*/

int32_t w25q128j_ReadUniqueID(OSPI_HandleTypeDef *Ctx)
{

  uint8_t Unique_ID[8];
  OSPI_RegularCmdTypeDef  sCommand = {0};

  sCommand.OperationType         = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction   	       = W25Q128J_READ_UNIQUE_ID_CMD;

  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address               = 0x000000;
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode              = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData                = 8U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles           = 32U;
  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  /*Send the command*/
  if(HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  /* Read function */

  if(HAL_OSPI_Receive(Ctx,Unique_ID, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}


/**
* @breif This function read the JEDEC ID
* @param Ctx OSPI handle
*
*/

int32_t w25q128j_ReadJEDECID(OSPI_HandleTypeDef *Ctx)
{

  uint8_t JEDEC_ID[3];
  OSPI_RegularCmdTypeDef  sCommand = {0};

  sCommand.OperationType         = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction   	       = W25Q128J_FREAD_JEDEC_ID_CMD;

  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address               = 0U;
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode              = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData                = 3U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles           = 0U;
  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  /*Send the command*/
  if(HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  /* Read function */

  if(HAL_OSPI_Receive(Ctx,JEDEC_ID, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}


/**
* @breif This function send a write enable and wait it is effective
* @param Ctx OSPI handle
*/

int32_t w25q128j_WriteEnable(OSPI_HandleTypeDef *Ctx)
{

  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig  = {0};

  sCommand.OperationType         = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction   	       = W25Q128J_WRITE_ENABLE_CMD;
  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address               = 0U;
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode              = HAL_OSPI_DATA_NONE;
  sCommand.NbData                = 0U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles           = 0U;
  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  /*Configure the command*/
  if(HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  /* Configure automatic polling mode to wait for write enabling */
  sCommand.Instruction = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.DataMode    = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData      = 1U;

  if(HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  sConfig.Match         = W25Q128J_SR_WEL;
  sConfig.Match         = W25Q128J_SR_WEL;
  sConfig.MatchMode     = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval      = W25Q128J_AUTO_POLLING_INTERVAL;

  if(HAL_OSPI_AutoPolling(Ctx, &sConfig, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @breif This function read the SR of the memory and wait the EOP
* @param Ctx OSPI handle
*/

int32_t w25q128j_AutoPollingMemReady(OSPI_HandleTypeDef *Ctx)
{

  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig  = {0};

  /* Configure automatic polling mode to wait for memory ready ------ */
  sCommand.OperationType 		   = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction   	       = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address               = 0U;
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode              = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData                = 1U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles           = 0U;
  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  /*Configure the command*/
  if(HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  sConfig.Match 					= W25Q128J_MEMORY_READY_MATCH_Value;
  sConfig.Mask  					= W25Q128J_MEMORY_READY_MASK_Value;
  sConfig.MatchMode   		    = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop 			= HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval      			= W25Q128J_AUTO_POLLING_INTERVAL;

  if(HAL_OSPI_AutoPolling(Ctx, &sConfig, HAL_OSPI_TIMEOUT_DEFAULT_VALUE))
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}


/**
* @brief  This function configure the burst with wrap parameter.
* @param  Ctx OSPI handle
* @param  burst_parameter Burst parameter
*
*/
int32_t W25Q128J_SetBurstWithWrap(OSPI_HandleTypeDef *Ctx, uint8_t burst_parameter)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  uint8_t buf[1] = {0};

  /*Read status register*/
  sCommand.OperationType 		   = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction   	       = SET_BURST_WRAP_CMD;
  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address               = 0U;
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_32_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode              = HAL_OSPI_DATA_4_LINES;
  sCommand.NbData                = 1U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles           = 6U;
  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  buf[0] = burst_parameter;

  /* Configure the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }
  /* Write burst parameter */
  if (HAL_OSPI_Transmit(Ctx, buf, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}


/**
* @brief  Reads an amount of data from the QuadSPI memory.
* @param  Ctx OSPI handle
* @param  pData Pointer to data to be read
* @param  ReadAddr Read start address
* @param  Size Size of data to read
*
*/
int32_t W25Q128J_Read(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t ReadAddr, uint32_t Size)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};

  /* Initialize the read command */
  sCommand.OperationType 		   	   = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId              	   = HAL_OSPI_FLASH_ID_1;

#if(READ_DATA)
  sCommand.Instruction   	       = W25Q128J_READ_DATA_CMD;
#endif
#if(FAST_READ_DATA)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_CMD;
#endif
#if(FAST_READ_DUAL_Output)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_DUAL_OUT_CMD;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_DUAL_INOUT_CMD;
#endif
#if(FAST_READ_QUAD_OUT)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_QUAD_OUT_CMD;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_QUAD_INOUT_CMD;
#endif

  sCommand.InstructionMode       	   = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize           = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode        = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                   = ReadAddr;

#if(READ_DATA | FAST_READ_DATA | FAST_READ_DUAL_Output |FAST_READ_QUAD_OUT )
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_1_LINE;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_2_LINES;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_4_LINES;
#endif

  sCommand.AddressSize           	   = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode            = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        	   = 0U;
  sCommand.AlternateBytesMode        = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	       = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode     = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

#if(READ_DATA | FAST_READ_DATA)
  sCommand.DataMode              = HAL_OSPI_DATA_1_LINE;
#endif
#if(FAST_READ_DUAL_Output| FAST_READ_DUAL_INOUT)
  sCommand.DataMode              = HAL_OSPI_DATA_2_LINES;
#endif
#if(FAST_READ_QUAD_OUT | FAST_READ_QUAD_INOUT)
  sCommand.DataMode              = HAL_OSPI_DATA_4_LINES;
#endif

  sCommand.NbData                    = Size;
  sCommand.DataDtrMode               = HAL_OSPI_DATA_DTR_DISABLE;

#if(READ_DATA)
  sCommand.DummyCycles               = 0U;
#endif
#if(FAST_READ_DATA|FAST_READ_DUAL_Output |FAST_READ_QUAD_OUT  )
  sCommand.DummyCycles           = W25Q128J_DUMMY_CYCLE;
#endif
#if( FAST_READ_DUAL_INOUT)
  sCommand.DummyCycles           = W25Q128J_DUMMY_CYCLE_DUAL_FAST_READ;
#endif
#if(FAST_READ_QUAD_INOUT )
  sCommand.DummyCycles           = W25Q128J_DUMMY_CYCLE_QUAD_FAST_READ;
#endif

  sCommand.DQSMode               	   = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode                  = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  if (HAL_OSPI_Receive(Ctx, pData, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @brief  Reads an amount of data from the QSPI memory via DMA.
* @param  Ctx OSPI handle
* @param  pData Pointer to data to be read
* @param  ReadAddr Read start address
* @param  Size Size of data to read

*/
int32_t W25Q128J_Read_DMA(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t ReadAddr, uint32_t Size)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};

  /* Initialize the read command */
  sCommand.OperationType 		       = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId                   = HAL_OSPI_FLASH_ID_1;

#if(READ_DATA)
  sCommand.Instruction   	       = W25Q128J_READ_DATA_CMD;
#endif
#if(FAST_READ_DATA)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_CMD;
#endif
#if(FAST_READ_DUAL_Output)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_DUAL_OUT_CMD;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_DUAL_INOUT_CMD;
#endif
#if(FAST_READ_QUAD_OUT)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_QUAD_OUT_CMD;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.Instruction   	       = W25Q128J_FAST_READ_QUAD_INOUT_CMD;
#endif

  sCommand.InstructionMode           = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize           = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode        = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                   = ReadAddr;

#if(READ_DATA | FAST_READ_DATA | FAST_READ_DUAL_Output |FAST_READ_QUAD_OUT )
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_1_LINE;
#endif
#if(FAST_READ_DUAL_INOUT)
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_2_LINES;
#endif
#if(FAST_READ_QUAD_INOUT)
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_4_LINES;
#endif

  sCommand.AddressSize               = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode            = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes            = 0U;
  sCommand.AlternateBytesMode        = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	       = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode     = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

#if(READ_DATA | FAST_READ_DATA)
  sCommand.DataMode              = HAL_OSPI_DATA_1_LINE;
#endif
#if(FAST_READ_DUAL_Output| FAST_READ_DUAL_INOUT)
  sCommand.DataMode              = HAL_OSPI_DATA_2_LINES;
#endif
#if(FAST_READ_QUAD_OUT | FAST_READ_QUAD_INOUT)
  sCommand.DataMode              = HAL_OSPI_DATA_4_LINES;
#endif

  sCommand.NbData                	   = Size;
  sCommand.DataDtrMode               = HAL_OSPI_DATA_DTR_DISABLE;

#if(READ_DATA)
  sCommand.DummyCycles           = 0U;
#endif
#if(FAST_READ_DATA|FAST_READ_DUAL_Output |FAST_READ_QUAD_OUT  )
  sCommand.DummyCycles           = W25Q128J_DUMMY_CYCLE;
#endif
#if( FAST_READ_DUAL_INOUT)
  sCommand.DummyCycles           = W25Q128J_DUMMY_CYCLE_DUAL_FAST_READ;
#endif
#if(FAST_READ_QUAD_INOUT )
  sCommand.DummyCycles           = W25Q128J_DUMMY_CYCLE_QUAD_FAST_READ;
#endif

  sCommand.DQSMode               	   = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode                  = HAL_OSPI_SIOO_INST_EVERY_CMD;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  if (HAL_OSPI_Receive_DMA(Ctx, pData) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}


/**
* @brief  Writes an amount of data to the QSPI memory.
* @param  Ctx OSPI handle
* @param  pData Pointer to data to be written
* @param  WriteAddr Write start address
* @param  Size Size of data to write
* @
*/
int32_t W25Q128J_Program(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t WriteAddr, uint32_t Size)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};

  /* Enable write operations ---------------------------------------- */
  sCommand.OperationType      	= HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            	= HAL_OSPI_FLASH_ID_1;

#if(PAGE_PROGRAM)
  sCommand.Instruction        	= W25Q128J_PAGE_PROG_CMD;
#endif

#if(QUAD_INPUT_PAGE_PROGRAM)
  sCommand.Instruction        	= W25Q128J_QUAD_PAGE_PROG_CMD;
#endif

  sCommand.InstructionMode    	= HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    	= HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode 	= HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;


  sCommand.AddressMode        	= HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressDtrMode     	= HAL_OSPI_ADDRESS_DTR_DISABLE;
  sCommand.AddressSize        	= HAL_OSPI_ADDRESS_24_BITS;
  sCommand.Address            	= WriteAddr;

#if(PAGE_PROGRAM)
  sCommand.DataMode           	= HAL_OSPI_DATA_1_LINE;
#endif

#if(QUAD_INPUT_PAGE_PROGRAM)
  sCommand.DataMode           	= HAL_OSPI_DATA_4_LINES;
#endif

  sCommand.DataDtrMode        	= HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.NbData             	= Size;

  sCommand.DummyCycles        	= 0;
  sCommand.DQSMode            	= HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           	= HAL_OSPI_SIOO_INST_EVERY_CMD;

  /* Enable write operations */
  if(w25q128j_WriteEnable(Ctx) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Transmission of the data */
  if(HAL_OSPI_Transmit(Ctx, pData, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure automatic polling mode to wait for end of program */
  if (w25q128j_AutoPollingMemReady(Ctx) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }


  return W25Q128J_OK;
}


/**
* @brief  Writes an amount of data to the QSPI memory via DMA.
* @param  Ctx OSPI handle
* @param  pData Pointer to data to be written
* @param  WriteAddr Write start address
* @param  Size Size of data to write
* @
*/
int32_t W25Q128J_Program_DMA(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t WriteAddr, uint32_t Size)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};

  /* Enable write operations ---------------------------------------- */
  sCommand.OperationType      	= HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId            	= HAL_OSPI_FLASH_ID_1;

#if(PAGE_PROGRAM)
  sCommand.Instruction        	= W25Q128J_PAGE_PROG_CMD;
#endif

#if(QUAD_INPUT_PAGE_PROGRAM)
  sCommand.Instruction        	= W25Q128J_QUAD_PAGE_PROG_CMD;
#endif

  sCommand.InstructionMode    	= HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    	= HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode 	= HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;


  sCommand.AddressMode        	= HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressDtrMode     	= HAL_OSPI_ADDRESS_DTR_DISABLE;
  sCommand.AddressSize        	= HAL_OSPI_ADDRESS_24_BITS;
  sCommand.Address            	= WriteAddr;

#if(PAGE_PROGRAM)
  sCommand.DataMode           	= HAL_OSPI_DATA_1_LINE;
#endif

#if(QUAD_INPUT_PAGE_PROGRAM)
  sCommand.DataMode           	= HAL_OSPI_DATA_4_LINES;
#endif

  sCommand.DataDtrMode        	= HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.NbData             	= Size;

  sCommand.DummyCycles        	= 0;
  sCommand.DQSMode            	= HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode           	= HAL_OSPI_SIOO_INST_EVERY_CMD;

  /* Enable write operations */
  if(w25q128j_WriteEnable(Ctx) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Transmission of the data */
  if(HAL_OSPI_Transmit_DMA(Ctx, pData) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure automatic polling mode to wait for end of program */
  if (w25q128j_AutoPollingMemReady(Ctx) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }


  return W25Q128J_OK;
}

/**
* @brief  Erases the specified sector of the QSPI memory.
* @param Ctx OSPI handle
* @param  SectorAddress Sector address to erase
*
*/
int32_t W25Q128J_SectorErase(OSPI_HandleTypeDef *Ctx, uint32_t SectorAddress)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  /* Sector Erase: 8-bit cmd, 32-bit Sector Address */
  sCommand.OperationType          = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId                = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction            = W25Q128J_SECTOR_ERASE_CMD;
  sCommand.InstructionMode        = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize        = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode     = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                = SectorAddress;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressSize            = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode         = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode               = HAL_OSPI_DATA_NONE;
  sCommand.NbData                 = 0U;
  sCommand.DataDtrMode            = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles            = 0U;
  sCommand.DQSMode                = HAL_OSPI_DQS_DISABLE;

  /* Enable write operations */
  if (w25q128j_WriteEnable(Ctx) != W25Q128J_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Send the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Configure automatic polling mode to wait for end of erase */
  sCommand.Instruction            = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.Address                = 0x0;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_NONE;
  sCommand.DataMode               = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData             	= 1U;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  sConfig.Match              	  	= W25Q128J_MEMORY_READY_MATCH_Value;
  sConfig.Mask              	  	= W25Q128J_MEMORY_READY_MASK_Value;
  sConfig.MatchMode               = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop           = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval                = W25Q128J_AUTO_POLLING_INTERVAL;

  if (HAL_OSPI_AutoPolling(Ctx, &sConfig, W25Q128J_SUBBLOCK_ERASE_MAX_TIME) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @brief  Erases the specified SubBlock of the QSPI memory.
* @param  Ctx OSPI handle
* @param  SubBlockAddress SubBlock address to erase
*
*/
int32_t W25Q128J_SubBlockErase(OSPI_HandleTypeDef *Ctx, uint32_t SubBlockAddress)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  /* Sector Erase: 8-bit cmd, 32-bit Sector Address */
  sCommand.OperationType          = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId                = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction            = W25Q128J_BLOCK_ERASE_32K_CMD;
  sCommand.InstructionMode        = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize        = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode     = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                = SubBlockAddress;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressSize            = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode         = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode               = HAL_OSPI_DATA_NONE;
  sCommand.NbData                 = 0U;
  sCommand.DataDtrMode            = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles            = 0U;
  sCommand.DQSMode                = HAL_OSPI_DQS_DISABLE;

  /* Enable write operations */
  if (w25q128j_WriteEnable(Ctx) != W25Q128J_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Send the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Configure automatic polling mode to wait for end of erase */
  sCommand.Instruction            = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.Address                = 0x0;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_NONE;
  sCommand.DataMode               = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData             	  = 1U;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  sConfig.Match              	  = W25Q128J_MEMORY_READY_MATCH_Value;
  sConfig.Mask              	  = W25Q128J_MEMORY_READY_MASK_Value;
  sConfig.MatchMode               = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop           = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval                = W25Q128J_AUTO_POLLING_INTERVAL;

  if (HAL_OSPI_AutoPolling(Ctx, &sConfig, W25Q128J_SUBBLOCK_ERASE_MAX_TIME) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}


/**
* @brief  Erases the specified Block of the QSPI memory.
* @param Ctx OSPI handle
* @param  BlockAddress Block address to erase
*
*/
int32_t W25Q128J_BlockErase(OSPI_HandleTypeDef *Ctx, uint32_t BlockAddress)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  /* Sector Erase: 8-bit cmd, 32-bit Sector Address */
  sCommand.OperationType          = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId                = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction            = W25Q128J_BLOCK_ERASE_64K_CMD;
  sCommand.InstructionMode        = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize        = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode     = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                = BlockAddress;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressSize            = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode         = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode               = HAL_OSPI_DATA_NONE;
  sCommand.NbData                 = 0U;
  sCommand.DataDtrMode            = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles            = 0U;
  sCommand.DQSMode                = HAL_OSPI_DQS_DISABLE;

  /* Enable write operations */
  if (w25q128j_WriteEnable(Ctx) != W25Q128J_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Send the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Configure automatic polling mode to wait for end of erase */
  sCommand.Instruction            = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.Address                = 0x0;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_NONE;
  sCommand.DataMode               = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData             	  = 1U;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  sConfig.Match              	  = W25Q128J_MEMORY_READY_MATCH_Value;
  sConfig.Mask              	  = W25Q128J_MEMORY_READY_MASK_Value;
  sConfig.MatchMode               = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop           = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval                = W25Q128J_AUTO_POLLING_INTERVAL;

  if (HAL_OSPI_AutoPolling(Ctx, &sConfig, W25Q128J_BLOCK_ERASE_MAX_TIME) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @brief  Whole chip erase.
* @param Ctx OSPI handle
*
*/
int32_t W25Q128J_ChipErase(OSPI_HandleTypeDef *Ctx)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig = {0};

  /* Sector Erase: 8-bit cmd, 32-bit Sector Address */
  sCommand.OperationType          = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId                = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction            = W25Q128J_CHIP_ERASE_CMD;
  sCommand.InstructionMode        = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize        = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode     = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                = 0U;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize            = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode         = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode               = HAL_OSPI_DATA_NONE;
  sCommand.NbData                 = 0U;
  sCommand.DataDtrMode            = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DummyCycles            = 0U;
  sCommand.DQSMode                = HAL_OSPI_DQS_DISABLE;

  /* Enable write operations */
  if (w25q128j_WriteEnable(Ctx) != W25Q128J_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Send the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  /* Configure automatic polling mode to wait for end of erase */
  sCommand.Instruction            = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.Address                = 0x0;
  sCommand.AddressMode            = HAL_OSPI_ADDRESS_NONE;
  sCommand.DataMode               = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData             	  = 1U;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  sConfig.Match              	  = W25Q128J_MEMORY_READY_MATCH_Value;
  sConfig.Mask              	  = W25Q128J_MEMORY_READY_MASK_Value;
  sConfig.MatchMode               = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop           = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval                = W25Q128J_AUTO_POLLING_INTERVAL;

  if (HAL_OSPI_AutoPolling(Ctx, &sConfig, W25Q128J_CHIP_ERASE_MAX_TIME) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @brief  Configure the Memory Mapped mode.
* @param Ctx OSPI handle
*
*/
int32_t W25Q128J_EnableMemoryMappedMode(OSPI_HandleTypeDef *Ctx)
{

  OSPI_RegularCmdTypeDef   sCommand;
  OSPI_MemoryMappedTypeDef sMemMappedCfg;

  /* Initialize the command */

  sCommand.OperationType      	= HAL_OSPI_OPTYPE_WRITE_CFG;
  sCommand.FlashId            	= HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction        	= W25Q128J_PAGE_PROG_CMD;
  sCommand.InstructionMode    	= HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    	= HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode 	= HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address            	= 0U;
  sCommand.AddressMode        	= HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressSize            = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode     	= HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode           	= HAL_OSPI_DATA_1_LINE;
  sCommand.NbData                 = 0U;
  sCommand.DataDtrMode            = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DQSMode                = HAL_OSPI_DQS_DISABLE;
  sCommand.DummyCycles            = 0;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  sCommand.OperationType      	= HAL_OSPI_OPTYPE_READ_CFG;
  sCommand.FlashId            	= HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction        	= W25Q128J_READ_DATA_CMD;
  sCommand.InstructionMode    	= HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize    	= HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode 	= HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address                = 0U;
  sCommand.AddressMode         	= HAL_OSPI_ADDRESS_1_LINE;
  sCommand.AddressDtrMode         = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes         = 0U;
  sCommand.AlternateBytesMode     = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize     = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode  = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode           	= HAL_OSPI_DATA_1_LINE;
  sCommand.NbData                 = 0U;
  sCommand.DataDtrMode            = HAL_OSPI_DATA_DTR_DISABLE;

  sCommand.DQSMode                = HAL_OSPI_DQS_DISABLE;
  sCommand.DummyCycles            = 0;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  sMemMappedCfg.TimeOutActivation     = HAL_OSPI_TIMEOUT_COUNTER_DISABLE;
  sMemMappedCfg.TimeOutPeriod     	= 0x40;

  if (HAL_OSPI_MemoryMapped(Ctx, &sMemMappedCfg) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @brief  Configure the Memory Exit Mapped mode.
* @param  Ctx OSPI handle
*
*/
int32_t W25Q128J_DisableMemoryMappedMode(OSPI_HandleTypeDef *Ctx)
{
  if (HAL_OSPI_Abort(Ctx) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

/**
* @brief  Reset Quad/Standard SPI NOR Flash Memory..
* @param Ctx OSPI handle
*/
int32_t W25Q128J_ResetMemory(OSPI_HandleTypeDef *Ctx)
{
  OSPI_RegularCmdTypeDef  sCommand = {0};
  OSPI_AutoPollingTypeDef sConfig  = {0};


  /* Initialize the reset enable command */
  sCommand.OperationType 		   = HAL_OSPI_OPTYPE_COMMON_CFG;
  sCommand.FlashId               = HAL_OSPI_FLASH_ID_1;

  sCommand.Instruction   	       = W25Q128J_RESET_ENABLE_CMD;
  sCommand.InstructionMode       = HAL_OSPI_INSTRUCTION_1_LINE;
  sCommand.InstructionSize       = HAL_OSPI_INSTRUCTION_8_BITS;
  sCommand.InstructionDtrMode    = HAL_OSPI_INSTRUCTION_DTR_DISABLE;

  sCommand.Address               = 0U;
  sCommand.AddressMode           = HAL_OSPI_ADDRESS_NONE;
  sCommand.AddressSize           = HAL_OSPI_ADDRESS_24_BITS;
  sCommand.AddressDtrMode        = HAL_OSPI_ADDRESS_DTR_DISABLE;

  sCommand.AlternateBytes        = 0U;
  sCommand.AlternateBytesMode    = HAL_OSPI_ALTERNATE_BYTES_NONE;
  sCommand.AlternateBytesSize	   = HAL_OSPI_ALTERNATE_BYTES_8_BITS;
  sCommand.AlternateBytesDtrMode = HAL_OSPI_ALTERNATE_BYTES_DTR_DISABLE;

  sCommand.DataMode              = HAL_OSPI_DATA_NONE;
  sCommand.NbData                = 0U;
  sCommand.DataDtrMode           = HAL_OSPI_DATA_DTR_DISABLE;
  sCommand.DummyCycles           = 0U;
  sCommand.DQSMode               = HAL_OSPI_DQS_DISABLE;
  sCommand.SIOOMode              = HAL_OSPI_SIOO_INST_EVERY_CMD;

  /* Send the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return W25Q128J_ERROR;
  }
  /* Send the reset memory command */
  sCommand.Instruction            = W25Q128J_RESET_MEMORY_CMD;
  sCommand.InstructionMode        = HAL_OSPI_INSTRUCTION_1_LINE;

  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return  W25Q128J_ERROR;
  }

  /* Configure automatic polling mode to wait for memory ready */
  sCommand.Instruction          = W25Q128J_READ_STATUS_REG_1_CMD;
  sCommand.DataMode             = HAL_OSPI_DATA_1_LINE;
  sCommand.NbData               = 1U;

  /* Configure the command */
  if (HAL_OSPI_Command(Ctx, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return  W25Q128J_ERROR;
  }
  /* Configure automatic polling mode to wait for memory ready */
  sConfig.Match              		= W25Q128J_WRITE_ENABLE_MATCH_Value;
  sConfig.Mask               		= W25Q128J_WRITE_ENABLE_MASK_Value;
  sConfig.MatchMode                 = HAL_OSPI_MATCH_MODE_AND;
  sConfig.AutomaticStop             = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
  sConfig.Interval           		= W25Q128J_AUTO_POLLING_INTERVAL;

  if (HAL_OSPI_AutoPolling(Ctx, &sConfig, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return  W25Q128J_ERROR;
  }

  return W25Q128J_OK;
}

