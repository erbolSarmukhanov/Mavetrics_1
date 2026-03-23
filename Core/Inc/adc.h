#ifndef INC_ADC_H_
#define INC_ADC_H_

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "ADS131M08.h"
#include "humatric_protocol.h"
#include "printout.h"

/* ADC0 multiply factors and dividers for readings calibration */
#define	ADC0_CH0_MF							1
#define	ADC0_CH0_D							1
#define	ADC0_CH1_MF							1
#define	ADC0_CH1_D							1
#define	ADC0_CH2_MF							65
#define	ADC0_CH2_D							10
#define	ADC0_CH3_MF							45
#define	ADC0_CH3_D							10
#define	ADC0_CH4_MF							65
#define	ADC0_CH4_D							10
#define	ADC0_CH5_MF							45
#define	ADC0_CH5_D							10
#define	ADC0_CH6_MF							1
#define	ADC0_CH6_D							1
#define	ADC0_CH7_MF							1
#define	ADC0_CH7_D							1
/* ADC1 multiply factors and dividers for readings calibration */
#define	ADC1_CH0_MF							1
#define	ADC1_CH0_D							1
#define	ADC1_CH1_MF							1
#define	ADC1_CH1_D							1
#define	ADC1_CH2_MF							65
#define	ADC1_CH2_D							10
#define	ADC1_CH3_MF							45
#define	ADC1_CH3_D							10
#define	ADC1_CH4_MF							65
#define	ADC1_CH4_D							10
#define	ADC1_CH5_MF							45
#define	ADC1_CH5_D							10
#define	ADC1_CH6_MF							1
#define	ADC1_CH6_D							1
#define	ADC1_CH7_MF							1
#define	ADC1_CH7_D							1
/* ADC2 multiply factors and dividers for readings calibration */
#define	ADC2_CH0_MF							1
#define	ADC2_CH0_D							1
#define	ADC2_CH1_MF							1
#define	ADC2_CH1_D							1
#define	ADC2_CH2_MF							65
#define	ADC2_CH2_D							10
#define	ADC2_CH3_MF							45
#define	ADC2_CH3_D							10
#define	ADC2_CH4_MF							65
#define	ADC2_CH4_D							10
#define	ADC2_CH5_MF							45
#define	ADC2_CH5_D							10
#define	ADC2_CH6_MF							1
#define	ADC2_CH6_D							1
#define	ADC2_CH7_MF							1
#define	ADC2_CH7_D							1
/* ADC3 multiply factors and dividers for readings calibration */
#define	ADC3_CH0_MF							1
#define	ADC3_CH0_D							1
#define	ADC3_CH1_MF							1
#define	ADC3_CH1_D							1
#define	ADC3_CH2_MF							65
#define	ADC3_CH2_D							10
#define	ADC3_CH3_MF							45
#define	ADC3_CH3_D							10
#define	ADC3_CH4_MF							65
#define	ADC3_CH4_D							10
#define	ADC3_CH5_MF							45
#define	ADC3_CH5_D							10
#define	ADC3_CH6_MF							1
#define	ADC3_CH6_D							1
#define	ADC3_CH7_MF							1
#define	ADC3_CH7_D							1

#define ADC_RESET_DELAY						1000

extern ADS131M08 adc[ADC_COUNT];
extern bool adc_presense[ADC_COUNT];
extern int16_t adc_readings_buffer[ADC_COUNT][ADC_AVERAGE_COUNT][8];
extern uint16_t adc_readings_index[ADC_COUNT];
extern int16_t adc_tare[ADC_COUNT][8];
extern uint16_t adc_calibration_multiply_factor[ADC_COUNT][8];
extern uint16_t adc_calibration_divider[ADC_COUNT][8];

void adc_init();
void adc_check_presense(uint8_t adc_num);
void adc_setup(uint8_t adc_num);
void adc_get_readings(uint8_t adc_num);
int16_t adc_get_readings_average(uint8_t adc_num, uint8_t ch_num);
void adc_fill_buffer(uint8_t adc_num);
void adc_set_tare(uint8_t adc_num);
void adc_set_OCAL(uint8_t adc_num);
void adc_set_OSR(uint16_t osr);

#endif /* INC_ADC_H_ */
