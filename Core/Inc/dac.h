#ifndef INC_DAC_H_
#define INC_DAC_H_

#include "main.h"
#include "humatric_protocol.h"

#include "DAC8568.h"

extern uint16_t dac_output[DAC_COUNT][8];
extern bool dac_output_enable_flag;

void dac_init();
void dac_update_outputs();
void dac_output_control();

#endif /* INC_DAC_H_ */
