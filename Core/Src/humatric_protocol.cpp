#include "humatric_protocol.h"

UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;

uint8_t hp_rx_buffer[HP_BUFFER_SIZE] = {0};

T_Frame frame[PLATFORM_COUNT] =
{
	[0] =
	{
		.header = RSP_HEADER_MARKER,
		.address = 1,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	},
	[1] =
	{
		.header = RSP_HEADER_MARKER,
		.address = 2,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	}
};

uint8_t stream_enable_command = 0;
bool stream_first_frame[PLATFORM_COUNT] = {0};
bool acquisition_enable_flag[PLATFORM_COUNT] = {0};

void hp_rx_callback(uint16_t Size)
{
	HAL_UARTEx_ReceiveToIdle_DMA(&huart2, hp_rx_buffer, HP_BUFFER_SIZE);
	__HAL_DMA_DISABLE_IT(&hdma_usart2_rx, DMA_IT_HT);
	if(Size < HP_BUFFER_SIZE)
	{
		hp_parse_command(Size);
	}
}

void hp_init()
{
	__HAL_RCC_GPIOA_CLK_ENABLE();

	hp_dma_init();

	huart2.Instance = USART2;
	huart2.Init.BaudRate = 2000000;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart2) != HAL_OK)
		Error_Handler();
	HAL_UARTEx_ReceiveToIdle_DMA(&huart2, hp_rx_buffer, HP_BUFFER_SIZE);
	__HAL_DMA_DISABLE_IT(&hdma_usart2_rx, DMA_IT_HT);
}

void hp_dma_init()
{
	__HAL_RCC_DMA1_CLK_ENABLE();
	HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
}

