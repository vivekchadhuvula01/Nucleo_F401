/*
 * I2C_Slave_Functions.c
 *
 *  Created on: Feb 24, 2026
 *      Author: Admin
 */
#include "I2C_Slave_Functions.h"
#include "I2C_Slave_Variables.h"
#include "UART_Slave_Functions.h"

void I2C_Slave_Init(void){
	I2C_Slave_Ctrl.I2Cx = I2C1;
	I2C_Slave_Ctrl.Recv_Data_Byte = 0;
	I2C_Slave_Ctrl.CRC_Value = 0;
	I2C_Slave_Ctrl.Expected_Ans = 0;
	I2C_Slave_Ctrl.Expected_Ans_Recvd_Flag = 0;
	I2C_Slave_Ctrl.I2C_Busy_Flag = 0;
	I2C_Slave_Ctrl.I2C_Busy_Flag_Timeout_Cntr = 0;
	I2C_Slave_Ctrl.I2C_Recv_Timeout_Cntr = 0;
	I2C_Slave_Ctrl.Recv_Arr_Index = 0;
	I2C_Slave_Ctrl.Recv_Enable = 0;
	I2C_Slave_Ctrl.Recv_Error_Flag = 0;
	I2C_Slave_Ctrl.Recv_Flag = 0;

	I2C_Slave_Ctrl.I2Cx_Msg_List = I2C_Msg_List;
	I2C_Slave_Ctrl.I2Cx_Msg_List_Length = I2Cx_Msg_Len(I2C_Msg_List);

	I2C_Slave_Ctrl.Device_Addr = 1;

	/* Enable Events (includes ADDR and STOP detection) */
	LL_I2C_EnableIT_EVT(I2C_Slave_Ctrl.I2Cx); //

	/* Enable Buffer (includes RXNE and TXE) */
	LL_I2C_EnableIT_BUF(I2C_Slave_Ctrl.I2Cx); //

	/* Enable Error (includes NACK and Bus Errors) */
	LL_I2C_EnableIT_ERR(I2C_Slave_Ctrl.I2Cx); //

}



