/*
 * I2C_Slave_Variables.h
 *
 *  Created on: Feb 24, 2026
 *      Author: Admin
 */

#ifndef SRC_F401_I2C_SLAVE_LIB_I2C_SLAVE_VARIABLES_H_
#define SRC_F401_I2C_SLAVE_LIB_I2C_SLAVE_VARIABLES_H_

#include "i2c.h"
#include "BASE64_VAR.h"
#include "BASE64_FUN.h"


#define I2C_Slave_Busy_Flag_Timeout_Cntr_Limit ( 200*2)
#define I2C_Slave_Recv_Timeout_Cntr_Cntr_Limit 200
#define I2C_Slave_Resend_Delay_Cntr_Limit 50


#define I2C_Send_Ack_Wait_Time_Limit 30000 // these many counts of interrupt time length

#define Arr_Length 100

struct I2C_Ctrl_Struct
{
	I2C_TypeDef		*I2Cx;
	const struct I2C_Msg_Struct* I2Cx_Msg_List;
	volatile uint32_t	I2C_Busy_Flag_Timeout_Cntr;
	volatile uint32_t	Resend_Delay_Cntr;
	volatile uint32_t	I2C_Recv_Timeout_Cntr;

	volatile uint16_t	    Send_Arr_Index;
	volatile uint16_t	    Send_Msg_Len;
	volatile uint16_t	    Recv_Arr_Index;

	volatile uint8_t	    I2C_Busy_Flag;
	volatile uint8_t	    Send_Enable;
	volatile uint8_t     	Send_Error;
	volatile uint8_t	    Recv_Flag;
	volatile uint8_t	    Recv_Enable;
	volatile uint8_t	    Recv_Data_Byte;
	volatile uint8_t	    Recv_Error_Flag;
	volatile uint8_t      Recv_Cmplt;
	volatile uint8_t	    CRC_Value;
	volatile uint8_t 		I2Cx_Msg_List_Length;
	volatile uint8_t     	Rx_Ready;

	volatile uint8_t Device_Addr_Src;
	volatile uint8_t Device_Addr_Dst_1;
	volatile uint8_t Device_Addr_Dst_2;

	volatile uint8_t Tx_Arr[Arr_Length];
	volatile uint8_t Rx_Arr[Arr_Length];


};

extern struct I2C_Ctrl_Struct I2C_Slave_Ctrl;


struct I2C_Msg_Struct
{
	volatile uint16_t Send_Array_Length;
	volatile uint16_t Recv_Array_Length;
	volatile void (*Callback_Fnc)(void);
};

extern const struct I2C_Msg_Struct  I2C_Msg_List[20];

#define I2Cx_Msg_Len(I2Cx_Msg_Struct) (sizeof(I2Cx_Msg_Struct)/sizeof(I2Cx_Msg_Struct[0]))

extern const uint8_t I2C_crcTable[256];


#endif /* SRC_F401_I2C_SLAVE_LIB_I2C_SLAVE_VARIABLES_H_ */
