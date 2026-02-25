#include "main.h"

#include "delay.h"

struct Delay_Struct Delay;

__IO uint16_t TimingDelay = 0;
//
//void Delay(uint32_t nTime)
//{
//  TimingDelay = nTime;
//  while (TimingDelay != 0);
//}
//
//void TimingDelay_Decrement(void)
//{
//  if (TimingDelay != 0x00)
//  {
//    TimingDelay--;
//  }
//}

void DELAY_us(uint16_t var_delaySecCount_u16)
 {
	int i=var_delaySecCount_u16*170;

	while(i--)
	{
	}

 }

void DELAY_100us(uint16_t var_delaySecCount_u16)
 {
	Delay.Delay_Cntr = var_delaySecCount_u16;

	while(Delay.Delay_Cntr)
	{
	}
 }

void DELAY_1ms_ISR_Cntr()
{
	if(Delay.Delay_Cntr!=0)
	{
		Delay.Delay_Cntr--;
	}
}

void Delay_Onems(uint16_t delay_ms){
	for(uint32_t i = 0; i<delay_ms;i++){
		for (__IO uint32_t j=0;j<5000;j++){
		}
	}
}

void Delay_1us(uint32_t ms)
{
    TimingDelay = ms;
    while (TimingDelay != 0);
}

void TimingDelay_Decrement(void)
{
    if (TimingDelay > 0)
        TimingDelay--;
}


