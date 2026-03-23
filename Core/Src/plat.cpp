#include "plat.h"

uint16_t sample_rate = 128;
uint32_t tare_update_last_time = 0;

int16_t force_z_previous[PLATFORM_COUNT] = {0};
bool isLoaded[PLATFORM_COUNT] = {0};
bool isLoadIncreasing[PLATFORM_COUNT] = {0};

void plat_control()
{
	for(uint8_t adc_num = ADC_0; adc_num < ADC_COUNT; adc_num++)
	{
		if(adc_presense[adc_num])
		{
			adc_get_readings(adc_num);
		}
	}
	calculate_data();

	for(uint8_t plat_num = 0; plat_num < PLATFORM_COUNT; plat_num++)
	{
		if(stream_enable_flag[plat_num])
		{
			frame[plat_num].commandCode = stream_enable_command;
			hp_send_frame(plat_num);
		}
	}
}

void plat_adjust_factor(uint8_t address, uint8_t axis, uint8_t direction)
{
	if(axis == X_AXIS)
	{
		if(direction == INCREASE)
		{
			if(address == 1)
			{
				adc_calibration_multiply_factor[0][3] += ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[1][3] += ADC_MF_ADJUST_STEP;
			}
			else if(address == 2)
			{
				adc_calibration_multiply_factor[2][3] += ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[3][3] += ADC_MF_ADJUST_STEP;
			}
		}
		else if(direction == DECREASE)
		{
			if(address == 1)
			{
				adc_calibration_multiply_factor[0][3] -= ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[1][3] -= ADC_MF_ADJUST_STEP;
			}
			else if(address == 2)
			{
				adc_calibration_multiply_factor[2][3] -= ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[3][3] -= ADC_MF_ADJUST_STEP;
			}
		}
	}
	else if(axis == Y_AXIS)
	{
		if(direction == INCREASE)
		{
			if(address == 1)
			{
				adc_calibration_multiply_factor[0][5] += ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[1][5] += ADC_MF_ADJUST_STEP;
			}
			else if(address == 2)
			{
				adc_calibration_multiply_factor[2][5] += ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[3][5] += ADC_MF_ADJUST_STEP;
			}
		}
		else if(direction == DECREASE)
		{
			if(address == 1)
			{
				adc_calibration_multiply_factor[0][5] -= ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[1][5] -= ADC_MF_ADJUST_STEP;
			}
			else if(address == 2)
			{
				adc_calibration_multiply_factor[2][5] -= ADC_MF_ADJUST_STEP;
				adc_calibration_multiply_factor[3][5] -= ADC_MF_ADJUST_STEP;
			}
		}
	}
	else if(axis == Z_AXIS)
	{
		if(direction == INCREASE)
		{
			if(address == 1)
			{
        		adc_calibration_multiply_factor[0][2] += ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[0][4] += ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[1][2] += ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[1][4] += ADC_MF_ADJUST_STEP;
			}
			else if(address == 2)
			{
        		adc_calibration_multiply_factor[2][2] += ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[2][4] += ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[3][2] += ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[3][4] += ADC_MF_ADJUST_STEP;
			}
		}
		else if(direction == DECREASE)
		{
			if(address == 1)
			{
        		adc_calibration_multiply_factor[0][2] -= ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[0][4] -= ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[1][2] -= ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[1][4] -= ADC_MF_ADJUST_STEP;
			}
			else if(address == 2)
			{
        		adc_calibration_multiply_factor[2][2] -= ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[2][4] -= ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[3][2] -= ADC_MF_ADJUST_STEP;
        		adc_calibration_multiply_factor[3][4] -= ADC_MF_ADJUST_STEP;
			}
		}
	}
}

