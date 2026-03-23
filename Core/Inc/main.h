/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
typedef struct __attribute__((packed))
{
	uint16_t header;
	uint8_t address;
	uint8_t  commandCode;
	uint32_t timeStamp;
	int16_t  forceX;
	int16_t  forceY;
	int16_t  forceZ;
	int16_t  momentX;
	int16_t  momentY;
	int16_t  momentZ;
  	uint16_t crc;
	uint8_t eot1;
	uint8_t eot2;
} T_Frame;
enum {ADC_0, ADC_1, ADC_2, ADC_3};
enum {DAC_0, DAC_1};
enum{DAC_CH_A, DAC_CH_B, DAC_CH_C, DAC_CH_D, DAC_CH_E, DAC_CH_F, DAC_CH_G, DAC_CH_H};
enum {PLAT_0, PLAT_1};
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define EXT_SUPPLY_IN_Pin GPIO_PIN_13
#define EXT_SUPPLY_IN_GPIO_Port GPIOC
#define MCP73871_CE_Pin GPIO_PIN_14
#define MCP73871_CE_GPIO_Port GPIOC
#define MCP73871_SEL_Pin GPIO_PIN_15
#define MCP73871_SEL_GPIO_Port GPIOC
#define EXT_SYNC_IN_Pin GPIO_PIN_0
#define EXT_SYNC_IN_GPIO_Port GPIOC
#define EXT_SYNC_IN_EXTI_IRQn EXTI0_IRQn
#define EXT_SYNC_OUT_Pin GPIO_PIN_1
#define EXT_SYNC_OUT_GPIO_Port GPIOC
#define DAC_SPI_MISO_Pin GPIO_PIN_2
#define DAC_SPI_MISO_GPIO_Port GPIOC
#define DAC_SPI_MOSI_Pin GPIO_PIN_3
#define DAC_SPI_MOSI_GPIO_Port GPIOC
#define ESP32_TX_Pin GPIO_PIN_0
#define ESP32_TX_GPIO_Port GPIOA
#define ESP32_RX_Pin GPIO_PIN_1
#define ESP32_RX_GPIO_Port GPIOA
#define HP_TX_Pin GPIO_PIN_2
#define HP_TX_GPIO_Port GPIOA
#define HP_RX_Pin GPIO_PIN_3
#define HP_RX_GPIO_Port GPIOA
#define ADC1_CS_Pin GPIO_PIN_4
#define ADC1_CS_GPIO_Port GPIOA
#define ADC_SPI_SCK_Pin GPIO_PIN_5
#define ADC_SPI_SCK_GPIO_Port GPIOA
#define ADC_SPI_MISO_Pin GPIO_PIN_6
#define ADC_SPI_MISO_GPIO_Port GPIOA
#define ADC_SPI_MOSI_Pin GPIO_PIN_7
#define ADC_SPI_MOSI_GPIO_Port GPIOA
#define ADC_RST_SYNC_Pin GPIO_PIN_1
#define ADC_RST_SYNC_GPIO_Port GPIOB
#define DAC1_LDAC_Pin GPIO_PIN_7
#define DAC1_LDAC_GPIO_Port GPIOE
#define DAC1_CLR_Pin GPIO_PIN_9
#define DAC1_CLR_GPIO_Port GPIOE
#define DAC2_LDAC_Pin GPIO_PIN_11
#define DAC2_LDAC_GPIO_Port GPIOE
#define DAC2_CS_Pin GPIO_PIN_12
#define DAC2_CS_GPIO_Port GPIOE
#define DAC2_CLR_Pin GPIO_PIN_13
#define DAC2_CLR_GPIO_Port GPIOE
#define DAC1_CS_Pin GPIO_PIN_11
#define DAC1_CS_GPIO_Port GPIOB
#define DAC_SPI_SCK_Pin GPIO_PIN_13
#define DAC_SPI_SCK_GPIO_Port GPIOB
#define ADC3_CS_Pin GPIO_PIN_9
#define ADC3_CS_GPIO_Port GPIOD
#define SD_CS_Pin GPIO_PIN_6
#define SD_CS_GPIO_Port GPIOC
#define MCP73871_TE_Pin GPIO_PIN_7
#define MCP73871_TE_GPIO_Port GPIOC
#define ADC2_CS_Pin GPIO_PIN_8
#define ADC2_CS_GPIO_Port GPIOC
#define USB_SUPPLY_IN_Pin GPIO_PIN_9
#define USB_SUPPLY_IN_GPIO_Port GPIOC
#define ADC_CLOCK_Pin GPIO_PIN_8
#define ADC_CLOCK_GPIO_Port GPIOA
#define SD_SPI_SCK_Pin GPIO_PIN_10
#define SD_SPI_SCK_GPIO_Port GPIOC
#define SD_SPI_MISO_Pin GPIO_PIN_11
#define SD_SPI_MISO_GPIO_Port GPIOC
#define SD_SPI_MOSI_Pin GPIO_PIN_12
#define SD_SPI_MOSI_GPIO_Port GPIOC
#define ADC4_CS_Pin GPIO_PIN_1
#define ADC4_CS_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */
#define ADC_COUNT							4
#define ADC_DRDY_MASK						0xFF
#define ADC_GAIN							128				// see GAIN1/GAIN2 registers
#define ADC_OSR								2048			// see bits 4:2 of the CLOCK register and Table 8-2
#define ADC_DCBLOCK							0				// see CHx_CFG registers and Table 8-4
#define ADC_MF_ADJUST_STEP					1
#define ADC_AVERAGE_COUNT					5

#define DAC_COUNT							2

#define PLATFORM_COUNT						2

#define F_Z_THRESHOLD						30
#define F_Z_CHANGE_THRESHOLD				2
#define F_Z_MAX								3928 //7840
#define F_XY_MAX							982 //1960
#define MOMENT_MAX							720
#define X_COP_MAX							15
#define Y_COP_MAX							30
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
