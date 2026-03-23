#ifndef INC_FLASH_DATA_H_
#define INC_FLASH_DATA_H_

#include  <stdint.h>
#include <string.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"
#include "stm32f4xx_hal_flash.h"
#include "stm32f4xx_hal_flash_ex.h"

#define FLASH_USER_START_ADDR   0x080E0000
#define FLASH_USER_END_ADDR     0x080FFFFF
#define ADC_COUNT				4
#define FACTORS_IN_FLASH		0x1234ABCD

#define SIZE_MF   				sizeof(adc_calibration_multiply_factor)
#define SIZE_DIV   				sizeof(adc_calibration_divider)
#define SIZE_TOTAL 				(4 + SIZE_MF + SIZE_DIV)
#define TOTAL_WORDS 			((SIZE_TOTAL + 3) / 4 )

extern bool save_calibration_factors_flag;

extern uint16_t adc_calibration_multiply_factor[ADC_COUNT][8];
extern uint16_t adc_calibration_divider[ADC_COUNT][8];

void flash_data_control();
void Flash_ReadArray(uint32_t start_address, uint32_t *buffer, uint32_t length_words);
void Flash_WriteArray(uint32_t start_address, uint32_t *data, uint32_t length_words);
int flash_check_factors();
void flash_save_factors();

#endif
