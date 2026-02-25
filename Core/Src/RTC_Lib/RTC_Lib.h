/*
 * RTC_Lib.h
 *
 *  Created on: Feb 16, 2026
 *      Author: Admin
 */

#ifndef SRC_RTC_LIB_RTC_LIB_H_
#define SRC_RTC_LIB_RTC_LIB_H_

#include "main.h"

typedef struct {
	volatile uint32_t TimeFormat;
	volatile uint8_t Hours;
	volatile uint8_t Minutes;
	volatile uint8_t Seconds;

	volatile uint8_t WeekDay;
	volatile uint8_t Month;
	volatile uint8_t Day;
	volatile uint8_t Year;

}RTC_Struct;





void Set_RTC_Time(RTC_HandleTypeDef *hrtc, RTC_Struct *Set_RTCx);

void Get_RTC_Time(RTC_HandleTypeDef *hrtc, RTC_Struct *Get_RTCx);

#endif /* SRC_RTC_LIB_RTC_LIB_H_ */
