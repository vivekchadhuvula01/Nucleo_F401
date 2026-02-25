/*
 * UART_Slave_Variables.h
 *
 *  Created on: Jul 4, 2025
 *      Author: Admin
 */

#ifndef SRC_UART_SLAVE_LIB_UART_SLAVE_VARIABLES_H_
#define SRC_UART_SLAVE_LIB_UART_SLAVE_VARIABLES_H_

#include "main.h"
#include "BASE64_VAR.h"

//0-disable, 1-enable
#define RS485_Enable 1

//delay b/w changing pin state and sending data
#define RS485_Delay 2

#if RS485_Enable==1
	//transmit & recieve
//	#define UART_RS485_Bus_Ctrl_Set_Rx_Mode(UARTx_Ctrl_Struct) (UARTx_Ctrl_Struct.RS485_GPIO_Port->ODR &= ~UARTx_Ctrl_Struct.RS485_GPIO_Pin)
//	#define UART_RS485_Bus_Ctrl_Set_Tx_Mode(UARTx_Ctrl_Struct) (UARTx_Ctrl_Struct.RS485_GPIO_Port->ODR |=  UARTx_Ctrl_Struct.RS485_GPIO_Pin)

	#define UART_RS485_Bus_Ctrl_Set_Rx_Mode(UARTx_Ctrl_Struct) (UARTx_Ctrl_Struct.RS485_GPIO_Port->ODR |= UARTx_Ctrl_Struct.RS485_GPIO_Pin)
	#define UART_RS485_Bus_Ctrl_Set_Tx_Mode(UARTx_Ctrl_Struct) (UARTx_Ctrl_Struct.RS485_GPIO_Port->ODR &=  ~UARTx_Ctrl_Struct.RS485_GPIO_Pin)

	//transmit only
//	#define UART4_RS485_Bus_Ctrl_Set_Rx_Mode (UART4_RS485_Bus_Ctrl_GPIO_Port->ODR &= ~UART4_RS485_Bus_Ctrl_GPIO_Pin)
//	#define UART4_RS485_Bus_Ctrl_Set_Tx_Mode (UART4_RS485_Bus_Ctrl_GPIO_Port->ODR &= ~UART4_RS485_Bus_Ctrl_GPIO_Pin)
//
//	//recieve only
//	#define UART_RS485_Bus_Ctrl_Set_Rx_Mode(UARTx_Ctrl_Struct) (UARTx_Ctrl_Struct.RS485_GPIO_Port->ODR |=  UARTx_Ctrl_Struct.RS485_GPIO_Pin)
//	#define UART_RS485_Bus_Ctrl_Set_Tx_Mode(UARTx_Ctrl_Struct) (UARTx_Ctrl_Struct.RS485_GPIO_Port->ODR |=  UARTx_Ctrl_Struct.RS485_GPIO_Pin)
#else
	#define UART_RS485_Bus_Ctrl_Set_Rx_Mode(UARTx_Ctrl_Struct) ((void)0)
	#define UART_RS485_Bus_Ctrl_Set_Tx_Mode(UARTx_Ctrl_Struct) ((void)0)
#endif


#define UART_Slave_Busy_Flag_Timeout_Cntr_Limit (BASE64_Arr_Len*2)
#define UART_Slave_Recv_Timeout_Cntr_Cntr_Limit 200
#define UART_Slave_Resend_Delay_Cntr_Limit 50


#define UART_Send_Ack_Wait_Time_Limit 30000 // these many counts of interrupt time length

extern const uint8_t UART_crcTable[256];

struct UART_Ctrl_Struct
{
	USART_TypeDef		*UARTx;
	volatile uint32_t	UART_Busy_Flag_Timeout_Cntr;
	volatile uint8_t	UART_Busy_Flag;
	volatile uint32_t	UART_Recv_Timeout_Cntr;
	volatile uint8_t	Expected_Ans;
	volatile uint8_t	Expected_Ans_Recvd_Flag;
	volatile uint16_t	Send_Index;
	volatile uint16_t	Send_Msg_Len;
	volatile uint8_t	Send_Enable;
	volatile uint8_t	Recv_Flag;
	volatile uint8_t	Recv_Enable;
	volatile uint8_t	Recv_Data_Byte;
	volatile uint16_t	Recv_Arr_Index;
	volatile uint32_t	Resend_Delay_Cntr;
	volatile uint8_t	Recv_Eror_Flag;
	volatile uint8_t	CRC_Value;

	volatile uint8_t Tx_Arr[BASE64_Arr_Len];
	volatile uint8_t Rx_Arr[BASE64_Arr_Len];

	const struct UART_Msg_Struct* MPPT_UARTx_Msg_List;
	volatile uint8_t MPPT_UARTx_Msg_List_Length;

	const struct UART_Msg_Struct* BMS_UARTx_Msg_List;
	volatile uint8_t BMS_UARTx_Msg_List_Length;

	volatile uint8_t	BMS_RS485_Device_ID;
	volatile uint8_t MPPT_RS485_Device_ID;
	GPIO_TypeDef* 		RS485_GPIO_Port;
	volatile uint32_t 	RS485_GPIO_Pin;
};

extern struct UART_Ctrl_Struct UART_Slave_Ctrl;


struct UART_Msg_Struct
{
	volatile uint16_t Send_Array_Length;
	volatile uint16_t Recv_Array_Length;
	volatile void (*Callback_Fnc)();
};

#define UARTx_Msg_Len(UARTx_Msg_Struct) (sizeof(UARTx_Msg_Struct)/sizeof(UARTx_Msg_Struct[0]))
extern const struct UART_Msg_Struct MPPT_UART_Msg[10],BMS_UART_Msg[20];

#endif /* SRC_UART_SLAVE_LIB_UART_SLAVE_VARIABLES_H_ */
