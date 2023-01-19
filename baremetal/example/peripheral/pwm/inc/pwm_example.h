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
 * FilePath: pwm_example.h
 * Date: 2022-03-18 15:41:55
 * LastEditTime: 2022-06-18 15:41:55
 * Description: This file is for pwm test function definition.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/6/18   init commit
 */

#ifndef  PWM_EXAMPLE_H
#define  PWM_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

u32 FPwmInitTest(u32 pwm_id);
u32 FPwmConfigTest(u32 channel, u16 div, u16 pwm_period, u16 pwm_pulse);
void FPwmStartTest(u32 channel);
void FPwmStopTest(u32 channel);
void FPwmDeinitTest(void);
void FPwmDebug(void);
void FPwmInterruptInitTest(u32 channel);
void FPwmInterruptDeinitTest(u32 channel);
void FPwmPulseSetTest(u32 channel, u16 pwm_duty);
u32 FPwmAutoTest(u32 pwm_id);

#ifdef __cplusplus
}
#endif

#endif