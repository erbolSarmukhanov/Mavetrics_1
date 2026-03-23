#ifndef INC_DAC8568_H_
#define INC_DAC8568_H_

#include "main.h"

#define DAC8568_WRITE_UPDATE_CHANNEL 			3
#define DAC8568_POWER_UP_DOWN					4
#define DAC8568_INT_REF_UP_DOWN 				8

extern SPI_HandleTypeDef hspi2;

class DAC8568
{
	public:
		GPIO_TypeDef* CS_GPIO = NULL;
		uint16_t CS;
		GPIO_TypeDef* LDAC_GPIO = NULL;
		uint16_t LDAC;
		GPIO_TypeDef* CLR_GPIO = NULL;
		uint16_t CLR;

		DAC8568(GPIO_TypeDef* cs_gpio, uint16_t cs_pin, GPIO_TypeDef* ldac_gpio, uint16_t ldac_pin, GPIO_TypeDef* clr_gpio, uint16_t clr_pin);
		void init();
		void power_up(uint8_t channel);
		void internal_reference_up();
		void internal_reference_down();
		void write_update_channel(uint8_t channel, uint16_t value);
		void write_command(uint8_t control, uint8_t address, uint16_t data, uint8_t feature);
		void cs_low();
		void cs_high();
		void ldac_low();
		void ldac_high();
		void clr_low();
		void clr_high();
};

#endif /* INC_DAC8568_H_ */