void I2C_Slave_While_Loop_Fn(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl){
	if(BASE64_Ctrl.Decode_Req_Flag == 1)
	{
		int status = BASE64_FUN_decode(BASE64_Input_Arr, I2Cx_Slave_Ctrl->Rx_Arr);
		if(status == BASE64_Success)
		{
			if( (I2Cx_Slave_Ctrl->Rx_Arr[0] == I2Cx_Slave_Ctrl->Device_Addr ) && ( (I2Cx_Slave_Ctrl->Rx_Arr[1] == 201 ) || ( I2Cx_Slave_Ctrl->Rx_Arr[1] == 202) ) )
			{
				if(I2Cx_Slave_Ctrl->Rx_Arr[2] < I2Cx_Slave_Ctrl->I2Cx_Msg_List_Length)
				{
					if(BASE64_Ctrl.Output_Length == (I2Cx_Slave_Ctrl->I2Cx_Msg_List[I2Cx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length))
					{
						I2Cx_Slave_Ctrl->CRC_Value = UART_crcFast(I2Cx_Slave_Ctrl->Rx_Arr, (I2Cx_Slave_Ctrl->I2Cx_Msg_List[I2Cx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length) - 1);
					}
					if(I2Cx_Slave_Ctrl->CRC_Value == I2Cx_Slave_Ctrl->Rx_Arr[I2Cx_Slave_Ctrl->I2Cx_Msg_List[I2Cx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length - 1])
					{
						I2Cx_Slave_Ctrl->I2Cx_Msg_List[I2Cx_Slave_Ctrl->Rx_Arr[2]].Callback_Fnc();
					}
					else{
						I2Cx_Slave_Ctrl->I2C_Busy_Flag = 0;
					}
				}
				else{
					I2Cx_Slave_Ctrl->I2C_Busy_Flag = 0;
				}
			}
			else{
				I2Cx_Slave_Ctrl->I2C_Busy_Flag = 0;
			}
		}
		BASE64_Ctrl.Decode_Req_Flag=0;
		BASE64_Ctrl.Busy_Flag=0;
	}
//	if(I2Cx_Slave_Ctrl->Recv_Error_Flag == 1){
//		MX_I2C1_Init();    // if error interrupt triggers reInit the I2C1
//	}
	BASE64_Ctrl.Decode_Req_Flag=0;
	BASE64_Ctrl.Busy_Flag=0;
	I2Cx_Slave_Ctrl->I2C_Busy_Flag = 0;
}



void I2C_Slave_ISR_Program(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl){
	if( LL_I2C_IsActiveFlag_RXNE(I2Cx_Slave_Ctrl->I2Cx)){
		I2C_Slave_Receive_ISR_Program(I2Cx_Slave_Ctrl);

	}
	else if( LL_I2C_IsActiveFlag_TXE(I2Cx_Slave_Ctrl->I2Cx)){
		I2C_Slave_Send_ISR_Program(I2Cx_Slave_Ctrl);

	}
}

void I2C_Slave_Receive_ISR_Program(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl){
	I2Cx_Slave_Ctrl->Recv_Data_Byte = LL_I2C_ReceiveData8(I2Cx_Slave_Ctrl->I2Cx);

	if(I2Cx_Slave_Ctrl->I2C_Busy_Flag == 0 && BASE64_Ctrl.Busy_Flag == 0) // check if i2c array and base64 array are not in use
	{
		if(I2Cx_Slave_Ctrl->Recv_Data_Byte == 0)   // start storing data from next byte if current byte is 0
		{
			I2Cx_Slave_Ctrl->Recv_Enable = 1;
			I2Cx_Slave_Ctrl->Recv_Arr_Index = 0;
		}
		else if( (I2Cx_Slave_Ctrl->Recv_Arr_Index < BASE64_Arr_Len) && (I2Cx_Slave_Ctrl->Recv_Data_Byte != 0) && (I2Cx_Slave_Ctrl->Recv_Data_Byte != 1) && (I2Cx_Slave_Ctrl->Recv_Enable == 1))
		{
			BASE64_Input_Arr[I2Cx_Slave_Ctrl->Recv_Arr_Index] = I2Cx_Slave_Ctrl->Recv_Data_Byte;
			I2Cx_Slave_Ctrl->Recv_Arr_Index++;
		}
		else if(I2Cx_Slave_Ctrl->Recv_Data_Byte == 1){
			BASE64_Ctrl.Busy_Flag = 1;
			I2Cx_Slave_Ctrl->I2C_Busy_Flag = 1;

			BASE64_Ctrl.Decode_Req_Flag=1;
			BASE64_Ctrl.Input_Length=I2Cx_Slave_Ctrl->Recv_Arr_Index;

			I2Cx_Slave_Ctrl->Recv_Enable=0;
		}
	}

}


void I2C_Slave_Send_ISR_Program(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl){
	BASE64_FUN_encode(I2Cx_Slave_Ctrl->Tx_Arr, BASE64_Output_Arr);
	I2Cx_Slave_Ctrl->Send_Index = 0;
	I2Cx_Slave_Ctrl->Send_Msg_Len = BASE64_Ctrl.Output_Length;
		LL_I2C_TransmitData8(I2Cx_Slave_Ctrl->I2Cx, 0);
		if(I2Cx_Slave_Ctrl->Send_Index < I2Cx_Slave_Ctrl->Send_Msg_Len){
			LL_I2C_TransmitData8(I2Cx_Slave_Ctrl->I2Cx, BASE64_Output_Arr[I2Cx_Slave_Ctrl->Send_Index]);
			I2Cx_Slave_Ctrl->Send_Index++;
		}
		LL_I2C_TransmitData8(I2Cx_Slave_Ctrl->I2Cx, 1);

}


void I2C_Slave_Cntrs_1ms_ISR_Fn(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl)
{
	if (I2Cx_Slave_Ctrl->I2C_Busy_Flag ==1)
 	{
		I2Cx_Slave_Ctrl->I2C_Busy_Flag_Timeout_Cntr++;
		if(I2Cx_Slave_Ctrl->I2C_Busy_Flag_Timeout_Cntr > I2C_Slave_Busy_Flag_Timeout_Cntr_Limit)
		{
			I2Cx_Slave_Ctrl->I2C_Busy_Flag_Timeout_Cntr = I2C_Slave_Busy_Flag_Timeout_Cntr_Limit;
		}
 	}
	else
	{
		I2Cx_Slave_Ctrl->I2C_Busy_Flag_Timeout_Cntr=0;
	}

}



void Get_FW_Version(void){
	I2C_Slave_Ctrl.Tx_Arr[0] = 1;
	I2C_Slave_Ctrl.Tx_Arr[1] = 2;
	I2C_Slave_Ctrl.Tx_Arr[2] = 3;
	I2C_Slave_Ctrl.Tx_Arr[3] = 4;
	I2C_Slave_Ctrl.Tx_Arr[4] = 5;
	I2C_Slave_Ctrl.Tx_Arr[5] = 1;
	I2C_Slave_Ctrl.Tx_Arr[6] = 2;
	I2C_Slave_Ctrl.Tx_Arr[7] = 3;
	I2C_Slave_Ctrl.Tx_Arr[8] = 4;
	I2C_Slave_Ctrl.Tx_Arr[9] = 5;
	I2C_Slave_Ctrl.Tx_Arr[10] = 0;

}


void Dummy_Func(void){

}
