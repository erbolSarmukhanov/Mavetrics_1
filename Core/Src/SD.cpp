#include "SD.h"

SPI_HandleTypeDef hspi3;

uint32_t SD_save_last_time;

void SD_init()
{
	/* Configure SPI3 */
	hspi3.Instance = SPI3;
	hspi3.Init.Mode = SPI_MODE_MASTER;
	hspi3.Init.Direction = SPI_DIRECTION_2LINES;
	hspi3.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi3.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi3.Init.CLKPhase = SPI_PHASE_2EDGE;
	hspi3.Init.NSS = SPI_NSS_SOFT;
	hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
	hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi3.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi3.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi3) != HAL_OK)
		Error_Handler();

	/* Configure CS pin */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = SD_CS;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;									// mode is push-pull output
	GPIO_InitStruct.Pull = GPIO_PULLUP;											// pull-up pin
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;								// speed is high
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);										// configure CS pins
	HAL_GPIO_WritePin(GPIOC, SD_CS, GPIO_PIN_SET);

	HAL_Delay(1000);
	MX_FATFS_Init();

	SD_save_last_time = HAL_GetTick();
}

void SD_control()
{

	if(HAL_GetTick() - SD_save_last_time > SD_SAVE_PERIOD)
	{
		SD_save_data();
		SD_save_last_time = HAL_GetTick();
	}
}

void SD_save_data()
{
	f_mount(&USERFatFS, "", 0);
	f_open(&USERFile, "ADS131.txt", FA_WRITE | FA_OPEN_ALWAYS);
	f_puts("Hello!", &USERFile);
	f_close(&USERFile);
}
