/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
 * All Rights Reserved.
 *
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
 *
 *
 * FilePath: wdt_example.h
 * Date: 2022-06-18 15:41:55
 * LastEditTime: 2022-06-18 15:41:55
 * Description: This file is for watchdog test function definition.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/6/18   init commit
 */

#ifndef  WDT_EXAMPLE_H
#define  WDT_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

u32 FWdtInit(u32 wdt_id);

u32 FWdtReadVersion(void);

void FWdtSetTimeoutTest(u32 timeout);

void FWdtStartTest(void);

void FWdtStopTest(void);

void FWdtDebug(void);

void FWdtDeinitTest(void);

#ifdef __cplusplus
}
#endif

#endif