void hp_parse_command(uint16_t Size)
{
	uint16_t header = ((uint16_t)hp_rx_buffer[0] << 8) | hp_rx_buffer[1];
	uint8_t address = hp_rx_buffer[2];
	uint8_t eot1 = hp_rx_buffer[Size - 2];
	uint8_t eot2 = hp_rx_buffer[Size - 1];
	uint8_t cmd = hp_rx_buffer[4];
	uint16_t crc = ((uint16_t)hp_rx_buffer[Size - 3] << 8) | hp_rx_buffer[Size - 4];

	uint8_t* crc_start = (uint8_t*)&hp_rx_buffer[2];
    uint8_t* crc_end = (uint8_t*)&hp_rx_buffer[Size - 4];
    size_t crc_len = crc_end - crc_start;
	uint16_t calculated_crc = crc16(crc_start, crc_len);

	if(eot1 == HP_EOT && eot2 == HP_EOT && header == CMD_HEADER_MARKER)
	{
		if(crc == calculated_crc)
		{
			switch(cmd)
			{
	        	case CMD_START_STREAM:
	        	case CMD_SET_CALIBRATION:
	        		if(address == BROADCAST_ADDRESS)
	        		{
	        			memset(stream_enable_flag, 1, sizeof(stream_enable_flag));
	        			memset(stream_first_frame, 1, sizeof(stream_first_frame));
	        		}
	        		else
	        		{
	        			stream_enable_flag[address - 1] = 1;
	        			stream_first_frame[address - 1] = 1;
	        		}
	        		stream_enable_command = cmd;
	        	break;

	            case CMD_STOP_STREAM:
	            case CMD_END_CALIBRATION:
	                if(address == BROADCAST_ADDRESS)
	                {
	                	memset(stream_enable_flag, 0, sizeof(stream_enable_flag));
	                	memset(stream_first_frame, 0, sizeof(stream_first_frame));
	                	memset(stream_timestamp_counter, 0, sizeof(stream_timestamp_counter));
	                }
	                else
	                {
	                	stream_enable_flag[address - 1] = 0;
	                	stream_first_frame[address - 1] = 0;
	                	stream_timestamp_counter[address - 1] = 0;
	                }
	                hp_send_ack(address, cmd);
	            break;

	            case CMD_SAVE_CALIBRATION:
	            	save_calibration_factors_flag = 1;
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_INCREASE_VALUE:
	            case CMD_DECREASE_VALUE:
	            {
	               	uint8_t axis = hp_rx_buffer[5];
	               	uint8_t calibration_direction;
	               	if(cmd == CMD_INCREASE_VALUE)
	               	{
	               		calibration_direction = INCREASE;
	               	}
	               	else if(cmd == CMD_DECREASE_VALUE)
	               	{
	               		calibration_direction = DECREASE;
	               	}
	               	plat_adjust_factor(address, axis, calibration_direction);
	            }
	            break;

	            case CMD_START_ACQ:
	                if(address == BROADCAST_ADDRESS)
	                {
	                	memset(acquisition_enable_flag, 1, sizeof(acquisition_enable_flag));
	                }
	                else
	                {
	                	acquisition_enable_flag[address - 1] = 1;
	                }
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_STOP_ACQ:
	                if(address == BROADCAST_ADDRESS)
	                {
	                	memset(acquisition_enable_flag, 0, sizeof(acquisition_enable_flag));
	                }
	                else
	                {
	                	acquisition_enable_flag[address - 1] = 0;
	                }
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_CLEAR_CACHE:
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_SET_SAMPLING_RATE:
	            	hp_set_sample_rate(hp_rx_buffer);
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_GET_SAMPLING_RATE:
	    			hp_send_sample_rate(address, cmd);
	    		break;

	            case CMD_SET_CHANNEL_MASK:
	            	hp_set_channel_mask(hp_rx_buffer);
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_GET_CHANNEL_MASK:
	            	hp_send_channel_mask(address, cmd);
	            break;

	            case CMD_SET_LAYOUT:
	            	hp_send_layout(address, cmd);
	            break;

	            case CMD_RUN_SELF_TEST:
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_GET_STATUS:
	            	hp_send_status(address, cmd);
	            break;

	            case CMD_GET_FW_VERSION:
	            	hp_send_fw_version(address, cmd);
	            break;

	            case CMD_GET_SERIAL_NUMBER:
	                hp_send_ID(address, cmd);
	            break;

	            case CMD_CONTROLLER_RESET:
	            	hp_send_ack(address, cmd);
	            	NVIC_SystemReset();
	            break;

	            case CMD_SET_SERIAL_PARAM:
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_SET_WIFI_SSID:
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_ANALOG_ENABLE:
	            	dac_output_enable_flag = (hp_rx_buffer[5] == 1) ? true : false;
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_SERVER_AP_ENABLE:
	            	server_ap_enable_flag = (hp_rx_buffer[5] == 1) ? true : false;
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_SERVER_BT_ENABLE:
	            	hp_send_ack(address, cmd);
	            break;

	            case CMD_SERVER_USB_ENABLE:
	            	hp_send_ack(address, cmd);
	            break;

	            default:
	            	hp_send_nack(0, cmd, ERR_UNKNOWN_COMMAND);
	            break;
			}
		}
		else
		{
			hp_send_nack(address, cmd, ERR_CRC);
			return;
		}
	}
	else
	{
		hp_send_nack(address, cmd, ERR_UNKNOWN_COMMAND);
		return;
	}
}

void hp_send_frame(uint8_t num)
{
    uint8_t* crc_start = (uint8_t*)&frame[num].address;
    uint8_t* crc_end = (uint8_t*)&frame[num].crc;
    size_t crc_len = crc_end - crc_start;

    frame[num].crc = crc16(crc_start, crc_len);

    if (huart2.gState == HAL_UART_STATE_ERROR)
    	HAL_UART_Abort(&huart2);

    uint32_t tickstart = HAL_GetTick();
    while (HAL_UART_GetState(&huart2) != HAL_UART_STATE_READY)
    {
    	if ((HAL_GetTick() - tickstart) > 500)
    	{
    		HAL_UART_Init(&huart2);
    		break;
    	}
    }
    HAL_UART_Transmit(&huart2, (uint8_t*)&frame[num], sizeof(T_Frame), HAL_MAX_DELAY);
}

