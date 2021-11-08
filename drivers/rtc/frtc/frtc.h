/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-05 10:27:00
 * @LastEditTime: 2021-11-05 18:23:43
 * @Description:  This files is for i2c ctrl function definition
 * 
 * @Modify History: 
 *  Ver   Who         Date         Changes
 * ----- ------      --------    --------------------------------------
 * 1.0   Wangxiaodong 2021/8/26   init
 */
#ifndef BSP_DRIVERS_FRTC_H
#define BSP_DRIVERS_FRTC_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_debug.h"
#include "ft_error_code.h"

typedef struct
{
    uintptr control_base_addr;/* rtc控制寄存器基地址 */
    const char *instance_name;/* instance name */
}FRtcConfig;/* rtc配置 */

typedef struct
{
    FRtcConfig config;/* rtc配置 */
    u32 is_ready;/* rtc初始化完成标志 */
}FRtcCtrl;


/**
  * @brief  RTC Time structure definition
  */
typedef struct
{
  u8 hour;      /*Specifies the RTC Time Hour.
                This parameter must be a number between Min_Data = 0 and Max_Data = 23 */
  u8 minute;    /*Specifies the RTC Time Minute.
                This parameter must be a number between Min_Data = 0 and Max_Data = 59 */
  u8 second;    /*Specifies the RTC Time Second.
                This parameter must be a number between Min_Data = 0 and Max_Data = 59 */
}FRtcTime;

/**
  * @brief  RTC Date structure definition
  */
typedef struct
{
  u16 year;     /*Specifies the RTC Date Year.
                This parameter must be a number between Min_Data = 2000 and Max_Data = 2099 */
  u8 month;    /*Specifies the RTC Date Month.
                This parameter must be a number between Min_Data = 1 and Max_Data = 12 */
  u8 mday;     /*Specifies the RTC day of Month.
                This parameter must be a number between Min_Data = 1 and Max_Data = 31 */
}FRtcDate;


#define FRTC_SUCCESS            FT_SUCCESS  
#define FRTC_ERR_DATE_INVALID    FT_MAKE_ERRCODE(ErrModBsp, ErrBspRtc, BIT(1))
#define FRTC_ERR_TIME_INVALID    FT_MAKE_ERRCODE(ErrModBsp, ErrBspRtc, BIT(2))


#define FRTC_DEBUG_TAG "RTC"
#define FRTC_ERROR(format, ...)     FT_DEBUG_PRINT_E(FRTC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FRTC_INFO(format, ...)      FT_DEBUG_PRINT_I(FRTC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FRTC_DEBUG(format, ...)     FT_DEBUG_PRINT_D(FRTC_DEBUG_TAG, format, ##__VA_ARGS__)

/* rtc config init */
const FRtcConfig *FRtcLookupConfig(void);

/* set rtc time */
u32 FRtcSetTime(FRtcCtrl *pctrl, FRtcDate *date, FRtcTime *time);

/* read rtc time */
time_t FRtcReadTime(FRtcCtrl *pCtrl);

#ifdef __cplusplus
}
#endif

#endif