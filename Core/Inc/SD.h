#ifndef INC_SD_H_
#define INC_SD_H_

#include "main.h"
#include "fatfs.h"

#define SD_CS							GPIO_PIN_6
#define SD_SAVE_PERIOD					1000

extern SPI_HandleTypeDef hspi3;
extern volatile bool sd_save_time_flag;

void SD_init();
void SD_control();
void SD_save_data();

#endif /* INC_SD_H_ */
