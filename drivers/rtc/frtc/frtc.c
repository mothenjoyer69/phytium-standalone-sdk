/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-05 11:20:51
 * @LastEditTime: 2021-11-05 14:30:13
 * @Description:  This files is for rtc ctrl function implementation
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong   2021/11/5   init
 */
#include <generic_timer.h>
#include <time.h>
#include "ft_types.h"
#include "ft_assert.h"
#include "frtc.h"
#include "frtc_hw.h"
#include "fsleep.h"

/* 月份天数表 */
static u8 FRTC_DAYS_OF_MONTH[12] =
    {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

/**
 * @name: FRtcCheckDate
 * @msg: check if the date year, month and day is valid
 * @return {u32} whether the date is valid
 * @param  {FRtcDate} *date, pointer to a FRtcDate structure that contains year, month and day
 */
static u32 FRtcCheckDate(FRtcDate *date)
{               
    FT_ASSERTNONVOID(date != NULL); 
    u8 w_year = date->year;
    u8 w_month = date->month;
    u8 w_date = date->mday;

    /* 闰年2月+1天 */
    if (w_month==2)                                                            
        (((w_year%4==0)&&(w_year%100!=0))||(w_year%400==0))?FRTC_DAYS_OF_MONTH[1]+=1:FRTC_DAYS_OF_MONTH[1];
 
    /* 判断月份日期是否合法 */
    if ((w_month>12) ||(w_month<1) || (w_date>FRTC_DAYS_OF_MONTH[w_month-1]) || (w_date<1))           
        return FRTC_ERR_DATE_INVALID;
 
    return FRTC_SUCCESS;
}

/**
 * @name: FRtcCheckTime
 * @msg: check if the time hour, minute and second is valid
 * @return {u32} whether the time is valid
 * @param  {FRtcTime} *time, pointer to a FRtcTime structure that contains hour, minute and second
 */
static u32 FRtcCheckTime(FRtcTime *time)
{      
    FT_ASSERTNONVOID(time != NULL);           
    u8 w_hour = time->hour;
    u8 w_minute = time->minute;
    u8 w_second = time->second;

    /* 判断时分秒是否合法 */
    if ( (w_hour>23) || (w_minute>59) || (w_second>59) )    
    {       
        return FRTC_ERR_TIME_INVALID;
    }
    return FRTC_SUCCESS;
}

/**
 * @name: FRtcSetTime
 * @msg: Set current time in FRtcDate and FRtcTime
 * @return {u32} whether the time setting is successful
 * @param {FRtcCtrl} *pctrl, pointer to a FRtcCtrl structure that contains
  *                the configuration information for the specified rtc module.
 * @param {FRtcDate} *date, pointer to a FRtcDate structure that contains year, month and day
 * @param {FRtcTime} *time, pointer to a FRtcTime structure that contains hour, minute and second
 */
u32 FRtcSetTime(FRtcCtrl *pctrl, FRtcDate *date, FRtcTime *time)
{
    FT_ASSERTNONVOID(pctrl != NULL);
    FT_ASSERTNONVOID(date != NULL); 
    FT_ASSERTNONVOID(time != NULL);
    uintptr base_addr = pctrl->config.control_base_addr; 
	struct tm tm;
	time_t t;
    u32 ret = 0;
    
    ret = FRtcCheckTime(time);
    if (ret != FRTC_SUCCESS)
    {
        return ret;
    }

    ret = FRtcCheckDate(date);
    if (ret != FRTC_SUCCESS)
    {
        return ret;
    }

    tm.tm_sec = time->second;
    tm.tm_min = time->minute;
    tm.tm_hour = time->hour;
    /* 	tm->tm_wday  */
    tm.tm_mday = date->mday;
    tm.tm_mon  = (date->month-1);
    tm.tm_year = (date->year-1900);
	
	t = mktime(&tm);

    FRTC_WRITE_AES_SEL(base_addr, FRTC_AES_SEL_COUNTER);

    /* write low 32 bit first */
    FRTC_WRITE_CLR_LOW(base_addr, 0);

    /* write low 32 bit next */
    FRTC_WRITE_CLR(base_addr, t);

	return FT_SUCCESS;

}

/**
 * @name: FRtcReadTime
 * @msg: Get current time in time_t
 * @return {u32} current time, in time_t
 * @param {FRtcCtrl} *pctrl, pointer to a FRtcCtrl structure that contains
  *                the configuration information for the specified rtc module.
 */
time_t FRtcReadTime(FRtcCtrl *pctrl)
{
    FT_ASSERTNONVOID(pctrl != NULL); 
    time_t sec = 0;
    u32 msec = 0;
    u32 tick = 0;

    uintptr base_addr = pctrl->config.control_base_addr; 

    /* tick = 1/32.768k = 0.03ms = 30us, delay more than 4 ticks */
    fsleep_microsec(FRTC_COUNTER_DELAY);

    /* write AES_SEL register, to read CCVR and CDR register */
    FRTC_WRITE_AES_SEL(base_addr, FRTC_AES_SEL_COUNTER);

    /* tick = 1/32.768k = 0.03ms = 30us, delay more than 4 ticks */
    fsleep_microsec(FRTC_COUNTER_DELAY);

    /* read high 32 bit first */
    sec = FRTC_READ_CCVR(base_addr);

    /* read low 32 bit next, The lower 15 bits are valid */
    tick = (FRTC_READ_CDR_LOW(base_addr) & FRTC_COUNTER_LB_MASK);

    /* convert 15 bits tick to milliseconds, count by 32.768k */
    msec = ((tick * 1000) >> FRTC_COUNTER_HB_OFFSET);

    return sec;
}
