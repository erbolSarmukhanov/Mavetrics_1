#ifndef INC_PRINTOUT_H_
#define INC_PRINTOUT_H_

#include <stdio.h>
#include <math.h>
#include "adc.h"
#include "main.h"

#define PRINTOUT_PERIOD					1000

extern UART_HandleTypeDef huart2;

extern bool printout_enable_flag;

extern volatile bool printout_time_flag;
extern uint16_t dac_output[DAC_COUNT][8];
extern T_Frame frame[PLATFORM_COUNT];
extern uint16_t adc_calibration_multiply_factor[ADC_COUNT][8];
extern uint16_t adc_calibration_divider[ADC_COUNT][8];

void printout_init();
void printout_control();
void print_data();
void print_test();
void serialSendByte(char data);
void serialPrint(const char* buff);

#endif /* INC_PRINTOUT_H_ */
