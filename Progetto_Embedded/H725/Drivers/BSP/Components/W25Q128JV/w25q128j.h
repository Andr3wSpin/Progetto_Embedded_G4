/**
******************************************************************************
* @file    w25q128j.h
* @author  MCD Application Team
* @brief   This file provides the header for W25Q128JV FLASH driver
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

#ifndef INC_W25Q128J_H_
#define INC_W25Q128J_H_

/**
* @breif W25Q128JV Configuration
* **/

/*W25Q128J Serial NOR Flash Capacity*/
#define W25Q128J_FLASH_SIZE    0x1000000     /* 128 MBits => 16MBytes    */
#define W25Q128J_BLOCK_SIZE    0x10000      /* 256 blocks of 64KBytes   */
#define W25Q128J_SUBBLOCK_SIZE 0x8000      /* 512 blocks of 32 KBytes  */
#define W25Q128J_SECTOR_SIZE   0x1000     /* 4096 sectors of 4kBytes  */
#define W25Q128J_PAGE_SIZE     0x100     /* 65536 pages of 256 bytes */

/*W25Q128JV Serial NOR Flash Timing*/
#define W25Q128J_CHIP_ERASE_MAX_TIME         200000
#define W25Q128J_BLOCK_ERASE_MAX_TIME        2000
#define W25Q128J_SUBBLOCK_ERASE_MAX_TIME     1600
#define W25Q128J_SECTOR_ERASE_MAX_TIME       400
#define W25Q128J_AUTO_POLLING_INTERVAL       16U


#define W25Q128J_DUMMY_CYCLE        		 	    8U
#define W25Q128J_DUMMY_CYCLE_DUAL_FAST_READ         4U
#define W25Q128J_DUMMY_CYCLE_QUAD_FAST_READ         6U
/**
* @brief  W25Q128JV Error codes
*/
#define W25Q128J_OK                (0)
#define W25Q128J_ERROR             (-1)


/**
* @breif W25Q128JV Command
* **/

/*Reset Operation*/
#define W25Q128J_RESET_ENABLE_CMD                     0x66
#define W25Q128J_RESET_MEMORY_CMD                     0x99

/* Identification Operations */
#define W25Q128J_READ_ID_CMD                          0x90
#define W25Q128J_READ_ID_DUAL_CMD                     0x92
#define W25Q128J_READ_ID_QUAD_CMD                     0x94

#define W25Q128J_FREAD_JEDEC_ID_CMD                   0x9F
#define W25Q128J_READ_UNIQUE_ID_CMD                   0x4B

/* Read Operations */
#define W25Q128J_READ_DATA_CMD                        0x03 /* [1-1-1]  */
#define W25Q128J_FAST_READ_CMD                        0x0B /* [1-1-1]  */

#define W25Q128J_FAST_READ_DUAL_OUT_CMD               0x3B /* [1-1-2]  */
#define W25Q128J_FAST_READ_DUAL_INOUT_CMD             0xBB /* [1-2-2]  */

#define W25Q128J_FAST_READ_QUAD_OUT_CMD               0x6B /* [1-1-4]  */
#define W25Q128J_FAST_READ_QUAD_INOUT_CMD             0xEB /* [1-4-4]  */


/* Program Operations */
#define W25Q128J_PAGE_PROG_CMD                        0x02 /* [1-1-1]  */
#define W25Q128J_QUAD_PAGE_PROG_CMD                   0x32 /* [1-1-4]  */


/* Write Operations */
#define W25Q128J_WRITE_ENABLE_CMD                     0x06
#define W25Q128J_VOL_SR_WRITE_ENABLE_CMD              0x50
#define W25Q128J_WRITE_DISABLE_CMD                    0x04

/* Register Operations */
#define W25Q128J_READ_STATUS_REG_1_CMD                0x05
#define W25Q128J_READ_STATUS_REG_2_CMD      		  0x35
#define W25Q128J_READ_STATUS_REG_3_CMD      		  0x15


#define W25Q128J_WRITE_STATUS_REG_1_CMD     		  0x01
#define W25Q128J_WRITE_STATUS_REG_2_CMD      		  0x31
#define W25Q128J_WRITE_STATUS_REG_3_CMD     		  0x11

#define W25Q128J_READ_SFDP_REG_CMD                    0x5A
#define W25Q128J_READ_BLOCK_SECTOR_LOCK               0x3D

#define W25Q128J_ERASE_SECURITY_REG_CMD               0x44
#define W25Q128J_PROG_SECURITY_REG_CMD                0x42
#define W25Q128J_READ_SECURITY_REG_CMD                0x48


/* Erase Operations */
#define W25Q128J_SECTOR_ERASE_CMD                     0x20
#define W25Q128J_BLOCK_ERASE_32K_CMD                  0x52
#define W25Q128J_BLOCK_ERASE_64K_CMD                  0xD8

#define W25Q128J_CHIP_ERASE_CMD              		  0xC7
#define W25Q128J_CHIP_ERASE_CMD_1                     0x60


#define W25Q128J_ERASE_PROG_SUSPEND_CMD               0x75
#define W25Q128J_ERASE_PROG_RESUME_CMD                0x7A

