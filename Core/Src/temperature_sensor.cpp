#include "temperature_sensor.h"

ADC_HandleTypeDef hadc1;

int8_t ts_value;
uint32_t ts_read_last_time;

void ts_init()
{
	ADC_ChannelConfTypeDef sConfig = {0};

	__HAL_RCC_ADC1_CLK_ENABLE();

	hadc1.Instance = ADC1;
	hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	hadc1.Init.Resolution = ADC_RESOLUTION_8B;
	hadc1.Init.ScanConvMode = DISABLE;
	hadc1.Init.ContinuousConvMode = ENABLE;
	hadc1.Init.DiscontinuousConvMode = DISABLE;
	hadc1.Init.NbrOfConversion = 1;
	hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	if (HAL_ADC_Init(&hadc1) != HAL_OK)
		Error_Handler();

	sConfig.Channel = ADC_CHANNEL_TEMPSENSOR;
	sConfig.Rank = 1;
	sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
		Error_Handler();

	ts_read_last_time = HAL_GetTick();
}

void ts_control()
{
	if(HAL_GetTick() - ts_read_last_time > TS_READ_PERIOD)
	{
		ts_value = ts_get_temperature();
		ts_read_last_time = HAL_GetTick();
	}
}

uint8_t ts_get_temperature()
{
    uint32_t raw = 0;
    float Vsense = 0.0f;
    float temp_f = 0.0f;
    int temp_int = 0;

    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);

    raw = HAL_ADC_GetValue(&hadc1);
    Vsense = (float)raw * 3.3f / 255.0f;
    temp_f = ((Vsense - 0.76f) / 0.0025f) + 25.0f;
    temp_int = (int)(temp_f + 0.5f);
    if (temp_int < 0) temp_int = 0;
    if (temp_int > 255) temp_int = 255;

    return (uint8_t)temp_int;
}
