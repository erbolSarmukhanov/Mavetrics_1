#ifndef INC_HUMATRIC_PROTOCOL_H_
#define INC_HUMATRIC_PROTOCOL_H_

#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include "main.h"

#define HP_BUFFER_SIZE						128

#define CMD_HEADER_MARKER    				0xFEED
#define RSP_HEADER_MARKER    				0xEFBE
#define BROADCAST_ADDRESS      				0xFF
#define MAX_SSID_LEN         				30
#define MAX_PASS_LEN         				64
#define MAX_SERIAL_PARAM     				20
#define MAX_FW_VER_LEN       				15
#define MAX_SERIAL_ID_LEN    				20
#define HP_EOT                 				0x04
#define HP_ACK         						0x06
#define HP_NACK        						0x15

typedef struct __attribute__((packed))
{
	uint16_t header;
	uint8_t address;
	uint8_t spare;
	uint8_t commandCode;
} T_CommandBase;

typedef struct __attribute__((packed))
{
	uint16_t header;
	uint8_t address;
	uint8_t commandCode;
	uint8_t ackCode;
	uint16_t crc;
	uint8_t eot1;
	uint8_t eot2;
} T_AckResponse;

typedef struct __attribute__((packed))
{
	uint16_t header;
	uint8_t address;
	uint8_t  commandCode;
	uint8_t nackCode;
	uint16_t errorCode;
	uint16_t crc;
	uint8_t eot1;
	uint8_t eot2;
} T_NackResponse;

typedef struct __attribute__((packed))
{
	uint16_t header;
	uint8_t address;
	uint8_t  commandCode;
	uint8_t notifyCode;
	uint16_t crc;
	uint8_t eot1;
	uint8_t eot2;
} T_Notify;

typedef struct __attribute__((packed))
{
 uint16_t header;
 uint8_t address;
 uint8_t commandCode;
 uint16_t sampleRate;
 uint16_t crc;
 uint8_t eot1;
 uint8_t eot2;
} T_SampleRateResponse;

typedef struct __attribute__((packed))
{
 uint16_t header;
 uint8_t address;
 uint8_t commandCode;
 char serialID[MAX_SERIAL_ID_LEN];
 uint16_t crc;
 uint8_t eot1;
 uint8_t eot2;
} T_SerialNumberResponse;

typedef struct __attribute__((packed))
{
 uint16_t header;
 uint8_t address;
 uint8_t commandCode;
 char stm32FW[MAX_FW_VER_LEN];
 char esp32FW[MAX_FW_VER_LEN];
 uint16_t crc;
 uint8_t eot1;
 uint8_t eot2;
} T_FirmwareVersionResponse;

typedef struct __attribute__((packed))
{
 uint16_t header;
 uint8_t address;
 uint8_t commandCode;
 uint8_t channelMask;
 uint16_t crc;
 uint8_t eot1;
 uint8_t eot2;
} T_ChannelMaskResponse;

typedef struct __attribute__((packed))
{
 uint16_t header;
 uint8_t address;
 uint8_t commandCode;
 uint32_t errorFlags;
 int8_t temperature;
 char serialParams[MAX_SERIAL_PARAM];
 char wifiSSID[MAX_SSID_LEN];
 uint8_t wifiIP[4];
 uint8_t wifiMask[4];
 uint8_t wifiGW[4];
 uint32_t cacheFrames;
 uint16_t calibrationFactorX;
 uint16_t calibrationFactorY;
 uint16_t calibrationFactorZ;
 uint16_t crc;
 uint8_t eot1;
 uint8_t eot2;
} T_StatusResponse;

typedef struct __attribute__((packed))
{
 uint16_t header;
 uint8_t address;
 uint8_t commandCode;
 int16_t forceXmax;
 int16_t forceXmin;
 int16_t forceYmax;
 int16_t forceYmin;
 int16_t forceZmax;
 int16_t forceZmin;
 int16_t momentXmax;
 int16_t momentXmin;
 int16_t momentYmax;
 int16_t momentYmin;
 int16_t momentZmax;
 int16_t momentZmin;
 uint16_t crc;
 uint8_t eot1;
 uint8_t eot2;
} T_LayoutResponse;