void calculate_data()
{
	int32_t calibrated_readings[ADC_COUNT][8] = {0};

	for(uint8_t adc_num = 0; adc_num < ADC_COUNT; adc_num++)
	{
		for(uint8_t ch_num = 0; ch_num < 8; ch_num++)
		{
			calibrated_readings[adc_num][ch_num] = adc_get_readings_average(adc_num, ch_num) - adc_tare[adc_num][ch_num];
			if(ch_num == 2 || ch_num == 4)
				calibrated_readings[adc_num][ch_num] = abs(calibrated_readings[adc_num][ch_num]);
			calibrated_readings[adc_num][ch_num] *= adc_calibration_multiply_factor[adc_num][ch_num];
			calibrated_readings[adc_num][ch_num] /= adc_calibration_divider[adc_num][ch_num];
		}
	}

	uint8_t adc_first = 0, adc_second = 0, dac = 0;

	for(uint8_t plat_num = PLAT_0; plat_num <= PLAT_1; plat_num++)
	{
		if(plat_num == PLAT_0)
		{
			adc_first = ADC_0;
			adc_second = ADC_1;
			dac = DAC_0;
		}
		else if(plat_num == PLAT_1)
		{
			adc_first = ADC_2;
			adc_second = ADC_3;
			dac = DAC_1;
		}

		int32_t xcop[PLATFORM_COUNT], ycop[PLATFORM_COUNT];
		int32_t Fv_1[PLATFORM_COUNT], Fv_2[PLATFORM_COUNT],  Fv_3[PLATFORM_COUNT], Fv_4[PLATFORM_COUNT];
		int32_t Fx_1[PLATFORM_COUNT], Fx_2[PLATFORM_COUNT];

		frame[plat_num].forceX = (calibrated_readings[adc_first][3] + calibrated_readings[adc_second][3]) * 98 / 10000;
		frame[plat_num].forceY = (calibrated_readings[adc_first][5] + calibrated_readings[adc_second][5]) *98 / 10000;
		frame[plat_num].forceZ = (calibrated_readings[adc_first][2] + calibrated_readings[adc_first][4] + calibrated_readings[adc_second][2] + calibrated_readings[adc_second][4]) * 98 / 10000;

		Fv_1[plat_num] = calibrated_readings[adc_first][2] * 98 / 10000;
		Fv_2[plat_num] = calibrated_readings[adc_first][4] * 98 / 10000;
		Fv_3[plat_num] = calibrated_readings[adc_second][2] * 98 / 10000;
		Fv_4[plat_num] = calibrated_readings[adc_second][4] * 98 / 10000;

		Fx_1[plat_num] = calibrated_readings[adc_second][3] * 98 / 10000;
		Fx_2[plat_num] = calibrated_readings[adc_first][3] * 98 / 10000;

		frame[plat_num].momentX = 155 * ((Fv_3[plat_num] + Fv_4[plat_num]) - (Fv_1[plat_num] +Fv_2[plat_num])) / 1000;
		frame[plat_num].momentY = -7 * ((Fv_1[plat_num] + Fv_3[plat_num]) - (Fv_2[plat_num] + Fv_4[plat_num])) / 100;
		frame[plat_num].momentZ = 155 * (Fx_2[plat_num] - Fx_1[plat_num]) / 1000;

		if(stream_enable_flag[plat_num])
		{
			if(stream_first_frame[plat_num])
			{
				stream_first_frame[plat_num] = 0;
				frame[plat_num].timeStamp = 0;
			}
			else
			{
				frame[plat_num].timeStamp = stream_timestamp_counter[plat_num];
			}
		}

		if(frame[plat_num].forceZ > F_Z_THRESHOLD)
		{
			isLoaded[plat_num] = 1;
			xcop[plat_num] = -frame[plat_num].momentY * 100 / frame[plat_num].forceZ;
			ycop[plat_num] = frame[plat_num].momentX * 100 / frame[plat_num].forceZ;
		}
		else
		{
			isLoaded[plat_num] = 0;
		}

		if(abs(frame[plat_num].forceZ - force_z_previous[plat_num]) > F_Z_CHANGE_THRESHOLD)
		{
			isLoadIncreasing[plat_num] = 1;
		}
		else
		{
			isLoadIncreasing[plat_num] = 0;
		}
		force_z_previous[plat_num] = frame[plat_num].forceZ;

		dac_output[dac][DAC_CH_A] = (frame[plat_num].forceZ * 32767) / F_Z_MAX + 32767;
		dac_output[dac][DAC_CH_B] = (frame[plat_num].forceX * 32767) / F_XY_MAX + 32767;
		dac_output[dac][DAC_CH_C] = (frame[plat_num].forceY * 32767) / F_XY_MAX + 32767;
		dac_output[dac][DAC_CH_D] = (frame[plat_num].momentZ * 32767) / MOMENT_MAX + 32767;
		dac_output[dac][DAC_CH_E] = (frame[plat_num].momentX * 32767) / MOMENT_MAX + 32767;
		dac_output[dac][DAC_CH_F] = (frame[plat_num].momentY * 32767) / MOMENT_MAX + 32767;
		dac_output[dac][DAC_CH_G] = (xcop[plat_num] * 32767) / X_COP_MAX + 32767;
		dac_output[dac][DAC_CH_H] = (ycop[plat_num] * 32767) / Y_COP_MAX + 32767;
	}
}

void tare_control()
{
	if(HAL_GetTick() - tare_update_last_time > TARE_UPDATE_PERIOD)
	{
		tare_update_last_time = HAL_GetTick();
		update_tare();
	}
}

void update_tare()
{
	for(uint8_t plat_num = PLAT_0; plat_num <= PLAT_1; plat_num++)
	{
		if(!isLoaded[plat_num])
		{
			if(!isLoadIncreasing[plat_num])
			{
				uint8_t adc_first[2] = {ADC_0, ADC_2};
				uint8_t adc_second[2] = {ADC_1, ADC_3};
				for(uint8_t adc_num = adc_first[plat_num]; adc_num <= adc_second[plat_num]; adc_num++)
				{
					adc_set_tare(adc_num);
				}
			}
		}
	}
}
