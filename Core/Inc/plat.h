#ifndef INC_PLAT_H_
#define INC_PLAT_H_

#include "adc.h"
#include "humatric_protocol.h"

#define TARE_UPDATE_PERIOD			3000

void plat_control();
void plat_adjust_factor(uint8_t address, uint8_t axis, uint8_t direction);
void calculate_data();
void tare_control();
void update_tare();

#endif /* INC_PLAT_H_ */
