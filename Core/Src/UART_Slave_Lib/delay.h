/*
 * delay.h
 *
 *  Created on: Jul 4, 2025
 *      Author: Admin
 */

#ifndef SRC_UART_SLAVE_LIB_DELAY_H_
#define SRC_UART_SLAVE_LIB_DELAY_H_

//__IO uint16_t TimingDelay;
void DELAY_us(uint16_t var_delaySecCount_u16);
void DELAY_100us(uint16_t var_delaySecCount_u16);
void DELAY_1ms_ISR_Cntr();
void Delay_Onems(uint16_t  delay_ms);
void TimingDelay_Decrement(void);
//void Delay(uint32_t nTime);
void Delay_1us(uint32_t ms);


struct Delay_Struct
{
	volatile uint32_t Delay_Cntr;
};

extern struct Delay_Struct Delay;


#endif /* SRC_UART_SLAVE_LIB_DELAY_H_ */
