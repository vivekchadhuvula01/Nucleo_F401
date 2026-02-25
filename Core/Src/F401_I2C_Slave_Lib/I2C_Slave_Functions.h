/*
 * I2C_Slave_Functions.h
 *
 *  Created on: Feb 24, 2026
 *      Author: Admin
 */

#ifndef SRC_F401_I2C_SLAVE_LIB_I2C_SLAVE_FUNCTIONS_H_
#define SRC_F401_I2C_SLAVE_LIB_I2C_SLAVE_FUNCTIONS_H_

#include "I2C_Slave_Variables.h"

void I2C_Slave_Init(void);

void I2C_Slave_While_Loop_Fn(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl);

unsigned char I2C_crcFast(volatile unsigned char message[],uint32_t nbyte);

void I2C_Slave_Receive_ISR_Program(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl);

void I2C_Slave_Send_ISR_Program(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl); ///put this code in timer interrupt which is called every 200uS or so

void I2C_Slave_ISR_Program(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl);

void I2C_Slave_Cntrs_1ms_ISR_Fn(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl);

void I2C_Slave_Diagnosis_1ms_ISR_Fn(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl);

void I2C_Slave_Send_Init(struct I2C_Ctrl_Struct *I2Cx_Slave_Ctrl,uint16_t Send_Arr_Len);


//*********************************************************************************************************************************************************************************************************//

void Get_FW_Version(void);

void Dummy_Func(void);

#endif /* SRC_F401_I2C_SLAVE_LIB_I2C_SLAVE_FUNCTIONS_H_ */