typedef enum
{
	CMD_START_STREAM      	= 0x01,
	CMD_START_ACQ         	= 0x02,
	CMD_STOP_ACQ          	= 0x03,
	CMD_CLEAR_CACHE       	= 0x04,
	CMD_STOP_STREAM       	= 0x05,
	CMD_GET_FRAME         	= 0x06,
	CMD_SET_SAMPLING_RATE 	= 0x07,
	CMD_GET_SAMPLING_RATE 	= 0x08,
	CMD_SET_CALIBRATION   	= 0x11,
	CMD_SET_CHANNEL_MASK  	= 0x12,
	CMD_GET_CHANNEL_MASK  	= 0x13,
	CMD_INCREASE_VALUE 	  	= 0x14,
	CMD_DECREASE_VALUE 	  	= 0x15,
	CMD_END_CALIBRATION	  	= 0x16,
	CMD_GET_CALIBRATION   	= 0x17,
	CMD_SET_LAYOUT		  	= 0x18,
	CMD_SAVE_CALIBRATION  	= 0x19,
	CMD_RUN_SELF_TEST     	= 0x21,
	CMD_GET_STATUS        	= 0x22,
	CMD_GET_FW_VERSION    	= 0x23,
	CMD_GET_SERIAL_NUMBER 	= 0x24,
	CMD_CONTROLLER_RESET  	= 0x25,
	CMD_SET_SERIAL_PARAM  	= 0x31,
	CMD_SET_WIFI_SSID     	= 0x32,
	CMD_SERVER_AP_ENABLE  	= 0x33,
	CMD_ANALOG_ENABLE 	  	= 0x34,
	CMD_SERVER_BT_ENABLE  	= 0x35,
	CMD_SERVER_USB_ENABLE  	= 0x36,

} ECommandCode;

typedef enum
{
    HP_RX_WAIT_HEADER1,
	HP_RX_WAIT_HEADER2,
	HP_RX_READ_BODY,
	HP_RX_WAIT_EOT1,
	HP_RX_WAIT_EOT2
} T_RxState;

typedef enum
{
	ERR_PLATFORM_NOT_EXIST = 1,
  	ERR_PLATFORM_NO_RESPONSE = 2,
 	ERR_INVALID_PARAMETER = 3,
 	ERR_SELF_TEST_FAILED = 4,
 	ERR_WIFI_CONNECTION_FAILED = 5,
 	ERR_WIFI_AP_START_FAILED = 6,
	ERR_UNKNOWN_COMMAND = 7,
 	ERR_UNEFFECTIVE_COMMAND = 8,
 	ERR_CRC = 9
} T_RxError;

typedef enum
{
	X_AXIS = 1,
	Y_AXIS = 2,
	Z_AXIS = 3
} T_Axis;

typedef enum
{
	INCREASE = 1,
	DECREASE = 2,
} T_CalibrationDirection;

extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_usart2_tx;
extern uint8_t hp_rx_buffer[HP_BUFFER_SIZE];
extern T_Frame frame[PLATFORM_COUNT];

extern uint8_t stream_enable_command;
extern bool stream_first_frame[PLATFORM_COUNT];
extern bool acquisition_enable_flag[PLATFORM_COUNT];

/* extern variables */
extern uint16_t sample_rate;

extern bool save_calibration_factors_flag;						// flash_data.cpp
extern uint8_t adc_channel_mask;								// adc.cpp
extern uint16_t adc_calibration_multiply_factor[ADC_COUNT][8];	// adc.cpp
extern uint16_t adc_calibration_divider[ADC_COUNT][8];			// adc.cpp
extern bool dac_output_enable_flag;								// dac.cpp
extern bool server_ap_enable_flag;								// server.cpp
extern bool stream_enable_flag[PLATFORM_COUNT];					// it
extern uint32_t stream_timestamp_counter[PLATFORM_COUNT];		// it
extern int8_t ts_value;										// temperature_sensor.cpp

void hp_rx_callback(uint16_t Size);
void hp_init();
void hp_dma_init();
void hp_dma_init();
void hp_parse_command(uint16_t Size);
void hp_send_frame(uint8_t num);
void hp_send_ack(uint8_t address, uint8_t command);
void hp_send_nack(uint8_t address, uint8_t command, uint16_t errorCode);
void hp_send_sample_rate(uint8_t address, uint8_t command);
void hp_set_sample_rate(uint8_t *buf);
void hp_send_channel_mask(uint8_t address, uint8_t command);
void hp_set_channel_mask(uint8_t *buf);
void hp_send_layout(uint8_t address, uint8_t command);
void hp_send_fw_version(uint8_t address, uint8_t command);
void hp_send_status(uint8_t address, uint8_t command);
void hp_send_ID(uint8_t address, uint8_t command);
void get_mcu_uid_ascii(char *buff);
void base64_encode(const uint8_t *in, size_t in_len, char *out);
uint16_t crc16(uint8_t *data, size_t length);
void hp_send_byte(char data);
void hp_send_string(const char* buff);


extern void plat_adjust_factor(uint8_t address, uint8_t axis, uint8_t direction);

static inline uint16_t read_u16_be(uint8_t *buf)
{
	return ((uint16_t)buf[0] << 8) | buf[1];
}

static inline uint16_t read_u16_le(uint8_t *buf)
{
    return (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
}

static inline uint16_t swap_uint16(uint16_t val)
{
    return (val << 8) | (val >> 8);
}

#endif /* INC_HUMATRIC_PROTOCOL_H_ */

