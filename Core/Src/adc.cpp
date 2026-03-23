#include "adc.h"

SPI_HandleTypeDef hspi1;

ADS131M08 adc[ADC_COUNT] =
{
	ADS131M08 (ADC1_CS_GPIO_Port, ADC1_CS_Pin),
	ADS131M08 (ADC2_CS_GPIO_Port, ADC2_CS_Pin),
	ADS131M08 (ADC3_CS_GPIO_Port, ADC3_CS_Pin),
	ADS131M08 (ADC4_CS_GPIO_Port, ADC4_CS_Pin)
};

bool adc_presense[ADC_COUNT];
int16_t adc_readings_buffer[ADC_COUNT][ADC_AVERAGE_COUNT][8] = {0};
uint16_t adc_readings_index[ADC_COUNT] = {0};
int16_t adc_tare[ADC_COUNT][8] = {0};
uint8_t adc_channel_mask = ADC_DRDY_MASK;

uint16_t adc_calibration_multiply_factor[ADC_COUNT][8] =
{
	{ADC0_CH0_MF, ADC0_CH1_MF, ADC0_CH2_MF, ADC0_CH3_MF, ADC0_CH4_MF, ADC0_CH5_MF, ADC0_CH6_MF, ADC0_CH7_MF},
	{ADC1_CH0_MF, ADC1_CH1_MF, ADC1_CH2_MF, ADC1_CH3_MF, ADC1_CH4_MF, ADC1_CH5_MF, ADC1_CH6_MF, ADC1_CH7_MF},
	{ADC2_CH0_MF, ADC2_CH1_MF, ADC2_CH2_MF, ADC2_CH3_MF, ADC2_CH4_MF, ADC2_CH5_MF, ADC2_CH6_MF, ADC2_CH7_MF},
	{ADC3_CH0_MF, ADC3_CH1_MF, ADC3_CH2_MF, ADC3_CH3_MF, ADC3_CH4_MF, ADC3_CH5_MF, ADC3_CH6_MF, ADC3_CH7_MF},
};

uint16_t adc_calibration_divider[ADC_COUNT][8] =
{
	{ADC0_CH0_D, ADC0_CH1_D, ADC0_CH2_D, ADC0_CH3_D, ADC0_CH4_D, ADC0_CH5_D, ADC0_CH6_D, ADC0_CH7_D},
	{ADC1_CH0_D, ADC1_CH1_D, ADC1_CH2_D, ADC1_CH3_D, ADC1_CH4_D, ADC1_CH5_D, ADC1_CH6_D, ADC1_CH7_D},
	{ADC2_CH0_D, ADC2_CH1_D, ADC2_CH2_D, ADC2_CH3_D, ADC2_CH4_D, ADC2_CH5_D, ADC2_CH6_D, ADC2_CH7_D},
	{ADC3_CH0_D, ADC3_CH1_D, ADC3_CH2_D, ADC3_CH3_D, ADC3_CH4_D, ADC3_CH5_D, ADC3_CH6_D, ADC3_CH7_D},
};

void adc_init()
{
	/* Configure SPI1 */
	hspi1.Instance = SPI1;
	hspi1.Init.Mode = SPI_MODE_MASTER;
	hspi1.Init.Direction = SPI_DIRECTION_2LINES;
	hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
	hspi1.Init.NSS = SPI_NSS_SOFT;
	hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
	hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi1.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi1) != HAL_OK)
	    Error_Handler();

	/* Configure RST/SYNC pin as output: PB1 */
	__HAL_RCC_GPIOB_CLK_ENABLE();
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = GPIO_PIN_1;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
	HAL_Delay(ADC_RESET_DELAY);
	/* Reset ADCs */
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
	HAL_Delay(ADC_RESET_DELAY);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

	for(uint8_t adc_num = ADC_0; adc_num < ADC_COUNT; adc_num++)
	{
		adc_check_presense(adc_num); 						// check reset, standby and wake-up responses
		if(adc_presense[adc_num])
		{
			adc_setup(adc_num);
			adc_fill_buffer(adc_num);
			adc_set_tare(adc_num);
			adc_set_OCAL(adc_num);
			adc_fill_buffer(adc_num);
			adc_set_tare(adc_num);
		}
	}
}

void adc_check_presense(uint8_t adc_num)
{
	char buf[100];
	/* Get and print reset, stanby and wake-up commands responses */
	uint16_t reset = adc[adc_num].reset_24();
	uint16_t standby = adc[adc_num].standby_24();
	uint16_t wakeup = adc[adc_num].wakeup_24();

	if(reset == 0xff28 && standby == 0x22 && wakeup == 0x33)
	{
		adc_presense[adc_num] = 1;
		sprintf(buf, "ADC%d attached\r\n", adc_num + 1);
		serialPrint(buf);
	}
	else
	{
		sprintf(buf, "ADC%d is wrong, please check it and reset system\r\n", adc_num + 1);
		serialPrint(buf);
		//while(1);
	}
}

void adc_setup(uint8_t adc_num)
{
	uint16_t mode = adc[adc_num].readReg_24(ADS131_MODE);	// read MODE register
	mode &= ~((1UL << 9) | (1UL << 8) | (1UL << 4));		// clear bits 9, 8 and 4 to set 16 bits mode and disable SPI timeout
	adc[adc_num].writeReg_24(ADS131_MODE, mode);			// modify MODE register
	for(uint8_t ch_num = 0; ch_num < 8; ch_num++)
		adc[adc_num].setGain(ch_num, ADC_GAIN);				// set GAIN defined in main.h
	adc[adc_num].setOSR(ADC_OSR);				// set OSR defined in main.h
}

void adc_get_readings(uint8_t adc_num)
{
	if((adc[adc_num].get_status() & ADC_DRDY_MASK) == ADC_DRDY_MASK)
	{
		adc[adc_num].getData(adc_readings_buffer[adc_num][adc_readings_index[adc_num]]);
		adc_readings_index[adc_num] = (adc_readings_index[adc_num] + 1) % ADC_AVERAGE_COUNT;
	}
}

int16_t adc_get_readings_average(uint8_t adc_num, uint8_t ch_num)
{
	int32_t sum = 0;

	for(uint8_t readings_num = 0; readings_num < ADC_AVERAGE_COUNT; readings_num++)
		sum += adc_readings_buffer[adc_num][readings_num][ch_num];

	return (int16_t)(sum / ADC_AVERAGE_COUNT);
}

void adc_fill_buffer(uint8_t adc_num)
{
	for(uint8_t readings_num = 0; readings_num < ADC_AVERAGE_COUNT; readings_num++)
	{
		while((adc[adc_num].get_status() & ADC_DRDY_MASK) != ADC_DRDY_MASK);
		adc[adc_num].getData(adc_readings_buffer[adc_num][adc_readings_index[adc_num]]);
		adc_readings_index[adc_num] = (adc_readings_index[adc_num] + 1) % ADC_AVERAGE_COUNT;
	}
}

void adc_set_tare(uint8_t adc_num)
{
	for(uint8_t ch_num = 0; ch_num < 8; ch_num++)
		adc_tare[adc_num][ch_num] = adc_get_readings_average(adc_num, ch_num);
}

void adc_set_OCAL(uint8_t adc_num)
{
	for(uint8_t channel = 0; channel < 8; channel++)
		adc[adc_num].writeOCAL(channel, adc_tare[adc_num][channel]);
}

void adc_set_OSR(uint16_t osr)
{
	for(uint8_t adc_num = 0; adc_num < ADC_COUNT; adc_num++)
		adc[adc_num].setOSR(osr);
}

