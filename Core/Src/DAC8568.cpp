#include "DAC8568.h"

DAC8568::DAC8568(GPIO_TypeDef* cs_gpio, uint16_t cs_pin, GPIO_TypeDef* ldac_gpio, uint16_t ldac_pin, GPIO_TypeDef* clr_gpio, uint16_t clr_pin)
{
	CS_GPIO = cs_gpio; CS = cs_pin;
	LDAC_GPIO = ldac_gpio; LDAC = ldac_pin;
	CLR_GPIO = clr_gpio; CLR = clr_pin;
}

/**
  * @brief  Enable clock, configure CS/LDAC and CLR pins as outputs and set them high
  * @param  no parameters
  * @retval no return
  */
void DAC8568::init()
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	/* Enable CS/LDAC/CLR GPIO clock */
	if(CS_GPIO == GPIOA || LDAC_GPIO == GPIOA || CLR_GPIO == GPIOA)
		__HAL_RCC_GPIOA_CLK_ENABLE();
	if(CS_GPIO == GPIOB || LDAC_GPIO == GPIOB || CLR_GPIO == GPIOB)
		__HAL_RCC_GPIOB_CLK_ENABLE();
	if(CS_GPIO == GPIOC || LDAC_GPIO == GPIOC || CLR_GPIO == GPIOC)
		__HAL_RCC_GPIOC_CLK_ENABLE();
	if(CS_GPIO == GPIOD || LDAC_GPIO == GPIOD || CLR_GPIO == GPIOD)
		__HAL_RCC_GPIOD_CLK_ENABLE();
	if(CS_GPIO == GPIOI || LDAC_GPIO == GPIOI || CLR_GPIO == GPIOI)
		__HAL_RCC_GPIOI_CLK_ENABLE();
	if(CS_GPIO == GPIOE || LDAC_GPIO == GPIOE || CLR_GPIO == GPIOE)
		__HAL_RCC_GPIOE_CLK_ENABLE();

	/* Configure CS pin */
	GPIO_InitStruct.Pin = CS;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;									// mode is push-pull output
	GPIO_InitStruct.Pull = GPIO_PULLUP;											// pull-up pin
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;								// speed is high
	HAL_GPIO_Init(CS_GPIO, &GPIO_InitStruct);									// configure CS pins
	cs_high();																	// set CS pin high

	/* Configure LDAC pin */
	GPIO_InitStruct.Pin = LDAC;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;									// mode is push-pull output
	GPIO_InitStruct.Pull = GPIO_PULLUP;											// pull-up pin
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;								// speed is high
	HAL_GPIO_Init(LDAC_GPIO, &GPIO_InitStruct);									// configure LDAC pins
	ldac_high();																// set LDAC pin high

	/* Configure CLR pin */
	GPIO_InitStruct.Pin = CLR;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;									// mode is push-pull output
	GPIO_InitStruct.Pull = GPIO_PULLUP;											// pull-up pin
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;								// speed is high
	HAL_GPIO_Init(CLR_GPIO, &GPIO_InitStruct);									// configure CLR pins
	clr_high();																	// set CLR pin high
}

/**
  * @brief  Power-up DAC channel
  * @param  Channel number
  * @retval no return
  */
void DAC8568::power_up(uint8_t channel)
{
	uint8_t control = DAC8568_POWER_UP_DOWN;
	uint8_t address= 0;
	uint16_t data = (1 << channel) >> 4;
	uint8_t feature = 0x0F & (1 << channel);
	write_command(control, address, data, feature);
}

/**
  * @brief  Up internal reference
  * @param  no parameters
  * @retval no return
  */
void DAC8568::internal_reference_up()
{
	uint8_t control = DAC8568_INT_REF_UP_DOWN;
	uint8_t address = 0;
	uint16_t data = 0;
	uint8_t feature = 1;
	write_command(control, address, data, feature);
}

/**
  * @brief  Down internal reference
  * @param  no parameters
  * @retval no return
  */
void DAC8568::internal_reference_down()
{
	uint8_t control = DAC8568_INT_REF_UP_DOWN;
	uint8_t address = 0;
	uint16_t data = 0;
	uint8_t feature = 0;
	write_command(control, address, data, feature);
}

/**
  * @brief  Write and update DAC channel
  * @param  Channel number
  * @param  Value to be write
  * @retval no return
  */
void DAC8568::write_update_channel(uint8_t channel, uint16_t value)
{
	uint8_t control = DAC8568_WRITE_UPDATE_CHANNEL;
	uint8_t address = channel;
	uint16_t data = value;
	uint8_t feature = 0;
	write_command(control, address, data, feature);
}

/**
  * @brief  Write command
  * @param  Control field value
  * @param  Address field value
  * @param  Data field value
  * @param  Feature field value
  * @retval no return
  */
void DAC8568::write_command(uint8_t control, uint8_t address, uint16_t data, uint8_t feature)
{
	uint8_t matrix[4] = {0};
	matrix[0] = control;
	matrix[1] = (uint8_t)(address << 4) | (uint8_t)(data >> 12);
	matrix[2] = (uint8_t)(data >> 4);
	matrix[3] = (uint8_t)(data << 4) | feature;

	cs_low();
	HAL_SPI_Transmit(&hspi2, matrix, 4, 4);
	cs_high();
}


/**
  * @brief  Reset CS pin
  */
void DAC8568::cs_low()
{
	HAL_GPIO_WritePin(CS_GPIO, CS, GPIO_PIN_RESET);
}

/**
  * @brief  Set CS pin
  */
void DAC8568::cs_high()
{
	HAL_GPIO_WritePin(CS_GPIO, CS, GPIO_PIN_SET);
}

/**
  * @brief  Reset CS pin
  */
void DAC8568::ldac_low()
{
	HAL_GPIO_WritePin(LDAC_GPIO, LDAC, GPIO_PIN_RESET);
}

/**
  * @brief  Set LDAC pin
  */
void DAC8568::ldac_high()
{
	HAL_GPIO_WritePin(LDAC_GPIO, LDAC, GPIO_PIN_SET);
}

/**
  * @brief  Reset CLR pin
  */
void DAC8568::clr_low()
{
	HAL_GPIO_WritePin(CLR_GPIO, CLR, GPIO_PIN_RESET);
}

/**
  * @brief  Set CLR pin
  */
void DAC8568::clr_high()
{
	HAL_GPIO_WritePin(CLR_GPIO, CLR, GPIO_PIN_SET);
}
