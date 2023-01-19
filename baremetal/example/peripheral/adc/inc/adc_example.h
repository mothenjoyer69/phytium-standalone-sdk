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
 * FilePath: adc_example.h
 * Date: 2022-07-18 15:41:55
 * LastEditTime: 2022-07-18 15:41:55
 * Description: This file is for adc test function definition.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/7/18   init commit
 */

#ifndef  ADC_EXAMPLE_H
#define  ADC_EXAMPLE_H

#include "ftypes.h"
#include "ferror_code.h"

#ifdef __cplusplus
extern "C"
{
#endif

FError FAdcInitTest(u32 adc_id);
FError FAdcConfigTest(u8 convert_mode, u8 channel_mode, u32 convert_interval, u32 clk_div);
FError FAdcChannelThresholdSetTest(u32 channel, u16 high_threshold, u16 low_threshold);
void FAdcChannelEnableTest(u32 channel, boolean state);
FError FAdcReadTest(u32 channel);
void FAdcStartTest(void);
void FAdcStopTest(void);
void FAdcDeinitTest(void);
void FAdcDebug(u32 channel);
void FAdcInterruptInitTest(void);
void FAdcInterruptDeinitTest(void);
FError FAdcAutoTest(u32 adc_id);

#ifdef __cplusplus
}
#endif

#endif