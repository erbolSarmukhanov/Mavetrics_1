#include "printout.h"

bool printout_enable_flag = 1;
uint32_t printout_last_time = 0;

void printout_init()
{
	printout_last_time = HAL_GetTick();
}

void printout_control()
{
	if(printout_enable_flag)
	{
		if(HAL_GetTick() - printout_last_time > PRINTOUT_PERIOD)
		{
			//print_data();
			print_test();
			printout_last_time = HAL_GetTick();
		}
	}
}

void print_data()
{
	char buf[100];
	//uint32_t outputZ = 0, outputX = 0, outputY = 0;

	for(uint8_t adc_num = ADC_0; adc_num < ADC_COUNT; adc_num++)
	{
		//sprintf(buf, "ADC%d     forceZ: %6ld     forceX: %6ld     forceY: %6ld\r\n", adc_num + 1, pad_fz[adc_num], pad_fx[adc_num], pad_fy[adc_num]);
		serialPrint(buf);
	}

	serialPrint("\r\n");
	int16_t total_weight = frame[0].forceZ + frame[1].forceZ;
	sprintf(buf, "total weight: %6dN\r\n", total_weight);
	serialPrint(buf);

	serialPrint("\r\n");
	//outputZ = ((int32_t)dac_output[DAC_0][DAC_CH_A] - 32767) * 10000 / 32767;
	//outputX = ((int32_t)dac_output[DAC_0][DAC_CH_B] - 32767) * 10000 / 32767;
	//outputY = ((int32_t)dac_output[DAC_0][DAC_CH_C] - 32767) * 10000 / 32767;
	//sprintf(buf, "pads 1&2\r\n");
	//serialPrint(buf);
	//sprintf(buf, "forceZ: %ldN	%ldmV\r\n", pad_fz[0] + pad_fz[1], outputZ);
	//serialPrint(buf);
	//sprintf(buf, "forceX: %ldN	%ldmV\r\n", pad_fx[0] + pad_fx[1], outputX);
	//serialPrint(buf);
	//sprintf(buf, "forceY: %ldN	%ldmV\r\n\n", pad_fy[0] + pad_fy[1], outputY);
	//serialPrint(buf);

	//outputZ = ((int32_t)dac_output[DAC_1][DAC_CH_A] - 32767) * 10000 / 32767;
	//outputX = ((int32_t)dac_output[DAC_1][DAC_CH_B] - 32767) * 10000 / 32767;
	//outputY = ((int32_t)dac_output[DAC_1][DAC_CH_C] - 32767) * 10000 / 32767;
	//sprintf(buf, "pads 3&4\r\n");
	//serialPrint(buf);
	//sprintf(buf, "forceZ: %ldN	%ldmV\r\n", pad_fz[2] + pad_fz[3], outputZ);
	//serialPrint(buf);
	//sprintf(buf, "forceX: %ldN	%ldmV\r\n", pad_fx[2] + pad_fx[3], outputX);
	//serialPrint(buf);
	//sprintf(buf, "forceY: %ldN	%ldmV\r\n\n", pad_fy[2] + pad_fy[3], outputY);
	//serialPrint(buf);

	serialPrint("-------------------------------------------------------------------------\r\n");
}

void print_test()
{
	int32_t calibrated_readings[ADC_COUNT][8] = {0};
	char buf[100];

	for(uint8_t adc_num = 0; adc_num < 2; adc_num++)
	{
		for(uint8_t ch_num = 2; ch_num < 5; ch_num++)
		{
			calibrated_readings[adc_num][ch_num] = adc_get_readings_average(adc_num, ch_num) - adc_tare[adc_num][ch_num];
			if(ch_num == 2 || ch_num == 4)
				calibrated_readings[adc_num][ch_num] = abs(calibrated_readings[adc_num][ch_num]);
			calibrated_readings[adc_num][ch_num] *= adc_calibration_multiply_factor[adc_num][ch_num];
			calibrated_readings[adc_num][ch_num] /= adc_calibration_divider[adc_num][ch_num];
			calibrated_readings[adc_num][ch_num] = calibrated_readings[adc_num][ch_num] * 98 / 10000;
		}
		sprintf(buf, "ADC%d     ch2: %6ld     ch4: %6ld\r\n", adc_num + 1, calibrated_readings[adc_num][2], calibrated_readings[adc_num][4]);
		serialPrint(buf);
	}
	float correction_0_2 = 1.1245; //1.196;//1.1578;
	float correction_0_4 = 1.0412; //1.154;//1.2423;
	float correction_1_2 = 1.0856;//1.121;//1.0345;
	float correction_1_4 = 1.0234; //1.288;//1.1896;

	float total = calibrated_readings[0][2] * correction_0_2 + \
			      calibrated_readings[0][4] * correction_0_4 + \
				  calibrated_readings[1][2] * correction_1_2 + \
				  calibrated_readings[1][4] * correction_1_4;
	sprintf(buf, "Total: %4.1f\r\n", total);
	serialPrint(buf);
	serialPrint("------------------------------------------------------------\r\n");
}

void serialSendByte(char data)
{
	uint8_t buf = (uint8_t)data;
	HAL_UART_Transmit(&huart2, &buf, 1, 1);
	for(uint32_t i = 0; i < 1000; i++) __NOP();
}

void serialPrint(const char* buff)
{
	while(*buff != '\0')
	{
		serialSendByte(*buff);
		buff++;
	}
}
