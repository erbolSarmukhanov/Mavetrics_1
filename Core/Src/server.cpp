#include "server.h"

UART_HandleTypeDef huart4;

T_ServerMessage server_message;
uint8_t server_rx_buffer[10];
bool server_ap_enable_flag = 0;
bool server_rx_flag = 0;

void server_RxCpltCallback()
{
	server_rx_flag = 1;
	HAL_UART_Receive_IT(&huart4, server_rx_buffer, 10);
}

void server_init()
{
  huart4.Instance = UART4;
  huart4.Init.BaudRate = 115200;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart4) != HAL_OK)
    Error_Handler();
  HAL_UART_Receive_IT(&huart4, server_rx_buffer, 10);
}

void server_control()
{
	if(server_ap_enable_flag)
	{
		if(server_rx_flag)
		{
			server_rx_flag = 0;
			parse_server_message();
			if(server_message.command == SERVER_ADJUST_FACTOR_COMMAND)
			{
				plat_adjust_factor(server_message.padAddress, server_message.force_type, server_message.action);
			}
			else if(server_message.command == SERVER_SAVE_COMMAND)
			{
				flash_save_factors();
			}
		}
	}
}

void parse_server_message()
{
	server_message.command = server_rx_buffer[0];
	server_message.padAddress = server_rx_buffer[1];
	server_message.force_type = server_rx_buffer[2];
	server_message.action = server_rx_buffer[3];
}

void send_byte_to_server(char data)
{
	uint8_t buf = (uint8_t)data;
	HAL_UART_Transmit(&huart4, &buf, 1, 5);
}

void send_message_to_server(const char* buff)
{
	while(*buff != '\0')
	{
		send_byte_to_server(*buff);
		buff++;
	}
}

void send_data_to_server()
{
	uint8_t buffer[22];

	for(uint8_t adc_num = 0; adc_num < ADC_COUNT; adc_num++)
	{
		write_uint32(buffer, 0,  adc_num + 1);
		write_uint32(buffer, 4,  pad_fz[adc_num]);
		write_uint32(buffer, 8,  pad_fx[adc_num]);
		write_uint32(buffer, 12, pad_fy[adc_num]);
		write_uint32(buffer, 16, 0);

		uint16_t crc = crc16(buffer, 20);
		buffer[20] = crc >> 8;
		buffer[21] = crc & 0xFF;

		for(uint8_t i = 0; i < 22; i++)
		{
			send_byte_to_server(buffer[i]);
			HAL_Delay(1);
		}

		send_byte_to_server(0x7F);
		HAL_Delay(50);
	}
}

void write_uint32(uint8_t *buffer, uint8_t offset, uint32_t value)
{
	buffer[offset]     = (value >> 0) & 0xFF;
	buffer[offset + 1] = (value >> 8) & 0xFF;
	buffer[offset + 2] = (value >> 16) & 0xFF;
	buffer[offset + 3] = (value >> 24) & 0xFF;
}
