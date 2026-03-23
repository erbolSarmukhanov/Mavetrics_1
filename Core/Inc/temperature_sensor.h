#ifndef INC_TEMPERATURE_SENSOR_H_
#define INC_TEMPERATURE_SENSOR_H_

#include "main.h"

#define TS_READ_PERIOD			1000

extern int8_t ts_value;

void ts_init();
void ts_control();
uint8_t ts_get_temperature();

#endif /* INC_TEMPERATURE_SENSOR_H_ */
