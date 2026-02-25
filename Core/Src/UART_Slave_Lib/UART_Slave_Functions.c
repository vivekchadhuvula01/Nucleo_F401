/*
 * UART_Slave_Functions.c
 *
 *  Created on: Jul 4, 2025
 *      Author: Admin
 */

#include "usart.h"
#include "main.h"
#include <string.h>

#include "UART_Slave_Functions.h"
#include "UART_Slave_Variables.h"

//#include "MPPT_Functions.h"
//#include "MPPT_Variables.h"
//
//#include "Sat_Bat_Pack_Functions.h"
//#include "Sat_Bat_Pack_Variables.h"
//
//#include "DS620_Temp_Sen_Functions.h"
//#include "DS620_Temp_Sen_Variables.h"

#include "BASE64_VAR.h"
#include "BASE64_FUN.h"
#include "delay.h"

#include "RTC_Lib.h"

#include "stm32f4xx.h"

void UART2_Slave_Init(void){
	UART_Slave_Ctrl.UARTx = USART2;
	UART_Slave_Ctrl.CRC_Value=0;
	UART_Slave_Ctrl.Expected_Ans=0;
	UART_Slave_Ctrl.Expected_Ans_Recvd_Flag=0;
	UART_Slave_Ctrl.Recv_Arr_Index=0;
	UART_Slave_Ctrl.Recv_Data_Byte=0;
	UART_Slave_Ctrl.Recv_Enable=0;
	UART_Slave_Ctrl.Recv_Eror_Flag=0;
	UART_Slave_Ctrl.Recv_Flag=0;
	UART_Slave_Ctrl.Resend_Delay_Cntr=0;
	UART_Slave_Ctrl.Send_Enable=0;
	UART_Slave_Ctrl.Send_Index=0;
	UART_Slave_Ctrl.Send_Msg_Len=0;
	UART_Slave_Ctrl.UART_Busy_Flag=0;
	UART_Slave_Ctrl.UART_Busy_Flag_Timeout_Cntr=0;
	UART_Slave_Ctrl.UART_Recv_Timeout_Cntr=0;

	UART_Slave_Ctrl.MPPT_UARTx_Msg_List = MPPT_UART_Msg;
	UART_Slave_Ctrl.MPPT_UARTx_Msg_List_Length = UARTx_Msg_Len(MPPT_UART_Msg);

	UART_Slave_Ctrl.BMS_UARTx_Msg_List = BMS_UART_Msg;
	UART_Slave_Ctrl.BMS_UARTx_Msg_List_Length = UARTx_Msg_Len(BMS_UART_Msg);

	UART_Slave_Ctrl.BMS_RS485_Device_ID = 9;
	UART_Slave_Ctrl.MPPT_RS485_Device_ID = 13;

//	UART_Slave_Ctrl.RS485_GPIO_Port = RS485_Bus_Ctrl_GPIO_Port;
//	UART_Slave_Ctrl.RS485_GPIO_Pin  = RS485_Bus_Ctrl_Pin;

	UART_RS485_Bus_Ctrl_Set_Rx_Mode(UART_Slave_Ctrl);
	Delay_1us(RS485_Delay);

	LL_USART_EnableIT_RXNE(UART_Slave_Ctrl.UARTx);
}



void UART_Slave_While_Loop_Fn(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl)
{
	if(BASE64_Ctrl.Decode_Req_Flag==1)
		{
			int status=BASE64_FUN_decode(BASE64_Input_Arr, UARTx_Slave_Ctrl->Rx_Arr);

			if (status==BASE64_Success)
			{
				if(((UARTx_Slave_Ctrl->Rx_Arr[0] == UARTx_Slave_Ctrl->BMS_RS485_Device_ID)  || (UARTx_Slave_Ctrl->Rx_Arr[0] == UARTx_Slave_Ctrl->MPPT_RS485_Device_ID)) && ((UARTx_Slave_Ctrl->Rx_Arr[1] == 201) || (UARTx_Slave_Ctrl->Rx_Arr[1] == 202)))   // checks for dest and src addr from master
				{
					if(UARTx_Slave_Ctrl->Rx_Arr[0] == UARTx_Slave_Ctrl->BMS_RS485_Device_ID)
					{
						if(UARTx_Slave_Ctrl->Rx_Arr[2]< UARTx_Slave_Ctrl->BMS_UARTx_Msg_List_Length)  // checks for msgID less than msg_list_length
						{
							if((BASE64_Ctrl.Output_Length== (UARTx_Slave_Ctrl->BMS_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length) ))
							{

								UARTx_Slave_Ctrl->CRC_Value = UART_crcFast((UARTx_Slave_Ctrl->Rx_Arr),UARTx_Slave_Ctrl->BMS_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length - 1  );

								if(UARTx_Slave_Ctrl->CRC_Value == UARTx_Slave_Ctrl->Rx_Arr[UARTx_Slave_Ctrl->BMS_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length - 1] )
								{
									/*Cntr.OBC_Ping_Timeout_Cntr = 0;*/
									UARTx_Slave_Ctrl->BMS_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Callback_Fnc();
								}
							else
							{
								UARTx_Slave_Ctrl->UART_Busy_Flag=0;
							}
						 }
						else
						{
							UARTx_Slave_Ctrl->UART_Busy_Flag=0;
						}
					}
					else
					{
						UARTx_Slave_Ctrl->UART_Busy_Flag=0;
					}
				}
				if(UARTx_Slave_Ctrl->Rx_Arr[0] == UARTx_Slave_Ctrl->MPPT_RS485_Device_ID)
				{
					if(UARTx_Slave_Ctrl->Rx_Arr[2]< UARTx_Slave_Ctrl->MPPT_UARTx_Msg_List_Length)  // checks for msgID less than msg_list_length
					{
						if((BASE64_Ctrl.Output_Length== (UARTx_Slave_Ctrl->MPPT_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length) ))
						{

							UARTx_Slave_Ctrl->CRC_Value = UART_crcFast((UARTx_Slave_Ctrl->Rx_Arr),UARTx_Slave_Ctrl->MPPT_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length - 1  );

						if(UARTx_Slave_Ctrl->CRC_Value == UARTx_Slave_Ctrl->Rx_Arr[UARTx_Slave_Ctrl->MPPT_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Recv_Array_Length - 1] )
						{
							/*Cntr.OBC_Ping_Timeout_Cntr = 0;*/
							UARTx_Slave_Ctrl->MPPT_UARTx_Msg_List[UARTx_Slave_Ctrl->Rx_Arr[2]].Callback_Fnc();
						}
						else
						{
							UARTx_Slave_Ctrl->UART_Busy_Flag=0;
						}
					}
					else
					{
						UARTx_Slave_Ctrl->UART_Busy_Flag=0;
					}
				}
					else
					{
						UARTx_Slave_Ctrl->UART_Busy_Flag=0;
					}
					}
				}
				else
				{
					UARTx_Slave_Ctrl->UART_Busy_Flag=0;
				}
			}
			else
			{
				UARTx_Slave_Ctrl->UART_Busy_Flag=0;
			}
			BASE64_Ctrl.Decode_Req_Flag=0;
			BASE64_Ctrl.Busy_Flag=0;
		}
}