void hp_send_ack(uint8_t address, uint8_t command)
{
	T_AckResponse ack_response =
	{
		.header = RSP_HEADER_MARKER,
		.address = address,
		.commandCode = command,
		.ackCode = HP_ACK,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};

    uint8_t* crc_start = (uint8_t*)&ack_response.address;
    uint8_t* crc_end = (uint8_t*)&ack_response.crc;
    size_t crc_len = crc_end - crc_start;

    ack_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&ack_response, sizeof(T_AckResponse), 5);
}

void hp_send_nack(uint8_t address, uint8_t command, uint16_t errorCode)
{
	T_NackResponse nack_response =
	{
		.header = RSP_HEADER_MARKER,
	    .address = address,
	    .commandCode = command,
		.nackCode = HP_NACK,
	    .errorCode = errorCode,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};


    uint8_t* crc_start = (uint8_t*)&nack_response.address;
    uint8_t* crc_end   = (uint8_t*)&nack_response.crc;
    size_t crc_len = crc_end - crc_start;

    nack_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&nack_response, sizeof(T_NackResponse), 5);
}

void hp_send_sample_rate(uint8_t address, uint8_t command)
{
	T_SampleRateResponse sample_rate_response =
	{
		.header = RSP_HEADER_MARKER,
		.address = address,
		.commandCode = command,
		.sampleRate = sample_rate,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};

    uint8_t* crc_start = (uint8_t*)&sample_rate_response.address;
    uint8_t* crc_end   = (uint8_t*)&sample_rate_response.crc;
    size_t crc_len = crc_end - crc_start;

    sample_rate_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&sample_rate_response, sizeof(T_SampleRateResponse), 5);
}

void hp_set_sample_rate(uint8_t *buf)
{
	sample_rate = (uint16_t)buf[6] << 8 | (uint16_t)buf[5];
}

void hp_send_channel_mask(uint8_t address, uint8_t command)
{
	T_ChannelMaskResponse channel_mask_response =
	{
		.header = RSP_HEADER_MARKER,
		.address = address,
		.commandCode = command,
		.channelMask = adc_channel_mask,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};

    uint8_t* crc_start = (uint8_t*)&channel_mask_response.address;
    uint8_t* crc_end   = (uint8_t*)&channel_mask_response.crc;
    size_t crc_len = crc_end - crc_start;

    channel_mask_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&channel_mask_response, sizeof(T_ChannelMaskResponse), 5);
}

void hp_set_channel_mask(uint8_t *buf)
{
	adc_channel_mask = buf[5];
}

void hp_send_layout(uint8_t address, uint8_t command)
{
	T_LayoutResponse layout_response =
	{
		.header = RSP_HEADER_MARKER,
		.address = address,
		.commandCode = command,
		.forceXmax = F_XY_MAX,
		.forceXmin = -F_XY_MAX,
		.forceYmax = F_XY_MAX,
		.forceYmin = -F_XY_MAX,
		.forceZmax = F_Z_MAX,
		.forceZmin = 0,
		.momentXmax = MOMENT_MAX,
		.momentXmin = -MOMENT_MAX,
		.momentYmax = MOMENT_MAX,
		.momentYmin = -MOMENT_MAX,
		.momentZmax = MOMENT_MAX,
		.momentZmin = -MOMENT_MAX,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};

    uint8_t* crc_start = (uint8_t*)&layout_response.address;
    uint8_t* crc_end   = (uint8_t*)&layout_response.crc;
    size_t crc_len = crc_end - crc_start;

    layout_response.crc = crc16(crc_start, crc_len);
    HAL_UART_Transmit(&huart2, (uint8_t*)&layout_response, sizeof(T_LayoutResponse), 5);
}

void hp_send_fw_version(uint8_t address, uint8_t command)
{
	T_FirmwareVersionResponse fw_version_response =
	{
		.header = RSP_HEADER_MARKER,
		.address = address,
		.commandCode = command,
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};

	const char* stm32_fw_version = "001.002.003";
	const char* esp32_fw_version = "002.005.001";

	strncpy(fw_version_response.stm32FW, stm32_fw_version, MAX_FW_VER_LEN);
	strncpy(fw_version_response.esp32FW, esp32_fw_version, MAX_FW_VER_LEN);
	fw_version_response.stm32FW[MAX_FW_VER_LEN - 1] = '\0';
	fw_version_response.esp32FW[MAX_FW_VER_LEN - 1] = '\0';

    uint8_t* crc_start = (uint8_t*)&fw_version_response.address;
    uint8_t* crc_end   = (uint8_t*)&fw_version_response.crc;
    size_t crc_len = crc_end - crc_start;

    fw_version_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&fw_version_response, sizeof(T_FirmwareVersionResponse), 5);
}