/* Power-down operations */
#define W25Q128J_POWER_DOWN_CMD                       0xB9
#define W25Q128J_RELEASE_POWER_DOWN_CMD               0xAB

/* Other operations */
#define SET_BURST_WRAP_CMD                  	        0x77

#define INDIV_BLOCK_SECTOR_LOCK                       0x36
#define INDIV_BLOCK_SECTOR_UNLOCK                     0x39
#define GLOBAL_BLOCK_SECTOR_LOCK                      0x7E
#define GLOBAL_BLOCK_SECTOR_UNLOCK                    0x98



/**
* @brief  W25Q128JV Registers
*/
/* Status Register 1 */
#define W25Q128J_SR_BUSY                     ((uint8_t)0x01)      /*!< Erase/Write in progress */
#define W25Q128J_SR_WEL                      ((uint8_t)0x02)     /*!< Write enable latch      */
#define W25Q128J_SR_BP                       ((uint8_t)0x1C)    /*!< Block protected bits    */
#define W25Q128J_SR_TB                       ((uint8_t)0x20)   /*!< Top/Bottom protect 		*/
#define W25Q128J_SR_SEC                      ((uint8_t)0x40)  /*!< Sector protect 		   */
/* Status Register 2 */
#define W25Q128J_SR2_SRL                     ((uint8_t)0x01)    /*!< Status Register Lock */
#define W25Q128J_SR2_QE                      ((uint8_t)0x02)    /*!< Quad Enable */
#define W25Q128J_SR2_LB                      ((uint8_t)0x3C)    /*!< Security Register Lock bits */
#define W25Q128J_SR2_CMP                     ((uint8_t)0x40)    /*!< Complement protect */
#define W25Q128J_SR2_SUS                     ((uint8_t)0x80)    /*!< Suspend Status */

/* Status Register 3 */
#define W25Q128J_SR3_WPS                     ((uint8_t)0x04)    /*!< Write Protect Selection */
#define W25Q128J_SR3_DRV                     ((uint8_t)0x60)    /*!< Output Driver Strength */

/* Flag Status Register 3 */
#define W25Q128J_FSR3_DRV_MASK                    0x60U /*!< Driver Strength Mask */
#define W25Q128J_FSR3_DRV_100                     0x00U /*!< Driver Strength 100% */
#define W25Q128J_FSR3_DRV_75                      0x20U /*!< Driver Strength  75% */
#define W25Q128J_FSR3_DRV_50                      0x40U /*!< Driver Strength  50% */
#define W25Q128J_FSR3_DRV_25                      0x60U /*!< Driver Strength  25% */
#define W25Q128J_FSR3_ADS                    	  0x01U  /*!< Current Address Mode  */


#define W25Q128J_WRITE_ENABLE_MATCH_Value 		W25Q128J_SR_WEL
#define W25Q128J_WRITE_ENABLE_MASK_Value 		W25Q128J_SR_WEL
#define W25Q128J_MEMORY_READY_MATCH_Value		0x00U
#define W25Q128J_MEMORY_READY_MASK_Value    		W25Q128J_SR_BUSY


/**
* @}
*/

/** @defgroup W25Q128JV_Exported_Functions W25Q128J Exported Functions
* @{
*/
int32_t w25q128j_ReadDeviceID(OSPI_HandleTypeDef *Ctx);
int32_t w25q128j_ReadUniqueID(OSPI_HandleTypeDef *Ctx);
int32_t w25q128j_ReadJEDECID(OSPI_HandleTypeDef *Ctx);
int32_t W25Q128J_ResetMemory(OSPI_HandleTypeDef *Ctx);



int32_t w25q128j_WriteEnable(OSPI_HandleTypeDef *Ctx);
int32_t w25q128j_AutoPollingMemReady(OSPI_HandleTypeDef *Ctx);

int32_t W25Q128J_SetBurstWithWrap(OSPI_HandleTypeDef *Ctx, uint8_t burst_parameter);

int32_t W25Q128J_Read(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t ReadAddr, uint32_t Size);
int32_t W25Q128J_Read_DMA(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t ReadAddr, uint32_t Size);

int32_t W25Q128J_Program(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t WriteAddr, uint32_t Size);
int32_t W25Q128J_Program_DMA(OSPI_HandleTypeDef *Ctx, uint8_t* pData, uint32_t WriteAddr, uint32_t Size);

int32_t W25Q128J_SectorErase(OSPI_HandleTypeDef *Ctx, uint32_t SectorAddress);
int32_t W25Q128J_SubBlockErase(OSPI_HandleTypeDef *Ctx, uint32_t SubBlockAddress);
int32_t W25Q128J_BlockErase(OSPI_HandleTypeDef *Ctx, uint32_t BlockAddress);
int32_t W25Q128J_ChipErase(OSPI_HandleTypeDef *Ctx);

int32_t W25Q128J_EnableMemoryMappedMode(OSPI_HandleTypeDef *Ctx);
int32_t W25Q128J_DisableMemoryMappedMode(OSPI_HandleTypeDef *Ctx);


/**
* @}
*/

#endif /* INC_W25Q128J_H_ */
