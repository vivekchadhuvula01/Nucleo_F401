/*
 * UART_Slave_Functions.h
 *
 *  Created on: Jul 4, 2025
 *      Author: Admin
 */

#ifndef SRC_UART_SLAVE_LIB_UART_SLAVE_FUNCTIONS_H_
#define SRC_UART_SLAVE_LIB_UART_SLAVE_FUNCTIONS_H_

#include "usart.h"
#include "UART_Slave_Variables.h"


void UART2_Slave_Init(void);

void UART_Slave_While_Loop_Fn(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl);

unsigned char UART_crcFast(volatile unsigned char message[],uint32_t nbyte);

void UART_Slave_Receive_ISR_Program(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl);

void UART_Slave_Send_ISR_Program(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl); ///put this code in timer interrupt which is called every 200uS or so

void UART_Slave_ISR_Program(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl);

void UART_Slave_Cntrs_1ms_ISR_Fn(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl);

void UART_Slave_Diagnosis_1ms_ISR_Fn(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl);

void UART_Slave_Send_Init(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl,uint16_t Send_Arr_Len);

void Recv_UART_Fun(struct UART_Ctrl_Struct *UARTx_Slave_Ctrl);

void Dummy_Fun();

void Get_FW_Version();                                               //0

// *********************************MPPT********************************************//

void MPPT_Set_MPPT_On_Off();   //1

void MPPT_Get_MPPT_On_Off();   //2

void MPPT_Get_MPPT_V_and_I_Readings();    //3

void MPPT_Get_PV_Temp_Reading();     //4

void MPPT_Set_Orbital_Time_Period_for_Energy_Calculation();  //5

void MPPT_Get_Energy_Data();    //6


// *********************************BMS********************************************//

void BMS_Get_Batt_V_and_I_Readings();  //1

void BMS_Set_Batt_Temp_Sense_Limit();       //2
//
void BMS_Get_Batt_Temp_Sense_Limit();           //3
//
void BMS_Get_Batt_Temp_Sense_Reading();           //4
//
void BMS_Set_Batt_I_Limit();               //5
//
void BMS_Get_Batt_I_Limits();              //6

void BMS_Set_RTC_Time();    //7

void BMS_Get_RTC_Time();    //8

void BMS_Flash_Var_Save_Reset();    //9

void BMS_Get_Flash_Var();   //10

void BMS_Set_Orbital_Time_Period();   //11

void BMS_Get_Energy_Data();      //12

#endif /* SRC_UART_SLAVE_LIB_UART_SLAVE_FUNCTIONS_H_ */
