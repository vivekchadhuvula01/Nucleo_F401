/*
 * RTC_Lib.c
 *
 *  Created on: Feb 16, 2026
 *      Author: Admin
 */

#include "RTC_Lib.h"



void Set_RTC_Time(RTC_HandleTypeDef *hrtc, RTC_Struct *Set_RTCx)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    /* Time in BCD format (HAL handles conversion internally when using RTC_FORMAT_BCD) */
    sTime.Hours = RTC_ByteToBcd2(Set_RTCx->Hours);
    sTime.Minutes = RTC_ByteToBcd2(Set_RTCx->Minutes);
    sTime.Seconds = RTC_ByteToBcd2(Set_RTCx->Seconds);
    sTime.TimeFormat = RTC_HOURFORMAT_24;  /* Ignored for set, but explicit */
    sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime.StoreOperation = RTC_STOREOPERATION_RESET;

    /* Date in BCD format */
    sDate.WeekDay = Set_RTCx->WeekDay;
    sDate.Month = RTC_ByteToBcd2(Set_RTCx->Month);
    sDate.Date = RTC_ByteToBcd2(Set_RTCx->Day);
    sDate.Year = RTC_ByteToBcd2(Set_RTCx->Year);

    if (HAL_RTC_SetTime(hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_RTC_SetDate(hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK) {
        Error_Handler();
    }
}




void Get_RTC_Time(RTC_HandleTypeDef *hrtc, RTC_Struct *Get_RTCx)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    /* CRITICAL: GetTime FIRST to unlock shadow registers, THEN GetDate */
    if (HAL_RTC_GetTime(hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_RTC_GetDate(hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK) {
        Error_Handler();
    }

    /* Convert BCD → Binary */
    Get_RTCx->Hours = RTC_Bcd2ToByte(sTime.Hours);
    Get_RTCx->Minutes = RTC_Bcd2ToByte(sTime.Minutes);
    Get_RTCx->Seconds = RTC_Bcd2ToByte(sTime.Seconds);
    Get_RTCx->Day = RTC_Bcd2ToByte(sDate.Date);
    Get_RTCx->Month = RTC_Bcd2ToByte(sDate.Month);
    Get_RTCx->Year = RTC_Bcd2ToByte(sDate.Year);
    Get_RTCx->WeekDay = sDate.WeekDay;
    Get_RTCx->TimeFormat = 0;  /* 24h */
}


//void Set_RTC_Time(RTC_Struct *Set_RTCx)
//{
//    /* Enable backup access */
//    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);
//    LL_PWR_EnableBkUpAccess();
//
//    /* Disable write protection */
//    LL_RTC_DisableWriteProtection(RTC);
//
//    /* Enter Init mode */
//    LL_RTC_EnableInitMode(RTC);
//    while (!LL_RTC_IsActiveFlag_INIT(RTC));
//
//    /* Force 24-hour format always */
//    LL_RTC_SetHourFormat(RTC, LL_RTC_HOURFORMAT_24HOUR);
//
//    /* -------- Write Time (BCD) -------- */
//    LL_RTC_TIME_SetFormat(RTC, LL_RTC_TIME_FORMAT_AM_OR_24);
//    LL_RTC_TIME_SetHour  (RTC, __LL_RTC_CONVERT_BIN2BCD(Set_RTCx->Hours));
//    LL_RTC_TIME_SetMinute(RTC, __LL_RTC_CONVERT_BIN2BCD(Set_RTCx->Minutes));
//    LL_RTC_TIME_SetSecond(RTC, __LL_RTC_CONVERT_BIN2BCD(Set_RTCx->Seconds));
//
//    /* -------- Write Date (BCD) -------- */
//    LL_RTC_DATE_SetWeekDay(RTC, Set_RTCx->WeekDay);
//    LL_RTC_DATE_SetMonth  (RTC, __LL_RTC_CONVERT_BIN2BCD(Set_RTCx->Month));
//    LL_RTC_DATE_SetDay    (RTC, __LL_RTC_CONVERT_BIN2BCD(Set_RTCx->Day));
//    LL_RTC_DATE_SetYear   (RTC, __LL_RTC_CONVERT_BIN2BCD(Set_RTCx->Year));
//
//    /* Exit init mode */
//    LL_RTC_DisableInitMode(RTC);
//
//    /* Re-enable write protection */
//    LL_RTC_EnableWriteProtection(RTC);
//
//    /* Sync shadow registers */
//    LL_RTC_ClearFlag_RS(RTC);
//    while (!LL_RTC_IsActiveFlag_RS(RTC));
//}
//
//
//void Get_RTC_Time(RTC_Struct *Get_RTCx)
//{
//    /* Enable backup access */
//    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);
//    LL_PWR_EnableBkUpAccess();
//
//
//    // Make sure we are NOT in init mode (else reads are undefined)
//    if (LL_RTC_IsActiveFlag_INIT(RTC)) {
//        LL_RTC_DisableInitMode(RTC);
//    }
//
//    // Ensure we use shadow registers (not bypass)
//    LL_RTC_DisableShadowRegBypass(RTC);
//
//    /* Disable write protection */
//    LL_RTC_DisableWriteProtection(RTC);
//
//    /* Sync shadow registers */
//    LL_RTC_ClearFlag_RS(RTC);
//    while (!LL_RTC_IsActiveFlag_RS(RTC));
//
//    /* -------- Read Time (BCD) -------- */
//    uint32_t hour_bcd = LL_RTC_TIME_GetHour(RTC);
//    uint32_t min_bcd  = LL_RTC_TIME_GetMinute(RTC);
//    uint32_t sec_bcd  = LL_RTC_TIME_GetSecond(RTC);
//
//    /* -------- Read Date (BCD) -------- */
//    uint32_t day_bcd   = LL_RTC_DATE_GetDay(RTC);
//    uint32_t month_bcd = LL_RTC_DATE_GetMonth(RTC);
//    uint32_t year_bcd  = LL_RTC_DATE_GetYear(RTC);
//    uint32_t wday      = LL_RTC_DATE_GetWeekDay(RTC);
//
//    /* Re-enable write protection */
//    LL_RTC_EnableWriteProtection(RTC);
//
//    /* -------- Convert BCD → BIN -------- */
//    Get_RTCx->Hours   = __LL_RTC_CONVERT_BCD2BIN(hour_bcd);
//    Get_RTCx->Minutes = __LL_RTC_CONVERT_BCD2BIN(min_bcd);
//    Get_RTCx->Seconds = __LL_RTC_CONVERT_BCD2BIN(sec_bcd);
//
//    Get_RTCx->Day     = __LL_RTC_CONVERT_BCD2BIN(day_bcd);
//    Get_RTCx->Month   = __LL_RTC_CONVERT_BCD2BIN(month_bcd);
//    Get_RTCx->Year    = __LL_RTC_CONVERT_BCD2BIN(year_bcd);
//    Get_RTCx->WeekDay = (uint8_t) wday;
//
//    /* Always return 24h mode */
//    Get_RTCx->TimeFormat = 0;
//}

