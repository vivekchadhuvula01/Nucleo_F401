/*
 * I2C_Slave_Variables.c
 *
 *  Created on: Feb 24, 2026
 *      Author: Admin
 */

#include "I2C_Slave_Variables.h"
#include "I2C_Slave_Functions.h"


struct I2C_Ctrl_Struct I2C_Slave_Ctrl;

const struct I2C_Msg_Struct  I2C_Msg_List[20] = {
		{//0
				.Send_Array_Length = 4,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &Dummy_Func
		},
		{//1
				.Send_Array_Length = 11,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &Get_FW_Version
		}
};