void hp_send_status(uint8_t address, uint8_t command)
{
	T_StatusResponse status_response =
	{
		.header = RSP_HEADER_MARKER,
		.address = address,
		.commandCode = command,
		.errorFlags = 0,		// TBD
		.temperature = ts_value,
		.serialParams = "123",
		.wifiSSID = "123",
		.wifiIP = {1, 2, 3, 4},
		.wifiMask = {1, 2, 3, 4},
		.wifiGW = {1, 2, 3, 4},
		.cacheFrames = 0,
		.calibrationFactorX = adc_calibration_multiply_factor[address - 1][3],
		.calibrationFactorY = adc_calibration_multiply_factor[address - 1][5],
		.calibrationFactorZ = adc_calibration_multiply_factor[address - 1][2],
		.eot1 = HP_EOT,
		.eot2 = HP_EOT
	};

    uint8_t* crc_start = (uint8_t*)&status_response.address;
    uint8_t* crc_end   = (uint8_t*)&status_response.crc;
    size_t crc_len = crc_end - crc_start;

    status_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&status_response, sizeof(T_StatusResponse), 5);
}

void hp_send_ID(uint8_t address, uint8_t command)
{
    T_SerialNumberResponse serial_number_response =
    {
        .header = RSP_HEADER_MARKER,
        .address = address,
        .commandCode = command,
        .eot1 = HP_EOT,
        .eot2 = HP_EOT
    };

    get_mcu_uid_ascii(serial_number_response.serialID);

    uint8_t* crc_start = (uint8_t*)&serial_number_response.address;
    uint8_t* crc_end = (uint8_t*)&serial_number_response.crc;
    size_t crc_len = crc_end - crc_start;

    serial_number_response.crc = crc16(crc_start, crc_len);

    HAL_UART_Transmit(&huart2, (uint8_t*)&serial_number_response, sizeof(serial_number_response), 5);
}

void get_mcu_uid_ascii(char *buff)
{
    const uint8_t *uid = (uint8_t*)0x1FFF7A10;
    char encoded[24] = {0};

    base64_encode(uid, 12, encoded);
    memcpy(buff, encoded, 16);

    buff[16] = '0';
    buff[17] = '0';
    buff[18] = '0';
    buff[19] = '\0';
}

void base64_encode(const uint8_t *in, size_t in_len, char *out)
{
    static const char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    size_t i = 0, j = 0;
    while (i < in_len)
    {
        uint32_t octet_a = i < in_len ? in[i++] : 0;
        uint32_t octet_b = i < in_len ? in[i++] : 0;
        uint32_t octet_c = i < in_len ? in[i++] : 0;

        uint32_t triple = (octet_a << 16) | (octet_b << 8) | octet_c;

        out[j++] = b64_table[(triple >> 18) & 0x3F];
        out[j++] = b64_table[(triple >> 12) & 0x3F];
        out[j++] = b64_table[(triple >> 6) & 0x3F];
        out[j++] = b64_table[triple & 0x3F];
    }

    out[j] = '\0';
}

uint16_t crc16(uint8_t *data, size_t length)
{
    uint16_t crc = 0xFFFF;

    for (size_t i = 0; i < length; ++i)
    {
        crc ^= (uint16_t)(data[i]) << 8;

        for (uint8_t bit = 0; bit < 8; ++bit)
        {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return crc;
}

void hp_send_byte(char data)
{
    uint8_t buf = (uint8_t)data;
    HAL_UART_Transmit(&huart2, &buf, 1, 1);
    while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_TC) == RESET);
}

void hp_send_string(const char* buff)
{
    while(*buff)
        hp_send_byte(*buff++);
}
