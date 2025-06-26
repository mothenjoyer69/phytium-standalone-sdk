/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: i3c_ds1339_rtc_example.h
 * Date: 2022-06-23 17:15:16
 * LastEditTime: 2022-06-23 17:15:16
 * Description:  This file is for i3c ds1339 example defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/10/12   first release
 */

#ifndef I3C_DS1339_RTC_EXAMPLE_H
#define I3C_DS1339_RTC_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* includes */
#include "ftypes.h"
#include "fi3c.h"
#include "sdkconfig.h"
#include "fparameters.h"

/* This structure holds the Real-Time Clock configuration values */
typedef struct
{
    u16 year;               /* year */
    u8 month;           /* month */
    u8 day_of_month;    /* day of month */
    u8 day_of_week;     /* day of week */
    u8 hour;                /* hour */
    u8 minute;          /* minute */
    u8 second;          /* second */
} FRtcDateTimer;

/* defines */
#define FDSRTC_SUCCESS FT_SUCCESS
/*
 * RTC register addresses
 */
#define DS1339_SEC_REG      0x0
#define DS1339_MIN_REG      0x1
#define DS1339_HOUR_REG     0x2
#define DS1339_DAY_REG      0x3
#define DS1339_DATE_REG     0x4
#define DS1339_MONTH_REG    0x5
#define DS1339_YEAR_REG     0x6


/*
 * the following macros convert from BCD to binary and back.
 * Be careful that the arguments are chars, only char width returned.
 */

#define BCD_TO_BIN(bcd) (( ((((bcd)&0xf0)>>4)*10) + ((bcd)&0xf) ) & 0xff)
#define BIN_TO_BCD(bin) (( (((bin)/10)<<4) + ((bin)%10) ) & 0xff)


/*  */
int FI3cDs1339RtcExample(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif  /* INCds1339Rtc */
