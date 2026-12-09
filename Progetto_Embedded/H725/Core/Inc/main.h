/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

#include "hci_tl_interface.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "main_brd_config.h"
#include "cmsis_os2.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
#define BLE_ACI_PROTECTED(expression) {                                                         \
                                        osMutexAcquire(BLETickSemaphoreHandle, osWaitForever);  \
                                        expression;                                             \
                                        osMutexRelease(BLETickSemaphoreHandle);                 \
                                       }
/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define PE2_MIC_SAI1_CLK_Pin GPIO_PIN_2
#define PE2_MIC_SAI1_CLK_GPIO_Port GPIOE
#define PE3_GPIO40_IO36_Pin GPIO_PIN_3
#define PE3_GPIO40_IO36_GPIO_Port GPIOE
#define PE4_IMG_BRD_DCMI_D4_Pin GPIO_PIN_4
#define PE4_IMG_BRD_DCMI_D4_GPIO_Port GPIOE
#define PE5_IMG_BRD_DCMI_D6_Pin GPIO_PIN_5
#define PE5_IMG_BRD_DCMI_D6_GPIO_Port GPIOE
#define PE6_IMG_BRD_DCMI_D7_Pin GPIO_PIN_6
#define PE6_IMG_BRD_DCMI_D7_GPIO_Port GPIOE
#define PC14_RCC_OSC32_IN_Pin GPIO_PIN_14
#define PC14_RCC_OSC32_IN_GPIO_Port GPIOC
#define PC15_RCC_OSC32_OUT_Pin GPIO_PIN_15
#define PC15_RCC_OSC32_OUT_GPIO_Port GPIOC
#define PF0_GPIO40_I2C5_SDA_Pin GPIO_PIN_0
#define PF0_GPIO40_I2C5_SDA_GPIO_Port GPIOF
#define PF1_GPIO40_I2C5_SCL_Pin GPIO_PIN_1
#define PF1_GPIO40_I2C5_SCL_GPIO_Port GPIOF
#define PF2_IMG_BRD_GPIO0_Pin GPIO_PIN_2
#define PF2_IMG_BRD_GPIO0_GPIO_Port GPIOF
#define PF3_IMG_BRD_GPIO1_Pin GPIO_PIN_3
#define PF3_IMG_BRD_GPIO1_GPIO_Port GPIOF
#define PF4_OCTO_P2_CLK_Pin GPIO_PIN_4
#define PF4_OCTO_P2_CLK_GPIO_Port GPIOF
#define PF6_OCTO_P1_IO3_Pin GPIO_PIN_6
#define PF6_OCTO_P1_IO3_GPIO_Port GPIOF
#define PF7_OCTO_P1_IO2_Pin GPIO_PIN_7
#define PF7_OCTO_P1_IO2_GPIO_Port GPIOF
#define PF8_OCTO_P1_IO0_Pin GPIO_PIN_8
#define PF8_OCTO_P1_IO0_GPIO_Port GPIOF
#define PF9_OCTO_P1_IO1_Pin GPIO_PIN_9
#define PF9_OCTO_P1_IO1_GPIO_Port GPIOF
#define PF10_OCTO_P1_CLK_Pin GPIO_PIN_10
#define PF10_OCTO_P1_CLK_GPIO_Port GPIOF
#define PH0_RCC_OSC_IN_Pin GPIO_PIN_0
#define PH0_RCC_OSC_IN_GPIO_Port GPIOH
#define PH1_RCC_OSC_OUT_Pin GPIO_PIN_1
#define PH1_RCC_OSC_OUT_GPIO_Port GPIOH
#define PC1_BNRG_SPI2_MOSI_Pin GPIO_PIN_1
#define PC1_BNRG_SPI2_MOSI_GPIO_Port GPIOC
#define PC2_C_BNRG_SPI2_MISO_Pin GPIO_PIN_2
#define PC2_C_BNRG_SPI2_MISO_GPIO_Port GPIOC
#define PA0_MTR_BRD_UART4_TXD_Pin GPIO_PIN_0
#define PA0_MTR_BRD_UART4_TXD_GPIO_Port GPIOA
#define PA1_MTR_BRD_UART4_RXD_Pin GPIO_PIN_1
#define PA1_MTR_BRD_UART4_RXD_GPIO_Port GPIOA
#define PA4_IMG_BRD_DCMI_HSYNC_Pin GPIO_PIN_4
#define PA4_IMG_BRD_DCMI_HSYNC_GPIO_Port GPIOA
#define PA5_GPIO40_PWM0_IO32_Pin GPIO_PIN_5
#define PA5_GPIO40_PWM0_IO32_GPIO_Port GPIOA
#define PA6_IMG_BRD_DCMI_PIXCLK_Pin GPIO_PIN_6
#define PA6_IMG_BRD_DCMI_PIXCLK_GPIO_Port GPIOA
#define PA7_GPIO40_IO11_Pin GPIO_PIN_7
#define PA7_GPIO40_IO11_GPIO_Port GPIOA
#define PC4_GPIO40_IO13_Pin GPIO_PIN_4
#define PC4_GPIO40_IO13_GPIO_Port GPIOC
#define PB0_GPIO40_IO38_Pin GPIO_PIN_0
#define PB0_GPIO40_IO38_GPIO_Port GPIOB
#define PB1_GPIO40_IO15_Pin GPIO_PIN_1
#define PB1_GPIO40_IO15_GPIO_Port GPIOB
#define PB2_OCTO_P1_DQS_Pin GPIO_PIN_2
#define PB2_OCTO_P1_DQS_GPIO_Port GPIOB
#define PF11_GPIO40_IO29_Pin GPIO_PIN_11
#define PF11_GPIO40_IO29_GPIO_Port GPIOF
#define PF12_BUZZER_PWM_Pin GPIO_PIN_12
#define PF12_BUZZER_PWM_GPIO_Port GPIOF
#define PF14_IMG_BRD_I2C4_SCL_Pin GPIO_PIN_14
#define PF14_IMG_BRD_I2C4_SCL_GPIO_Port GPIOF
#define PF15_IMG_BRD_I2C4_SDA_Pin GPIO_PIN_15
#define PF15_IMG_BRD_I2C4_SDA_GPIO_Port GPIOF
#define PG0_OCTO_P2_IO4_Pin GPIO_PIN_0
#define PG0_OCTO_P2_IO4_GPIO_Port GPIOG
#define PG1_OCTO_P2_IO5_Pin GPIO_PIN_1
#define PG1_OCTO_P2_IO5_GPIO_Port GPIOG
#define PE7_GPIO40_IO31_Pin GPIO_PIN_7
#define PE7_GPIO40_IO31_GPIO_Port GPIOE
#define PE8_GPIO40_IO37_Pin GPIO_PIN_8
#define PE8_GPIO40_IO37_GPIO_Port GPIOE
#define PE9_OCTO_P1_IO6_Pin GPIO_PIN_9
#define PE9_OCTO_P1_IO6_GPIO_Port GPIOE
#define PE10_GPIO40_IO16_Pin GPIO_PIN_10
#define PE10_GPIO40_IO16_GPIO_Port GPIOE
#define PE11_GPIO40_IO18_Pin GPIO_PIN_11
#define PE11_GPIO40_IO18_GPIO_Port GPIOE
#define PE12_BNRG_GPIO_IRQ_Pin GPIO_PIN_12
#define PE12_BNRG_GPIO_IRQ_GPIO_Port GPIOE
#define PE12_BNRG_GPIO_IRQ_EXTI_IRQn EXTI15_10_IRQn
#define PE13_GPIO40_IO40_Pin GPIO_PIN_13
#define PE13_GPIO40_IO40_GPIO_Port GPIOE
#define PE14_IMG_TOF_GPIO2_Pin GPIO_PIN_14
#define PE14_IMG_TOF_GPIO2_GPIO_Port GPIOE
#define PE15_MTR_BRD_GPIO_RST_Pin GPIO_PIN_15
#define PE15_MTR_BRD_GPIO_RST_GPIO_Port GPIOE
#define PB10_GPIO40_I2C2_SCL_Pin GPIO_PIN_10
#define PB10_GPIO40_I2C2_SCL_GPIO_Port GPIOB
#define PB11_GPIO40_I2C2_SDA_Pin GPIO_PIN_11
#define PB11_GPIO40_I2C2_SDA_GPIO_Port GPIOB
#define PB12_BNRG_SPI2_NSS_Pin GPIO_PIN_12
#define PB12_BNRG_SPI2_NSS_GPIO_Port GPIOB
#define PB13_GPIO40_UART5_TX_Pin GPIO_PIN_13
#define PB13_GPIO40_UART5_TX_GPIO_Port GPIOB
#define PB14_GPIO40_IO22_Pin GPIO_PIN_14
#define PB14_GPIO40_IO22_GPIO_Port GPIOB
#define PB15_GPIO40_IO26_Pin GPIO_PIN_15
#define PB15_GPIO40_IO26_GPIO_Port GPIOB
#define PD8_VCP_USART3_TX_Pin GPIO_PIN_8
#define PD8_VCP_USART3_TX_GPIO_Port GPIOD
#define PD9_VCP_USART3_RX_Pin GPIO_PIN_9
#define PD9_VCP_USART3_RX_GPIO_Port GPIOD
#define PD10_SHRD_SPI5_CS_Pin GPIO_PIN_10
#define PD10_SHRD_SPI5_CS_GPIO_Port GPIOD
#define PD11_BNRG_GPIO_RST_Pin GPIO_PIN_11
#define PD11_BNRG_GPIO_RST_GPIO_Port GPIOD
#define PD14_GPIO40_IO35_Pin GPIO_PIN_14
#define PD14_GPIO40_IO35_GPIO_Port GPIOD
#define PD15_GPIO40_IO12_Pin GPIO_PIN_15
#define PD15_GPIO40_IO12_GPIO_Port GPIOD
#define PJ10_SHRD_SPI5_MOSI_Pin GPIO_PIN_10
#define PJ10_SHRD_SPI5_MOSI_GPIO_Port GPIOJ
#define PJ11_SHRD_SPI5_MISO_Pin GPIO_PIN_11
#define PJ11_SHRD_SPI5_MISO_GPIO_Port GPIOJ
#define PK0_SHRD_SPI5_SCK_Pin GPIO_PIN_0
#define PK0_SHRD_SPI5_SCK_GPIO_Port GPIOK
#define PK1_GPIO40_GPCLK_IO7_Pin GPIO_PIN_1
#define PK1_GPIO40_GPCLK_IO7_GPIO_Port GPIOK
#define PG2_IMG_BRD_GPIO_XSDN_Pin GPIO_PIN_2
#define PG2_IMG_BRD_GPIO_XSDN_GPIO_Port GPIOG
#define PG3_OCTO_P1_RST_Pin GPIO_PIN_3
#define PG3_OCTO_P1_RST_GPIO_Port GPIOG
#define PG4_SW5_Pin GPIO_PIN_4
#define PG4_SW5_GPIO_Port GPIOG
#define PG4_SW5_EXTI_IRQn EXTI4_IRQn
#define PG5_SW4_Pin GPIO_PIN_5
#define PG5_SW4_GPIO_Port GPIOG
#define PG5_SW4_EXTI_IRQn EXTI9_5_IRQn
#define PG6_OCTO_P1_CE_Pin GPIO_PIN_6
#define PG6_OCTO_P1_CE_GPIO_Port GPIOG
#define PG7_SW3_Pin GPIO_PIN_7
#define PG7_SW3_GPIO_Port GPIOG
#define PG7_SW3_EXTI_IRQn EXTI9_5_IRQn
#define PG8_LED3_YELLOW_Pin GPIO_PIN_8
#define PG8_LED3_YELLOW_GPIO_Port GPIOG
#define PC6_GPIO40_PWM1_IO33_Pin GPIO_PIN_6
#define PC6_GPIO40_PWM1_IO33_GPIO_Port GPIOC
#define PC7_LED2_GREEN_Pin GPIO_PIN_7
#define PC7_LED2_GREEN_GPIO_Port GPIOC
#define PC8_LED1_RED_Pin GPIO_PIN_8
#define PC8_LED1_RED_GPIO_Port GPIOC
#define PC9_MTR_BRD_I2C3_SDA_Pin GPIO_PIN_9
#define PC9_MTR_BRD_I2C3_SDA_GPIO_Port GPIOC
#define PA8_MTR_BRD_I2C3_SCL_Pin GPIO_PIN_8
#define PA8_MTR_BRD_I2C3_SCL_GPIO_Port GPIOA
#define PA9_IMG_BRD_DCMI_D0_Pin GPIO_PIN_9
#define PA9_IMG_BRD_DCMI_D0_GPIO_Port GPIOA
#define PA10_IMG_BRD_DCMI_D1_Pin GPIO_PIN_10
#define PA10_IMG_BRD_DCMI_D1_GPIO_Port GPIOA
#define PA12_BNRG_SPI2_CLK_Pin GPIO_PIN_12
#define PA12_BNRG_SPI2_CLK_GPIO_Port GPIOA
#define PA13_SWD_SWDIO_Pin GPIO_PIN_13
#define PA13_SWD_SWDIO_GPIO_Port GPIOA
#define PA14_SWD_SWCLK_Pin GPIO_PIN_14
#define PA14_SWD_SWCLK_GPIO_Port GPIOA
#define PA15_IMG_TOF_SPI3_NSS_Pin GPIO_PIN_15
#define PA15_IMG_TOF_SPI3_NSS_GPIO_Port GPIOA
#define PC10_IMG_TOF_SPI3_SCK_Pin GPIO_PIN_10
#define PC10_IMG_TOF_SPI3_SCK_GPIO_Port GPIOC
#define PC11_IMG_TOF_SPI3_MISO_Pin GPIO_PIN_11
#define PC11_IMG_TOF_SPI3_MISO_GPIO_Port GPIOC
#define PD1_IMU_GPIO_CS_Pin GPIO_PIN_1
#define PD1_IMU_GPIO_CS_GPIO_Port GPIOD
#define PD2_GPIO40_UART5_RX_Pin GPIO_PIN_2
#define PD2_GPIO40_UART5_RX_GPIO_Port GPIOD
#define PD3_IMG_BRD_DCMI_D5_Pin GPIO_PIN_3
#define PD3_IMG_BRD_DCMI_D5_GPIO_Port GPIOD
#define PD4_OCTO_P1_IO4_Pin GPIO_PIN_4
#define PD4_OCTO_P1_IO4_GPIO_Port GPIOD
#define PD5_OCTO_P1_IO5_Pin GPIO_PIN_5
#define PD5_OCTO_P1_IO5_GPIO_Port GPIOD
#define PD6_MIC_SAI1_DOUT_Pin GPIO_PIN_6
#define PD6_MIC_SAI1_DOUT_GPIO_Port GPIOD
#define PD7_OCTO_P1_IO7_Pin GPIO_PIN_7
#define PD7_OCTO_P1_IO7_GPIO_Port GPIOD
#define PG9_IMG_BRD_DCMI_VSYNC_Pin GPIO_PIN_9
#define PG9_IMG_BRD_DCMI_VSYNC_GPIO_Port GPIOG
#define PG10_OCTO_P2_IO6_Pin GPIO_PIN_10
#define PG10_OCTO_P2_IO6_GPIO_Port GPIOG
#define PG11_OCTO_P2_IO7_Pin GPIO_PIN_11
#define PG11_OCTO_P2_IO7_GPIO_Port GPIOG
#define PG12_PCTO_P2_NCS_Pin GPIO_PIN_12
#define PG12_PCTO_P2_NCS_GPIO_Port GPIOG
#define PB4_MAG_GPIO_CS_Pin GPIO_PIN_4
#define PB4_MAG_GPIO_CS_GPIO_Port GPIOB
#define PB5_IMG_TOF_SPI3_MOSI_Pin GPIO_PIN_5
#define PB5_IMG_TOF_SPI3_MOSI_GPIO_Port GPIOB
#define PB6_SHRD_I2C1_SCL_Pin GPIO_PIN_6
#define PB6_SHRD_I2C1_SCL_GPIO_Port GPIOB
#define PB7_SHRD_I2C1_SDA_Pin GPIO_PIN_7
#define PB7_SHRD_I2C1_SDA_GPIO_Port GPIOB
#define PB9_IMG_BRD_GPIO_PWR_EN_Pin GPIO_PIN_9
#define PB9_IMG_BRD_GPIO_PWR_EN_GPIO_Port GPIOB
#define PE0_IMG_BRD_DCMI_D2_Pin GPIO_PIN_0
#define PE0_IMG_BRD_DCMI_D2_GPIO_Port GPIOE
#define PE1_IMG_BRD_DCMI_D3_Pin GPIO_PIN_1
#define PE1_IMG_BRD_DCMI_D3_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