unsigned char UART_crcFast(volatile unsigned char message[],uint32_t nbyte)
{
   unsigned char  data,remainder =0;
   uint32_t  byte;

    for (byte = 0; byte < nbyte; ++byte)
    {
       data =(message[byte]) ^ (remainder);
       remainder = UART_crcTable[data] ^ (message[byte] << 8);

    }
     return (remainder);
}


void UART_Slave_Receive_ISR_Program(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl)
{
	UARTx_Slave_Ctrl->Recv_Data_Byte= LL_USART_ReceiveData8(UARTx_Slave_Ctrl->UARTx);


      if( (UARTx_Slave_Ctrl->UART_Busy_Flag==0) && (BASE64_Ctrl.Busy_Flag==0) ) // check if uart array and base64 array are not in use
      {

    	  if(UARTx_Slave_Ctrl->Recv_Data_Byte==0) // start storing data from next byte if current byte is 0
    	  {
    		 UARTx_Slave_Ctrl->Recv_Enable=1;
    		 UARTx_Slave_Ctrl->Recv_Arr_Index=0;
    	  }
    	  else if ( (UARTx_Slave_Ctrl->Recv_Enable==1) && (UARTx_Slave_Ctrl->Recv_Data_Byte!=0) && (UARTx_Slave_Ctrl->Recv_Data_Byte!=1) && (UARTx_Slave_Ctrl->Recv_Arr_Index <BASE64_Arr_Len))
    	  {
    		  BASE64_Input_Arr[UARTx_Slave_Ctrl->Recv_Arr_Index]=UARTx_Slave_Ctrl->Recv_Data_Byte;
    		  UARTx_Slave_Ctrl->Recv_Arr_Index++;
    	  }
    	  else if(UARTx_Slave_Ctrl->Recv_Data_Byte==1)
    	  {
    		  BASE64_Ctrl.Busy_Flag=1;
    		  UARTx_Slave_Ctrl->UART_Busy_Flag=1;

    		  BASE64_Ctrl.Decode_Req_Flag=1;
    		  BASE64_Ctrl.Input_Length=UARTx_Slave_Ctrl->Recv_Arr_Index;

    		  UARTx_Slave_Ctrl->Recv_Enable=0;
    	  }
      }

      LL_USART_ClearFlag_ORE(UARTx_Slave_Ctrl->UARTx);

    }





void UART_Slave_Send_ISR_Program(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl)
{
   if((UARTx_Slave_Ctrl->Send_Enable==1) &&(LL_USART_IsActiveFlag_TC(UARTx_Slave_Ctrl->UARTx)))
    {
	   if(UARTx_Slave_Ctrl->Send_Index==0)
	   {
		   LL_USART_TransmitData8(UARTx_Slave_Ctrl->UARTx,0);
		   while(!LL_USART_IsActiveFlag_TC(UARTx_Slave_Ctrl->UARTx));
	   }
	   if(UARTx_Slave_Ctrl->Send_Index<UARTx_Slave_Ctrl->Send_Msg_Len)
       {
		   LL_USART_TransmitData8(UARTx_Slave_Ctrl->UARTx, BASE64_Output_Arr[UARTx_Slave_Ctrl->Send_Index]);
		   UARTx_Slave_Ctrl->Send_Index= UARTx_Slave_Ctrl->Send_Index+1;
       }
       else
       {
    	   LL_USART_TransmitData8(UARTx_Slave_Ctrl->UARTx, 1);
    	   UARTx_Slave_Ctrl->Send_Enable=0;//now one can populate ned data into transmit register
    	   UARTx_Slave_Ctrl->UART_Busy_Flag=0;
    	   LL_USART_DisableIT_TXE(UARTx_Slave_Ctrl->UARTx);
    	    Delay_1us(RS485_Delay+2);
//    	   DELAY_100us(RS485_Delay +2);
//    	   Delay_Onems(RS485_Delay+2);
    	   UART_RS485_Bus_Ctrl_Set_Rx_Mode((*UARTx_Slave_Ctrl));
    	    Delay_1us(RS485_Delay+2);
//    	   DELAY_100us(RS485_Delay +2);
//    	   Delay_Onems(RS485_Delay+2);
       }
    }
 }

void UART_Slave_ISR_Program(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl)
{
	if(LL_USART_IsActiveFlag_RXNE(UARTx_Slave_Ctrl->UARTx))
	{
		UART_Slave_Receive_ISR_Program(UARTx_Slave_Ctrl);
	}

	if(LL_USART_IsActiveFlag_TXE(UARTx_Slave_Ctrl->UARTx))
	{
		UART_Slave_Send_ISR_Program(UARTx_Slave_Ctrl);
	}
}


void UART_Slave_Cntrs_1ms_ISR_Fn(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl)
{
	if (UARTx_Slave_Ctrl->UART_Busy_Flag ==1)
 	{
		UARTx_Slave_Ctrl->UART_Busy_Flag_Timeout_Cntr++;
		if(UARTx_Slave_Ctrl->UART_Busy_Flag_Timeout_Cntr > UART_Slave_Busy_Flag_Timeout_Cntr_Limit)
		{
			UARTx_Slave_Ctrl->UART_Busy_Flag_Timeout_Cntr=UART_Slave_Busy_Flag_Timeout_Cntr_Limit;
		}
 	}
	else
	{
		UARTx_Slave_Ctrl->UART_Busy_Flag_Timeout_Cntr=0;
	}
}

void UART_Slave_Diagnosis_1ms_ISR_Fn(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl)
{
	if(UARTx_Slave_Ctrl->UART_Busy_Flag_Timeout_Cntr>=UART_Slave_Busy_Flag_Timeout_Cntr_Limit)
	{
		UARTx_Slave_Ctrl->UART_Busy_Flag=0;
		UARTx_Slave_Ctrl->Send_Enable=0;
	}
}

void UART_Slave_Send_Init(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl,uint16_t Send_Arr_Len)  //call after uart_TX_Arr is populated. this will encode to base 64 and send.
{

    BASE64_Ctrl.Input_Length =Send_Arr_Len;
    BASE64_FUN_encode(UARTx_Slave_Ctrl->Tx_Arr,BASE64_Output_Arr);
    UARTx_Slave_Ctrl->Send_Index =0;
    UARTx_Slave_Ctrl->Send_Msg_Len = BASE64_Ctrl.Output_Length ;
    UARTx_Slave_Ctrl->Send_Enable =1;
    UART_RS485_Bus_Ctrl_Set_Tx_Mode((*UARTx_Slave_Ctrl));
//    DELAY_100us(RS485_Delay +2);
//    Delay_Onems(RS485_Delay+2);
     Delay_1us(RS485_Delay+2);
    LL_USART_EnableIT_TXE(UARTx_Slave_Ctrl->UARTx);

}

