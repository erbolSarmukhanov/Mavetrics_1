#ifndef INC_SERVER_H_
#define INC_SERVER_H_

#include "main.h"
#include "humatric_protocol.h"

#define SERVER_ADJUST_FACTOR_COMMAND    4
#define SERVER_SAVE_COMMAND             5
#define SERVER_SEE_COMMAND              6
#define SERVER_SED_COMMAND              7
#define SERVER_POE_COMMAND              8
#define SERVER_POD_COMMAND              9

#define FORCE_X_TYPE              		1
#define FORCE_Y_TYPE              		2
#define FORCE_Z_TYPE              		3

#define INCREASE_ACTION           		1
#define DECREASE_ACTION           		2

typedef struct __attribute__((packed))
{
	uint8_t command;
	uint8_t padAddress;
	uint8_t  force_type;
	uint8_t action;
} T_ServerMessage;

extern int32_t pad_fz[ADC_COUNT], pad_fx[ADC_COUNT], pad_fy[ADC_COUNT];
extern T_ServerMessage server_message;
extern UART_HandleTypeDef huart4;
extern volatile bool send_to_server_time_flag;
extern uint8_t server_rx_buffer[10];
extern bool server_rx_flag;

void server_RxCpltCallback();
void server_init();
void server_control();
void parse_server_message();
void send_byte_to_server(char data);
void send_message_to_server(const char* buff);
void send_data_to_server();
void write_uint32(uint8_t *buffer, uint8_t offset, uint32_t value);
extern void flash_save_factors();


#endif /* INC_SERVER_H_ */
