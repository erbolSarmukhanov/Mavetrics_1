#include "ext_sync.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == EXT_SYNC_IN_Pin)
		HAL_GPIO_WritePin(EXT_SYNC_OUT_GPIO_Port, EXT_SYNC_OUT_Pin, HAL_GPIO_ReadPin(EXT_SYNC_OUT_GPIO_Port, EXT_SYNC_IN_Pin));
}

void ext_sync_init()
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	__HAL_RCC_GPIOC_CLK_ENABLE();

	/*Configure GPIO pin : EXT_SYNC_IN_Pin */
	GPIO_InitStruct.Pin = EXT_SYNC_IN_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(EXT_SYNC_IN_GPIO_Port, &GPIO_InitStruct);
	HAL_NVIC_SetPriority(EXT_SYNC_IN_EXTI_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(EXT_SYNC_IN_EXTI_IRQn);

	/*Configure GPIO pin : EXT_SYNC_OUT_Pin */
	GPIO_InitStruct.Pin = EXT_SYNC_OUT_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(EXT_SYNC_OUT_GPIO_Port, &GPIO_InitStruct);
}


