/*
 * UART_Slave_Variables.c
 *
 *  Created on: Jul 4, 2025
 *      Author: Admin
 */
#include "main.h"

#include "usart.h"
#include "UART_Slave_Variables.h"
#include "UART_Slave_Functions.h"

//#include "Flash_Functions.h"

#include "BASE64_VAR.h"

struct UART_Ctrl_Struct UART_Slave_Ctrl;


const struct UART_Msg_Struct MPPT_UART_Msg[10] =
{
		{//0
						.Send_Array_Length = 8,
						.Recv_Array_Length = 3,
						.Callback_Fnc = &Dummy_Fun
		},
		{//1
				.Send_Array_Length = 11,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &Get_FW_Version
		},
		{//2
				.Send_Array_Length =6,
				.Recv_Array_Length = 6,
				.Callback_Fnc = &MPPT_Set_MPPT_On_Off
		},
		{//3
				.Send_Array_Length =6,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &MPPT_Get_MPPT_On_Off
			},
			{//4
				.Send_Array_Length =84,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &MPPT_Get_MPPT_V_and_I_Readings
			},
			{//5
				.Send_Array_Length =14,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &MPPT_Get_PV_Temp_Reading
			},
			{//6
				.Send_Array_Length =132,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &Dummy_Fun
		     },
			{//7
				.Send_Array_Length =7,
				.Recv_Array_Length = 16,
				.Callback_Fnc = &Dummy_Fun
			  },
			{//8
				.Send_Array_Length =16,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &Dummy_Fun
			 },
			{//9
				.Send_Array_Length =5,
				.Recv_Array_Length = 3,
				.Callback_Fnc = &Dummy_Fun
			},

};


const struct UART_Msg_Struct BMS_UART_Msg[20] =
{
		{//0
						.Send_Array_Length = 8,
						.Recv_Array_Length = 3,
						.Callback_Fnc = &Dummy_Fun
		},
		{//1
				.Send_Array_Length = 11,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &Get_FW_Version
		},
		{//2
				.Send_Array_Length =20,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &BMS_Get_Batt_V_and_I_Readings
		},
		{//3
				.Send_Array_Length = 56,
				.Recv_Array_Length = 104,
				.Callback_Fnc = &BMS_Set_Batt_Temp_Sense_Limit
			},
			{//4
				.Send_Array_Length =104,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &BMS_Get_Batt_Temp_Sense_Limit
			},
			{//5
				.Send_Array_Length =52,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &BMS_Get_Batt_Temp_Sense_Reading
			},
			{//6
				.Send_Array_Length =8,
				.Recv_Array_Length = 20,
				.Callback_Fnc = &BMS_Set_Batt_I_Limit
		     },
			{//7
				.Send_Array_Length = 20,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &BMS_Get_Batt_I_Limits
			  },
			{//8
				.Send_Array_Length =11,
				.Recv_Array_Length = 11,
				.Callback_Fnc = &BMS_Set_RTC_Time
			 },
			{//9
				.Send_Array_Length =11,
				.Recv_Array_Length = 4,
				.Callback_Fnc = &BMS_Get_RTC_Time
			},
			{//10
				.Send_Array_Length =27,
				.Recv_Array_Length = 3,
				.Callback_Fnc = &Dummy_Fun
			  },
			  {//11
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//12
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//13
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//14
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//15
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//16
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//17
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  },
			  {//18
			  						.Send_Array_Length = 8,
			  						.Recv_Array_Length = 3,
			  						.Callback_Fnc = &Dummy_Fun
			  }
};

const uint8_t UART_crcTable[256] = {0, 7, 14, 9, 28, 27, 18, 21, 56, 63, 54, 49, 36, 35, 42, 45, 112, 119, 126, 121,
									108, 107, 98, 101, 72, 79, 70, 65, 84, 83, 90, 93, 224, 231, 238, 233, 252, 251,
									242, 245, 216, 223, 214, 209, 196, 195, 202, 205, 144, 151, 158, 153, 140, 139,
									130, 133, 168, 175, 166, 161, 180, 179, 186, 189, 199, 192, 201, 206, 219, 220,
									213, 210, 255, 248, 241, 246, 227, 228, 237, 234, 183, 176, 185, 190, 171, 172, 165,
									162, 143, 136, 129, 134, 147, 148, 157, 154, 39, 32, 41, 46, 59, 60, 53, 50, 31, 24, 17, 22,
									3, 4, 13, 10, 87, 80, 89, 94, 75, 76, 69, 66, 111, 104, 97, 102, 115, 116, 125, 122, 137, 142,
									135, 128, 149, 146, 155, 156, 177, 182, 191, 184, 173, 170, 163, 164, 249, 254, 247, 240,
									229, 226, 235, 236, 193, 198, 207, 200, 221, 218, 211, 212, 105, 110, 103, 96, 117, 114, 123, 124, 81, 86,
									95, 88, 77, 74, 67, 68, 25, 30, 23, 16, 5, 2, 11, 12, 33, 38, 47, 40, 61, 58, 51, 52, 78, 73, 64, 71, 82, 85, 92,
									91, 118, 113, 120, 127, 106, 109, 100, 99, 62, 57, 48, 55, 34, 37, 44, 43, 6, 1, 8, 15, 26, 29, 20, 19, 174,
									169, 160, 167, 178, 181, 188, 187, 150, 145, 152, 159, 138, 141, 132, 131, 222, 217, 208, 215, 194, 197,
									204, 203, 230, 225, 232, 239, 250, 253, 244, 243};
