#include "flash_data.h"

bool save_calibration_factors_flag = 0;

void flash_data_control()
{
	if(save_calibration_factors_flag)
	{
		save_calibration_factors_flag = 0;
		flash_save_factors();
	}
}

void Flash_ReadArray(uint32_t start_address, uint32_t *buffer, uint32_t length_words)
{
    for (uint32_t i = 0; i < length_words; i++)
    {
        buffer[i] = *(uint32_t *)(start_address + i * 4);
    }
}

void Flash_WriteArray(uint32_t start_address, uint32_t *data, uint32_t length_words)
{
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef EraseInit;
    uint32_t SectorError;

    EraseInit.TypeErase   = FLASH_TYPEERASE_SECTORS;
    EraseInit.Sector      = FLASH_SECTOR_11;
    EraseInit.NbSectors   = 1;
    EraseInit.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    if (HAL_FLASHEx_Erase(&EraseInit, &SectorError) != HAL_OK)
    {
        HAL_FLASH_Lock();
        return;
    }

    for (uint32_t i = 0; i < length_words; i++)
    {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, start_address + i * 4, data[i]) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return;
        }
    }

    HAL_FLASH_Lock();
}

int flash_check_factors()
{
    uint32_t buffer[TOTAL_WORDS];

    Flash_ReadArray(FLASH_USER_START_ADDR, buffer, TOTAL_WORDS);

    if (buffer[0] != FACTORS_IN_FLASH)
        return 0;

    uint8_t *p = (uint8_t *)&buffer[1];

    memcpy(adc_calibration_multiply_factor, p, SIZE_MF);
    p += SIZE_MF;

    memcpy(adc_calibration_divider, p, SIZE_DIV);

    return 1;
}

void flash_save_factors()
{
    uint32_t buffer[TOTAL_WORDS];

    buffer[0] = FACTORS_IN_FLASH;

    uint8_t *p = (uint8_t *)&buffer[1];

    memcpy(p, adc_calibration_multiply_factor, SIZE_MF);
    p += SIZE_MF;

    memcpy(p, adc_calibration_divider, SIZE_DIV);
    p += SIZE_DIV;

    Flash_WriteArray(FLASH_USER_START_ADDR, buffer, TOTAL_WORDS);
}