//**********************************  Call_Back_Fns  ***********************//
/*
#define FW_MAJOR_VERSION 1
#define FW_MINOR_VERSION 0
#define FW_PATCH_VERSION 1
#define NS 1
#define Protocol_Major_Version 1
#define Protocol_Minor_Version 0

void Get_FW_Version(){
	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	if(UART_Slave_Ctrl.Rx_Arr[0] == 9)
	{
		UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	}
	else if(UART_Slave_Ctrl.Rx_Arr[0] == 13)
	{
		UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.MPPT_RS485_Device_ID;
	}
	UART_Slave_Ctrl.Tx_Arr[2] = 1;
	UART_Slave_Ctrl.Tx_Arr[3] = FW_MAJOR_VERSION;
	UART_Slave_Ctrl.Tx_Arr[4] = FW_MINOR_VERSION;
	UART_Slave_Ctrl.Tx_Arr[5] = FW_PATCH_VERSION;
	UART_Slave_Ctrl.Tx_Arr[6] = Protocol_Major_Version;
	UART_Slave_Ctrl.Tx_Arr[7] = Protocol_Minor_Version;
	UART_Slave_Ctrl.Tx_Arr[8] = NS;
	UART_Slave_Ctrl.Tx_Arr[9] = 1;
	UART_Slave_Ctrl.Tx_Arr[10] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 10);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 11);
}


void MPPT_Set_MPPT_On_Off(){
	Settings.MPPT1_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b00000001);
	Settings.MPPT2_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b00000010) >> 1;
	Settings.MPPT3_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b00000100) >> 2;
	Settings.MPPT4_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b00001000) >> 3;
	Settings.MPPT5_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b00010000) >> 4;
	Settings.MPPT6_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b00100000) >> 5;
	Settings.MPPT7_EN = (UART_Slave_Ctrl.Rx_Arr[3] & 0b01000000) >> 6;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.MPPT_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 2;
	UART_Slave_Ctrl.Tx_Arr[3] = 255;
	UART_Slave_Ctrl.Tx_Arr[4] = 3;
	UART_Slave_Ctrl.Tx_Arr[5]  = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 5);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 6);
}


void MPPT_Get_MPPT_On_Off(){
	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.MPPT_RS485_Device_ID;

	UART_Slave_Ctrl.Tx_Arr[2] = 3;
	UART_Slave_Ctrl.Tx_Arr[3] = ((Settings.MPPT7_EN & 0x01) << 6 ) |
												((Settings.MPPT6_EN & 0x01) << 5) |
												((Settings.MPPT5_EN & 0x01) << 4) |
												((Settings.MPPT4_EN & 0x01) << 3) |
												((Settings.MPPT3_EN & 0x01) << 2) |
												((Settings.MPPT2_EN & 0x01) << 1) |
												((Settings.MPPT1_EN & 0x01));
	UART_Slave_Ctrl.Tx_Arr[4] = 0;
	UART_Slave_Ctrl.Tx_Arr[5] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 5);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 6);

}


void MPPT_Get_MPPT_V_and_I_Readings(){

	volatile float Temp_Reading_Float_Value;
	volatile float temp = 0;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.MPPT_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 4;

	Temp_Reading_Float_Value = Float_Readings.MPPT1_V;
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+3, (void *) & Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT2_V;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+7, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT3_V;
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+11, (void *) & Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT4_V;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+15, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT5_V;
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+19, (void *) & Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT6_V;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+23, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT7_V;
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+27, (void *) & Temp_Reading_Float_Value,sizeof(float));

	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+31,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+35,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+39,(void*)&temp,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT1_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+43, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value =Float_Readings.MPPT2_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+47, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT3_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+51, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT4_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+55, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT5_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+59, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT6_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+63, (void*)&Temp_Reading_Float_Value,sizeof(float));

	Temp_Reading_Float_Value = Float_Readings.MPPT7_I;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+67, (void*)&Temp_Reading_Float_Value,sizeof(float));

	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+71,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+75,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+79,(void*)&temp,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[83] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 83);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 84);

}


void MPPT_Get_PV_Temp_Reading(){

	int16_t Temp_Reading = 6;  //TODO: Send actual values

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.MPPT_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 5;

	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+3,(void*)&Temp_Reading,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+5,(void*)&Temp_Reading,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+9,(void*)&Temp_Reading,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+11,(void*)&Temp_Reading,sizeof(int16_t));

	UART_Slave_Ctrl.Tx_Arr[13] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 13);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 14);

}

//
//void MPPT_Set_Orbital_Time_Period_for_Energy_Calculation(){
//
//}
//
//
//void MPPT_Set_Orbital_Time_Period_for_Energy_Calculation(){
//
//}


*/
/* *******************************************************BMS************************************************

void BMS_Get_Batt_V_and_I_Readings(){
	volatile float Temp_Current_Reading;
	volatile float Temp_Voltage_Reading;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 2;

	Temp_Voltage_Reading = Float_Readings.Total_BattV;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr + 3,(void*)&Temp_Voltage_Reading,sizeof(float));

	Temp_Current_Reading = I_ADC_To_Float(Norm_Avg.I_Batt);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr + 7,(void*)&Temp_Current_Reading,sizeof(float));
	Temp_Current_Reading = I_ADC_To_Float(Norm_Avg.I_Batt);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr + 11,(void*)&Temp_Current_Reading,sizeof(float));
	Temp_Current_Reading = 0;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr + 15,(void*)&Temp_Current_Reading,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[19] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 19);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 20);
}


void BMS_Set_Batt_Temp_Sense_Limit(){
	volatile int16_t Temp_Reading;

	Settings.Batt_Heating_Mode = UART_Slave_Ctrl.Rx_Arr[3];

	Settings.Batt1_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b00000001);
	Settings.Batt2_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b00000010);
	Settings.Batt3_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b00000100);
	Settings.Batt4_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b00001000);
	Settings.Batt5_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b00010000);
	Settings.Batt6_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b00100000);
	Settings.Batt7_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b01000000);
	Settings.Batt8_Manual_Heating_Flag = (UART_Slave_Ctrl.Rx_Arr[4] & 0b10000000);

	Settings.Batt9_Manual_Heating_Flag   = (UART_Slave_Ctrl.Rx_Arr[5] & 0b00000001);
	Settings.Batt10_Manual_Heating_Flag  = (UART_Slave_Ctrl.Rx_Arr[5] & 0b00000010);
	Settings.Batt11_Manual_Heating_Flag  = (UART_Slave_Ctrl.Rx_Arr[5] & 0b00000100);
	Settings.Batt12_Manual_Heating_Flag  = (UART_Slave_Ctrl.Rx_Arr[5] & 0b00001000);

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+7,sizeof(int16_t));
	Settings.Batt1_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+9,sizeof(int16_t));
	Settings.Batt1_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+11,sizeof(int16_t));
	Settings.Batt2_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+13,sizeof(int16_t));
	Settings.Batt2_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+15,sizeof(int16_t));
	Settings.Batt3_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+17,sizeof(int16_t));
	Settings.Batt3_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+19,sizeof(int16_t));
	Settings.Batt4_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+21,sizeof(int16_t));
	Settings.Batt4_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+23,sizeof(int16_t));
	Settings.Batt5_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+25,sizeof(int16_t));
	Settings.Batt5_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+27,sizeof(int16_t));
	Settings.Batt6_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+29,sizeof(int16_t));
	Settings.Batt6_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+31,sizeof(int16_t));
	Settings.Batt7_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+33,sizeof(int16_t));
	Settings.Batt7_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+35,sizeof(int16_t));
	Settings.Batt8_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+37,sizeof(int16_t));
	Settings.Batt8_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+39,sizeof(int16_t));
	Settings.Batt9_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+41,sizeof(int16_t));
	Settings.Batt9_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+43,sizeof(int16_t));
	Settings.Batt10_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+45,sizeof(int16_t));
	Settings.Batt10_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+47,sizeof(int16_t));
	Settings.Batt11_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+49,sizeof(int16_t));
	Settings.Batt11_Temp_UL = Temp_Reading;

	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+51,sizeof(int16_t));
	Settings.Batt12_Temp_LL = Temp_Reading;
	memcpy((void*)&Temp_Reading,(void*)UART_Slave_Ctrl.Rx_Arr+53,sizeof(int16_t));
	Settings.Batt12_Temp_UL = Temp_Reading;


	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 3;

	UART_Slave_Ctrl.Tx_Arr[3] = Settings.Batt_Heating_Mode;

	UART_Slave_Ctrl.Tx_Arr[4] = ((Settings.Batt1_Manual_Heating_Flag & 0x01) << 7 ) |
												((Settings.Batt2_Manual_Heating_Flag & 0x01) << 6) |
												((Settings.Batt3_Manual_Heating_Flag & 0x01) << 5) |
												((Settings.Batt4_Manual_Heating_Flag & 0x01) << 4) |
												((Settings.Batt5_Manual_Heating_Flag & 0x01) << 3) |
												((Settings.Batt6_Manual_Heating_Flag & 0x01) << 2) |
												((Settings.Batt7_Manual_Heating_Flag & 0x01) << 1)  |
												((Settings.Batt8_Manual_Heating_Flag & 0x01));

	UART_Slave_Ctrl.Tx_Arr[5] =((Settings.Batt9_Manual_Heating_Flag & 0x01) <<3)  |
												((Settings.Batt10_Manual_Heating_Flag & 0x01) <<2 )|
												((Settings.Batt11_Manual_Heating_Flag & 0x01)<<1)|
												((Settings.Batt12_Manual_Heating_Flag& 0x01));

	UART_Slave_Ctrl.Tx_Arr[6] = 0;

	UART_Slave_Ctrl.Tx_Arr[7] = 1;
	UART_Slave_Ctrl.Tx_Arr[8] = 1;
	UART_Slave_Ctrl.Tx_Arr[9] = 1;
	UART_Slave_Ctrl.Tx_Arr[10] = 1;
	UART_Slave_Ctrl.Tx_Arr[11] = 1;
	UART_Slave_Ctrl.Tx_Arr[12] = 1;
	UART_Slave_Ctrl.Tx_Arr[13] = 1;
	UART_Slave_Ctrl.Tx_Arr[14] = 1;
	UART_Slave_Ctrl.Tx_Arr[15] = 1;
	UART_Slave_Ctrl.Tx_Arr[16] = 1;
	UART_Slave_Ctrl.Tx_Arr[17] = 1;
	UART_Slave_Ctrl.Tx_Arr[18] = 1;
	UART_Slave_Ctrl.Tx_Arr[19] = 1;
	UART_Slave_Ctrl.Tx_Arr[20] = 1;
	UART_Slave_Ctrl.Tx_Arr[21] = 1;
	UART_Slave_Ctrl.Tx_Arr[22] = 1;
	UART_Slave_Ctrl.Tx_Arr[23] = 1;
	UART_Slave_Ctrl.Tx_Arr[24] = 1;
	UART_Slave_Ctrl.Tx_Arr[25] = 1;
	UART_Slave_Ctrl.Tx_Arr[26] = 1;
	UART_Slave_Ctrl.Tx_Arr[27] = 1;
	UART_Slave_Ctrl.Tx_Arr[28] = 1;
	UART_Slave_Ctrl.Tx_Arr[29] = 1;
	UART_Slave_Ctrl.Tx_Arr[30] = 1;

	UART_Slave_Ctrl.Tx_Arr[31] = 0;
	UART_Slave_Ctrl.Tx_Arr[32] = 0;
	UART_Slave_Ctrl.Tx_Arr[33] = 0;
	UART_Slave_Ctrl.Tx_Arr[34] = 0;
	UART_Slave_Ctrl.Tx_Arr[35] = 0;
	UART_Slave_Ctrl.Tx_Arr[36] = 0;
	UART_Slave_Ctrl.Tx_Arr[37] = 0;
	UART_Slave_Ctrl.Tx_Arr[38] = 0;
	UART_Slave_Ctrl.Tx_Arr[39] = 0;
	UART_Slave_Ctrl.Tx_Arr[40] = 0;
	UART_Slave_Ctrl.Tx_Arr[41] = 0;
	UART_Slave_Ctrl.Tx_Arr[42] = 0;
	UART_Slave_Ctrl.Tx_Arr[43] = 0;
	UART_Slave_Ctrl.Tx_Arr[44] = 0;
	UART_Slave_Ctrl.Tx_Arr[45] = 0;
	UART_Slave_Ctrl.Tx_Arr[46] = 0;
	UART_Slave_Ctrl.Tx_Arr[47] = 0;
	UART_Slave_Ctrl.Tx_Arr[48] = 0;
	UART_Slave_Ctrl.Tx_Arr[49] = 0;
	UART_Slave_Ctrl.Tx_Arr[50] = 0;
	UART_Slave_Ctrl.Tx_Arr[51] = 0;
	UART_Slave_Ctrl.Tx_Arr[52] = 0;
	UART_Slave_Ctrl.Tx_Arr[53] = 0;
	UART_Slave_Ctrl.Tx_Arr[54] = 0;
	UART_Slave_Ctrl.Tx_Arr[55] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 55);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 56);

}


void BMS_Get_Batt_Temp_Sense_Limit(){
	volatile int16_t Temp_Reading;
	volatile int16_t Temp = 0;
	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 4;

	UART_Slave_Ctrl.Tx_Arr[3] = Settings.Batt_Heating_Mode;

	UART_Slave_Ctrl.Tx_Arr[4] = ((Settings.Batt1_Manual_Heating_Flag & 0x01) << 7 ) |
												((Settings.Batt2_Manual_Heating_Flag & 0x01) << 6) |
												((Settings.Batt3_Manual_Heating_Flag & 0x01) << 5) |
												((Settings.Batt4_Manual_Heating_Flag & 0x01) << 4) |
												((Settings.Batt5_Manual_Heating_Flag & 0x01) << 3) |
												((Settings.Batt6_Manual_Heating_Flag & 0x01) << 2) |
												((Settings.Batt7_Manual_Heating_Flag & 0x01) << 1)  |
												((Settings.Batt8_Manual_Heating_Flag & 0x01));

	UART_Slave_Ctrl.Tx_Arr[5] =((Settings.Batt9_Manual_Heating_Flag & 0x01) <<3)  |
												((Settings.Batt10_Manual_Heating_Flag & 0x01) <<2 )|
												((Settings.Batt11_Manual_Heating_Flag & 0x01)<<1)|
												((Settings.Batt12_Manual_Heating_Flag& 0x01));

	UART_Slave_Ctrl.Tx_Arr[6] = 0;

	Temp_Reading = Settings.Batt1_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+7,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt1_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+9,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt2_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+11,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt2_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+13,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt3_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+15,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt3_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+17,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt4_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+19,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading =Settings.Batt4_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+21,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt5_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+23,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt5_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+25,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt6_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+27,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt6_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+29,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt7_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+31,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt7_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+33,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt8_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+35,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt8_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+37,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt9_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+39,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt9_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+41,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt10_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+43,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading =Settings.Batt10_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+45,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt11_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+47,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt11_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+49,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt12_Temp_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+51,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Settings.Batt12_Temp_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+53,(void*)&Temp_Reading,sizeof(int16_t));


	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+55,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+57,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+59,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+61,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+63,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+65,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+67,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+69,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+71,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+73,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+75,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+77,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+79,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+81,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+83,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+85,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+87,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+89,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+91,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+93,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+95,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+97,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+99,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+101,(void*)&Temp,sizeof(int16_t));

	UART_Slave_Ctrl.Tx_Arr[103] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 103);
	UART_Slave_Send_Init(&UART_Slave_Ctrl, 104);

}


void BMS_Get_Batt_Temp_Sense_Reading(){
	volatile int16_t Temp_Reading;
	volatile int16_t Temp = 0;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 5;

	Temp_Reading = Float_To_int16_t(DS620_IC_1.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+3,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_2.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+5,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_3.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+7,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_4.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+9,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_5.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+11,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_6.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+13,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_7.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+15,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_8.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+17,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_9.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+19,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_10.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+21,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_11.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+23,(void*)&Temp_Reading,sizeof(int16_t));

	Temp_Reading = Float_To_int16_t(DS620_IC_12.Temperature_Reading);
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+25,(void*)&Temp_Reading,sizeof(int16_t));


	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+27,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+29,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+31,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+33,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+35,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+37,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+39,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+41,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+43,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+45,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+47,(void*)&Temp,sizeof(int16_t));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+49,(void*)&Temp,sizeof(int16_t));

	UART_Slave_Ctrl.Tx_Arr[51] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 51);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 52);
}


void BMS_Set_Batt_I_Limit(){
	__IO float Temp_Limt;

	memcpy((void*)&Temp_Limt,(void*)UART_Slave_Ctrl.Rx_Arr+3,sizeof(float));
	Settings.Batt_Temp_Charging_UL = Temp_Limt;

	memcpy((void*)&Temp_Limt,(void*)UART_Slave_Ctrl.Rx_Arr+7,sizeof(float));
	Settings.Batt_Temp_Discharging_UL = Temp_Limt;

	memcpy((void*)&Temp_Limt,(void*)UART_Slave_Ctrl.Rx_Arr + 11,sizeof(float));
	Settings.Batt_Temp_Charging_LL = Temp_Limt;

	memcpy((void*)&Temp_Limt,(void*)UART_Slave_Ctrl.Rx_Arr+15,sizeof(float));
	Settings.Batt_Temp_Discharging_LL = Temp_Limt;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 6;

	UART_Slave_Ctrl.Tx_Arr[3] = 1;
	UART_Slave_Ctrl.Tx_Arr[4] = 1;
	UART_Slave_Ctrl.Tx_Arr[5] = 1;
	UART_Slave_Ctrl.Tx_Arr[6] = 1;

	UART_Slave_Ctrl.Tx_Arr[7] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 7);
	UART_Slave_Send_Init(&UART_Slave_Ctrl, 8);
}


void BMS_Get_Batt_I_Limits(){
	__IO float Temp_Limt;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 7;

	Temp_Limt = Settings.Batt_Temp_Charging_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+3,(void*)&Temp_Limt,sizeof(float));

	Temp_Limt = Settings.Batt_Temp_Discharging_UL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+7,(void*)&Temp_Limt,sizeof(float));

	Temp_Limt = Settings.Batt_Temp_Discharging_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+11,(void*)&Temp_Limt,sizeof(float));

	Temp_Limt = Settings.Batt_Temp_Discharging_LL;
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+15,(void*)&Temp_Limt,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[19] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 19);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 20);
}


void BMS_Set_RTC_Time(){
	RTC_Struct Set_RTC = {
			.Hours      = UART_Slave_Ctrl.Rx_Arr[3],
			.Minutes   = UART_Slave_Ctrl.Rx_Arr[4],
			.Seconds   = UART_Slave_Ctrl.Rx_Arr[5],
			.Day          = UART_Slave_Ctrl.Rx_Arr[6],
			.Month     = UART_Slave_Ctrl.Rx_Arr[7],
			.Year         = UART_Slave_Ctrl.Rx_Arr[8],
			.WeekDay = UART_Slave_Ctrl.Rx_Arr[9]
	};

	Set_RTC_Time(&hrtc, &Set_RTC);

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 8;
	UART_Slave_Ctrl.Tx_Arr[3] = 1;
	UART_Slave_Ctrl.Tx_Arr[4] = 1;
	UART_Slave_Ctrl.Tx_Arr[5] = 1;
	UART_Slave_Ctrl.Tx_Arr[6] = 1;
	UART_Slave_Ctrl.Tx_Arr[7] = 1;
	UART_Slave_Ctrl.Tx_Arr[8] = 1;
	UART_Slave_Ctrl.Tx_Arr[9] = 1;
	UART_Slave_Ctrl.Tx_Arr[10] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 10);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 11);
}


void BMS_Get_RTC_Time(){
	RTC_Struct Get_RTC;

	Get_RTC_Time(&hrtc, &Get_RTC);

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.BMS_RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 9;

	UART_Slave_Ctrl.Tx_Arr[3] = Get_RTC.Hours;
	UART_Slave_Ctrl.Tx_Arr[4] = Get_RTC.Minutes;
	UART_Slave_Ctrl.Tx_Arr[5] = Get_RTC.Seconds;
	UART_Slave_Ctrl.Tx_Arr[6] = Get_RTC.Day;
	UART_Slave_Ctrl.Tx_Arr[7] = Get_RTC.Month;
	UART_Slave_Ctrl.Tx_Arr[8] = Get_RTC.Year;
	UART_Slave_Ctrl.Tx_Arr[9] = Get_RTC.WeekDay;

	UART_Slave_Ctrl.Tx_Arr[10] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 10);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 11);
}

void Dummy_Fun(){

}


/*

void PDU_Set_CH_Enable_Disable(){

	Settings.CH1_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b00000001);
	Settings.CH2_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b00000010)>>1;
	Settings.CH3_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b00000100)>>2;
	Settings.CH4_3p3v_EN	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b00001000)>>3;
	Settings.CH4_5V_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b00010000)>>4;
	Settings.CH4_BattV_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b00100000)>>5;
	Settings.CH5_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b01000000)>>6;
	Settings.CH6_EN 	= (UART_Slave_Ctrl.Rx_Arr[3] & 0b10000000)>>7;
	Settings.CH7_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b00000001);
	Settings.CH8_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b00000010)>>1;
	Settings.CH9_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b00000100)>>2;
	Settings.CH10_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b00001000)>>3;
	Settings.CH11_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b00010000)>>4;
	Settings.CH12_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b00100000)>>5;
	Settings.CH13_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b01000000)>>6;
	Settings.CH14_EN 	= (UART_Slave_Ctrl.Rx_Arr[4] & 0b10000000)>>7;


	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;

	UART_Slave_Ctrl.Tx_Arr[2] = 2;

	UART_Slave_Ctrl.Tx_Arr[3] = ((Settings.CH6_EN & 0x01) << 7) |
														((Settings.CH5_EN&0x01)<<6) |
														((Settings.CH4_BattV_EN&0x01)<<5)|
														((Settings.CH4_5V_EN&0x01)<<4) |
														((Settings.CH4_3p3v_EN&0x01)<<3) |
														((Settings.CH3_EN&0x01)<<2) |
														((Settings.CH2_EN&0x01)<<1) |
														((Settings.CH1_EN&0x01));

	UART_Slave_Ctrl.Tx_Arr[4] = ((Settings.CH14_EN & 0x01) << 7) |
														((Settings.CH13_EN&0x01)<<6) |
														((Settings.CH12_EN&0x01)<<5)|
														((Settings.CH11_EN&0x01)<<4) |
														((Settings.CH10_EN&0x01)<<3) |
														((Settings.CH9_EN&0x01)<<2) |
														((Settings.CH8_EN&0x01)<<1) |
														((Settings.CH7_EN&0x01));

	UART_Slave_Ctrl.Tx_Arr[5] = 0;
	UART_Slave_Ctrl.Tx_Arr[6] = 0;
	UART_Slave_Ctrl.Tx_Arr[7] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr,7);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 8);

}

void PDU_Get_CH_Enable_Disable(){

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 3;

	UART_Slave_Ctrl.Tx_Arr[3] = (Settings.CH1_EN) |
														(Settings.CH2_EN <<1) |
														(Settings.CH3_EN <<2) |
														(Settings.CH4_3p3v_EN <<3) |
														(Settings.CH4_5V_EN <<4) |
														(Settings.CH4_BattV_EN <<5) |
														(Settings.CH5_EN <<6)  |
														(Settings.CH6_EN <<7);

	UART_Slave_Ctrl.Tx_Arr[4] = (Settings.CH7_EN) |
														(Settings.CH8_EN <<1) |
														(Settings.CH9_EN <<2) |
														(Settings.CH10_EN <<3) |
														(Settings.CH11_EN <<4) |
														(Settings.CH12_EN <<5) |
														(Settings.CH13_EN <<6)  |
														(Settings.CH14_EN <<7);

	UART_Slave_Ctrl.Tx_Arr[5] = 0;
	UART_Slave_Ctrl.Tx_Arr[6] = 0;

	UART_Slave_Ctrl.Tx_Arr[7] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 7);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 8);

}

void PDU_Set_CH_Current_Limits(){
	__IO float I_Limit_Float_Value;

	__IO int16_t I_Limit_Temp_Setting;

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+3,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH1_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH1_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+7,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH2_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH2_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+11,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH3_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH3_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+15,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH4_3p3V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH4_3p3V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+19,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH4_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH4_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+23,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH4_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH4_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+27,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH5_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH5_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+31,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH6_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH6_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+35,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH7_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH7_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+39,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH8_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH8_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+43,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH9_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH9_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+47,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH10_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH10_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+51,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH11_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH11_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+55,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH12_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH12_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+59,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH13_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH13_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+63,sizeof(float) );
	I_Limit_Temp_Setting = (int16_t)CH14_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
	Settings.I_CH14_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
     //TODO : Current limit flags
	UART_Slave_Ctrl.Tx_Arr[2] = 4;
	UART_Slave_Ctrl.Tx_Arr[3] = 1;
	UART_Slave_Ctrl.Tx_Arr[4] = 1;
	UART_Slave_Ctrl.Tx_Arr[5] = 1;
	UART_Slave_Ctrl.Tx_Arr[6] = 1;
	UART_Slave_Ctrl.Tx_Arr[7] = 1;
	UART_Slave_Ctrl.Tx_Arr[8] = 1;
	UART_Slave_Ctrl.Tx_Arr[9] = 1;
	UART_Slave_Ctrl.Tx_Arr[10] = 1;
	UART_Slave_Ctrl.Tx_Arr[11] = 1;
	UART_Slave_Ctrl.Tx_Arr[12] = 1;
	UART_Slave_Ctrl.Tx_Arr[13] = 1;
	UART_Slave_Ctrl.Tx_Arr[14] = 1;
	UART_Slave_Ctrl.Tx_Arr[15] = 1;
	UART_Slave_Ctrl.Tx_Arr[16] = 1;
	UART_Slave_Ctrl.Tx_Arr[17] = 1;
	UART_Slave_Ctrl.Tx_Arr[18] = 1;
	UART_Slave_Ctrl.Tx_Arr[19] = 1;
	UART_Slave_Ctrl.Tx_Arr[20] = 1;
	UART_Slave_Ctrl.Tx_Arr[21] = 1;
	UART_Slave_Ctrl.Tx_Arr[22] = 1;
	UART_Slave_Ctrl.Tx_Arr[23] = 1;
	UART_Slave_Ctrl.Tx_Arr[24] = 1;
	UART_Slave_Ctrl.Tx_Arr[25] = 1;
	UART_Slave_Ctrl.Tx_Arr[26] = 1;
	UART_Slave_Ctrl.Tx_Arr[27] = 1;
	UART_Slave_Ctrl.Tx_Arr[28] = 1;
	UART_Slave_Ctrl.Tx_Arr[29] = 1;
	UART_Slave_Ctrl.Tx_Arr[30] = 1;
	UART_Slave_Ctrl.Tx_Arr[31] = 1;
	UART_Slave_Ctrl.Tx_Arr[32] = 1;
	UART_Slave_Ctrl.Tx_Arr[33] = 1;
	UART_Slave_Ctrl.Tx_Arr[34] = 1;


	UART_Slave_Ctrl.Tx_Arr[35] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 35);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 36);

}

void PDU_Get_CH_Current_Limit(){
	__IO float I_Limit_Flaot_Value = 0;
	__IO uint16_t I_Limit_Temp_Value = 0;
	__IO float temp = 0;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 5;

	I_Limit_Temp_Value = Settings.I_CH1_12V_Limit - CH1_12V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+3, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH2_12V_Limit - CH2_12V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+7, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH3_5V_Limit - CH3_5V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+11, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH4_3p3V_Limit - CH4_3p3V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+15, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH4_5V_Limit - CH4_5V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+19, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH4_BattV_Limit - CH4_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+23, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH5_BattV_Limit - CH5_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+27, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH6_5V_Limit - CH6_5V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+31, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH7_BattV_Limit - CH7_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+35, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH8_12V_Limit - CH8_12V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+39, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH9_12V_Limit - CH9_12V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+43, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH10_BattV_Limit - CH10_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+47, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH11_5V_Limit - CH11_5V_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+51, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH12_BattV_Limit - CH12_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+55, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH13_BattV_Limit - CH13_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+59, (void *)&I_Limit_Flaot_Value,sizeof(float));

	I_Limit_Temp_Value = Settings.I_CH14_BattV_Limit - CH14_BattV_Isense_Calib.Calib_Offset;
	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+63, (void *)&I_Limit_Flaot_Value,sizeof(float));

	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+67,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+71,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+75,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+79,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+83,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+87,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+91,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+95,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+99,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+103,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+107,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+111,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+115,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+119,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+123,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+127,(void*)&temp,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[131] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 131);

	UART_Slave_Send_Init(&UART_Slave_Ctrl,132);
}


void PDU_Get_CH_Current_Readings(){

	__IO float I_Reading_Float_Value;
	__IO float temp =0;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 6;

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH1_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+3, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH2_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+7, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH3_5V);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+11, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH4_3p3V);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+15, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH4_5V);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+19, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH4_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+23, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH5_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+27, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH6_5V);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+31, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH7_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+35, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH8_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+39, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH9_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+43, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH10_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+47, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH11_5V);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+51, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH12_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+55, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH13_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+59, (void *) & I_Reading_Float_Value,sizeof(float));

	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH14_BattV);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+63, (void *) & I_Reading_Float_Value,sizeof(float));

	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+67,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+71,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+75,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+79,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+83,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+87,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+91,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+95,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+99,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+103,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+107,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+111,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+115,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+119,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+123,(void*)&temp,sizeof(float));
	memcpy((void*)UART_Slave_Ctrl.Tx_Arr+127,(void*)&temp,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[131] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 131);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 132);
}


void PDU_Set_EPS_Modes_Parm(){

	__IO float Voltage_Limit_Temp;


	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+3, sizeof(float));
	Settings.Full_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);


	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+7, sizeof(float));
	Settings.Safe_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);

	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+11, sizeof(float));
	Settings.Critical_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 7;
	UART_Slave_Ctrl.Tx_Arr[3] = 1;
	UART_Slave_Ctrl.Tx_Arr[4] = 1;
	UART_Slave_Ctrl.Tx_Arr[5] = 1;

	UART_Slave_Ctrl.Tx_Arr[6] =UART_crcFast(UART_Slave_Ctrl.Tx_Arr,6);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 7);

}

void PDU_Get_EPS_Modes_Parm(){

	__IO float Temp_Limit_Value;

	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 8;

	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Full_Mode_Threshold);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+3, (void * )&Temp_Limit_Value,sizeof(float));

	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Safe_Mode_Threshold);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+7, (void * )&Temp_Limit_Value,sizeof(float));

	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Critical_Mode_Threshold);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+11, (void * )&Temp_Limit_Value,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[15] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 15);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 16);
}


//void Get_OP_CH_Current_Limit_Sett(){
//
//	__IO float I_Limit_Flaot_Value = 0;
//	__IO uint16_t I_Limit_Temp_Value = 0;
//
//	UART_Slave_Ctrl.Tx_Arr[0] = 1;
//	UART_Slave_Ctrl.Tx_Arr[1] = 4;
//
//	I_Limit_Temp_Value = Settings.I_CH1_12V_Limit - CH1_12V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+2, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH2_12V_Limit - CH2_12V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+6, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH3_5V_Limit - CH3_5V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+10, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH4_3p3V_Limit - CH4_3p3V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+14, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH4_5V_Limit - CH4_5V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+18, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH4_BattV_Limit - CH4_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+22, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH5_BattV_Limit - CH5_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+26, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH6_5V_Limit - CH6_5V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+30, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH7_BattV_Limit - CH7_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+34, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH8_12V_Limit - CH8_12V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+38, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH9_12V_Limit - CH9_12V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+42, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH10_BattV_Limit - CH10_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+46, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH11_5V_Limit - CH11_5V_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+50, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH12_BattV_Limit - CH12_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+54, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH13_BattV_Limit - CH13_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+58, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	I_Limit_Temp_Value = Settings.I_CH14_BattV_Limit - CH14_BattV_Isense_Calib.Calib_Offset;
//	I_Limit_Flaot_Value = I_Limit_Setting_ADC_To_Float(I_Limit_Flaot_Value);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+62, (void *)&I_Limit_Flaot_Value,sizeof(float));
//
//	UART_Slave_Ctrl.Tx_Arr[66] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 66);
//
//	UART_Slave_Send_Init(&UART_Slave_Ctrl,67);
//}

//void Set_OP_CH_Current_Limits(){
//
//	__IO float I_Limit_Float_Value;
//
//	__IO int16_t I_Limit_Temp_Setting;
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+2,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH1_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH1_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+6,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH2_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH2_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+10,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH3_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH3_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+14,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH4_3p3V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH4_3p3V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+18,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH4_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH4_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+22,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH4_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH4_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+26,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH5_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH5_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+30,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH6_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH6_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+34,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH7_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH7_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+38,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH8_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH8_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+42,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH9_12V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH9_12V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+46,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH10_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH10_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+50,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH11_5V_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH11_5V_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+54,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH12_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH12_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+58,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH13_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH13_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	memcpy((void *)&I_Limit_Float_Value, (void *)UART_Slave_Ctrl.Rx_Arr+62,sizeof(float) );
//	I_Limit_Temp_Setting = (int16_t)CH14_BattV_Isense_Calib.Calib_Offset + (int16_t)I_Limit_Setting_ADC_To_Float(I_Limit_Float_Value);
//	Settings.I_CH14_BattV_Limit = OP_CH_Current_Limits_Check(I_Limit_Temp_Setting);
//
//	UART_Slave_Ctrl.Tx_Arr[0] = 1;
//	UART_Slave_Ctrl.Tx_Arr[1] = 3;
//     //TODO : Current limit flags
//	UART_Slave_Ctrl.Tx_Arr[2] = 1;
//	UART_Slave_Ctrl.Tx_Arr[3] = 1;
//	UART_Slave_Ctrl.Tx_Arr[4] = 1;
//	UART_Slave_Ctrl.Tx_Arr[5] = 1;
//	UART_Slave_Ctrl.Tx_Arr[6] = 1;
//	UART_Slave_Ctrl.Tx_Arr[7] = 1;
//	UART_Slave_Ctrl.Tx_Arr[8] = 1;
//	UART_Slave_Ctrl.Tx_Arr[9] = 1;
//	UART_Slave_Ctrl.Tx_Arr[10] = 1;
//	UART_Slave_Ctrl.Tx_Arr[11] = 1;
//	UART_Slave_Ctrl.Tx_Arr[12] = 1;
//	UART_Slave_Ctrl.Tx_Arr[13] = 1;
//	UART_Slave_Ctrl.Tx_Arr[14] = 1;
//	UART_Slave_Ctrl.Tx_Arr[15] = 1;
//	UART_Slave_Ctrl.Tx_Arr[16] = 1;
//	UART_Slave_Ctrl.Tx_Arr[17] = 1;
//
//
//	UART_Slave_Ctrl.Tx_Arr[18] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 18);
//
//	UART_Slave_Send_Init(&UART_Slave_Ctrl, 19);
//
//}

void PDU_Get_EPS_Alert_Flags(){
	UART_Slave_Ctrl.Tx_Arr[0] = UART_Slave_Ctrl.Rx_Arr[1];
	UART_Slave_Ctrl.Tx_Arr[1] = UART_Slave_Ctrl.RS485_Device_ID;
	UART_Slave_Ctrl.Tx_Arr[2] = 15;

	UART_Slave_Ctrl.Tx_Arr[3] = (OP_Ctrl_Var.EPS_Mode);

	UART_Slave_Ctrl.Tx_Arr[4] = ((Flags.CH1_12V_Over_I_Flag ) |
											               (Flags.CH2_12V_Over_I_Flag <<1) |
														   (Flags.CH3_5V_Over_I_Flag <<2) |
														   (Flags.CH4_3p3V_Over_I_Flag << 3) |
														   (Flags.CH4_5V_Over_I_Flag << 4) |
														   (Flags.CH4_12V_Over_I_Flag << 5) |
														   (Flags.CH5_BattV_Over_I_Flag << 6) |
														   (Flags.CH6_5V_Over_I_Flag << 7));

	UART_Slave_Ctrl.Tx_Arr[5] = ((Flags.CH7_12V_Over_I_Flag ) |
											               (Flags.CH8_12V_Over_I_Flag <<1) |
														   (Flags.CH9_12V_Over_I_Flag <<2) |
														   (Flags.CH10_12V_Over_I_Flag << 3) |
														   (Flags.CH11_5V_Over_I_Flag << 4) |
														   (Flags.CH12_BattV_Over_I_Flag << 5) |
														   (Flags.CH13_BattV_Over_I_Flag << 6) |
														   (Flags.CH14_BattV_Over_I_Flag << 7));
	UART_Slave_Ctrl.Tx_Arr[6] = 0;
	UART_Slave_Ctrl.Tx_Arr[7] = 0;

	UART_Slave_Ctrl.Tx_Arr[5] = OP_Ctrl_Var.OBC_Interrupt_Flag;

	UART_Slave_Ctrl.Tx_Arr[6] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 6);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 7);

}

//void Get_EPS_Modes_Parm(){  //TODO: set each mode UL & LL
//
//	__IO float Temp_Limit_Value;
//
//	UART_Slave_Ctrl.Tx_Arr[0] = 1;
//	UART_Slave_Ctrl.Tx_Arr[1] = 8;
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Full_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+2, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Full_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+6, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Safe_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+10, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Safe_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+14, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Critical_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+18, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Critical_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+22, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Critical_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+26, (void * )&Temp_Limit_Value,sizeof(float));
//
//	Temp_Limit_Value = I_Limit_Setting_ADC_To_Float(Settings.Critical_Mode_Threshold);
//	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+30, (void * )&Temp_Limit_Value,sizeof(float));
//
//	UART_Slave_Ctrl.Tx_Arr[34] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 34);
//
//	UART_Slave_Send_Init(&UART_Slave_Ctrl, 35);
////	I_Reading_Float_Value = I_ADC_To_Float(Norm_Avg.I_CH1_BattV);
////	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+2, (void *) & I_Reading_Float_Value,sizeof(float));
//
//
//
//}

void Get_Conv_Voltage_Readings(){ //TODO: Voltage readings are not accurate
	__IO  float Temp_Voltage_Value ;

	UART_Slave_Ctrl.Tx_Arr[0] = 1;
	UART_Slave_Ctrl.Tx_Arr[1] = 10;

	Temp_Voltage_Value = I_Limit_Setting_ADC_To_Float(Norm_Avg.V_Batt);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+2,(void *)&Temp_Voltage_Value,sizeof(float));

	Temp_Voltage_Value = I_Limit_Setting_ADC_To_Float(Norm_Avg.V_Batt);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+6,(void *)&Temp_Voltage_Value,sizeof(float));

	Temp_Voltage_Value = I_Limit_Setting_ADC_To_Float(Norm_Avg.V_Batt);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+10,(void *)&Temp_Voltage_Value,sizeof(float));

	Temp_Voltage_Value = I_Limit_Setting_ADC_To_Float(Norm_Avg.V_Batt);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+14,(void *)&Temp_Voltage_Value,sizeof(float));

	Temp_Voltage_Value = I_Limit_Setting_ADC_To_Float(Norm_Avg.V_Batt);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+18,(void *)&Temp_Voltage_Value,sizeof(float));

	Temp_Voltage_Value = I_Limit_Setting_ADC_To_Float(Norm_Avg.V_Batt);
	memcpy((void *)UART_Slave_Ctrl.Tx_Arr+22,(void *)&Temp_Voltage_Value,sizeof(float));

	UART_Slave_Ctrl.Tx_Arr[26] = UART_crcFast(UART_Slave_Ctrl.Tx_Arr, 26);

	UART_Slave_Send_Init(&UART_Slave_Ctrl, 27);
}

//void Set_EPS_Modes_Parm(){
//
//	__IO float Voltage_Limit_Temp;
//
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+2, sizeof(float));
//	Settings.Full_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+6, sizeof(float));
//	Settings.Full_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+10, sizeof(float));
//	Settings.Safe_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+14, sizeof(float));
//	Settings.Safe_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+18, sizeof(float));
//	Settings.Critical_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+22, sizeof(float));
//	Settings.Critical_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+26, sizeof(float));
//	Settings.Critical_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	memcpy( (void*) &Voltage_Limit_Temp, (void*) UART_Slave_Ctrl.Rx_Arr+30, sizeof(float));
//	Settings.Critical_Mode_Threshold = I_Limit_Setting_ADC_To_Float(Voltage_Limit_Temp);
//
//	UART_Slave_Ctrl.Tx_Arr[0] = 1;
//	UART_Slave_Ctrl.Tx_Arr[1]  = 7;
//	UART_Slave_Ctrl.Tx_Arr[2] = 1;
//	UART_Slave_Ctrl.Tx_Arr[3] = 1;
//	UART_Slave_Ctrl.Tx_Arr[4] = 1;
//	UART_Slave_Ctrl.Tx_Arr[5] = 1;
//	UART_Slave_Ctrl.Tx_Arr[6] = 1;
//	UART_Slave_Ctrl.Tx_Arr[7] = 1;
//	UART_Slave_Ctrl.Tx_Arr[8] = 1;
//	UART_Slave_Ctrl.Tx_Arr[9] = 1;
//
//	UART_Slave_Ctrl.Tx_Arr[10] =UART_crcFast(UART_Slave_Ctrl.Tx_Arr,10);
//
//	UART_Slave_Send_Init(&UART_Slave_Ctrl, 11);
//
//}

void Dummy_Fun(){


}
*/
