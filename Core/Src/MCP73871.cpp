#include "MCP73871.h"

bool charge_state = CHARGE_DISABLE_STATE;

void MCP73871_init()
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();

	/* Configure SEL(PC15) pin as output */
	GPIO_InitStruct.Pin = MCP73871_SEL;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	SEL_HIGH;										// SEL_LOW selects USB, SEL_HIGH selects AC_DC adapter

	/* Configure CE(PC14) pin as output */
	GPIO_InitStruct.Pin = MCP73871_CE;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	CHARGE_DISABLE;									// disable charge for begin

	/* Configure TE(PC7) pin as output */
	GPIO_InitStruct.Pin = MCP73871_TE;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	TE_HIGH;										// TE_LOW turns off timer, TE_HIGH turns on timer

	/* Configure PC13/PC9 pins as inputs*/
	GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	/* Configure PROG2(PE5) pin */
	GPIO_InitStruct.Pin = MCP73871_PROG2;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
	PROG_2_LOW;										// when SEL low PROG2_LOW selects 100mA, PROG2_HIGH selects 500mA

	power_supply_control();
}

void power_supply_control()
{
	if(EXTERNALL_SUPPLY_CONNECTED)
	{
		if(charge_state == CHARGE_DISABLE_STATE)
		{
			charge_state = CHARGE_ENABLE_STATE;
			CHARGE_ENABLE;
		}
	}
	else if(EXTERNALL_SUPPLY_NOT_CONNECTED)
	{
		if(charge_state == CHARGE_ENABLE_STATE)
		{
			charge_state = CHARGE_DISABLE_STATE;
			CHARGE_DISABLE;
		}
	}
}

