#include "dac.h"

SPI_HandleTypeDef hspi2;

DAC8568 dac[DAC_COUNT] =
{
	DAC8568 (DAC1_CS_GPIO_Port, DAC1_CS_Pin, DAC1_LDAC_GPIO_Port, DAC1_LDAC_Pin, DAC1_CLR_GPIO_Port, DAC1_CLR_Pin),
	DAC8568 (DAC2_CS_GPIO_Port, DAC2_CS_Pin, DAC2_LDAC_GPIO_Port, DAC2_LDAC_Pin, DAC2_CLR_GPIO_Port, DAC2_CLR_Pin)
};

uint16_t dac_output[DAC_COUNT][8] = {0};

bool dac_output_enable_flag = 1;

/**
  * @brief  Configure DAC
  * @param  no parameters
  * @retval no return
  */
void dac_init()
{
	hspi2.Instance = SPI2;
	hspi2.Init.Mode = SPI_MODE_MASTER;
	hspi2.Init.Direction = SPI_DIRECTION_2LINES;
	hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi2.Init.CLKPhase = SPI_PHASE_2EDGE;
	hspi2.Init.NSS = SPI_NSS_SOFT;
	hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
	hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi2.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi2) != HAL_OK)
		Error_Handler();

	for(uint8_t dac_num = DAC_0; dac_num <= DAC_1; dac_num++)
	{
		dac[dac_num].init();									// call DAC init function from DAC8568.cpp
		for(uint8_t channel = 0; channel < 8; channel++)
			dac[dac_num].power_up(channel);						// power-up channel
		dac[dac_num].internal_reference_up();					// enable internal reference
		for(uint8_t channel = 0; channel < 8; channel++)
			dac[dac_num].write_update_channel(channel, 32767);	// set zero to the middle
	}
}

/**
  * @brief  update DAC channels data
  * @param  no parameters
  * @retval no return
  */
void dac_update_outputs()
{
	for(uint8_t dac_num = DAC_0; dac_num <= DAC_1; dac_num++)
	{
		for(uint8_t channel = 0; channel < 8; channel++)
			dac[dac_num].write_update_channel(channel, (uint16_t)dac_output[dac_num][channel]);
	}
}

void dac_output_control()
{
	if(dac_output_enable_flag)
		dac_update_outputs();
}
