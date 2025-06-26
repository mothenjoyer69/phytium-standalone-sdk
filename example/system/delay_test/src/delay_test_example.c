/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: delay_test_example.c
 * Date: 2024-05-27 14:56:42
 * LastEditTime: 2024-05-28 18:36:06
 * Description:  This file is for delay test example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0    liyilun  2024/05/27   first commit
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "ftypes.h"
#include "fsleep.h"
#include "fio_mux.h"

#include "fparameters.h"

#include "fgpio_hw.h"
#include "fgpio.h"

#include "delay_test_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD)
static uintptr output_base = FGPIO4_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_4;
static u32 output_pin = (u32)FGPIO_PIN_13;
#elif defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_E2000D_DEMO_BOARD)
static uintptr output_base = FGPIO4_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_4;
static u32 output_pin = (u32)FGPIO_PIN_12;
#elif defined(CONFIG_PD2408_TEST_A_BOARD)
static uintptr output_base = FGPIO0_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_0;
static u32 output_pin = (u32)FGPIO_PIN_4;
#elif defined(CONFIG_PD2408_TEST_B_BOARD)
static uintptr output_base = FGPIO1_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_1;
static u32 output_pin = (u32)FGPIO_PIN_7;
#endif

void TestSeconds(u32 reg_low_level, u32 reg_high_level)
{
    printf("Test Seconds\r\n");
    /*five times deley*/
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_seconds(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    fsleep_seconds(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_seconds(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    fsleep_seconds(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_seconds(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
}

void TestMillisecs(u32 reg_low_level, u32 reg_high_level)
{
    printf("Test milliseconds\r\n");
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_millisec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    fsleep_millisec(1);
    
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_millisec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    fsleep_millisec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_millisec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
}

void TestMicrosecs(u32 reg_low_level, u32 reg_high_level)
{
    printf("Test microseconds\r\n");
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_microsec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    fsleep_millisec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_microsec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    fsleep_microsec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    fsleep_microsec(1);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
}

void TestGpioReverse(u32 reg_low_level, u32 reg_high_level)
{
    printf("Test Gpio Reverse\r\n");

    /*first time reverse*/
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    /*second time reverse*/
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
    /*third time reverse */
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_high_level);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_low_level);
}

int FDelayTestExample(TimeType timeType)
{
    u32 reg_val;
    u32 reg_low_level;
    u32 reg_high_level;
    
    static const TimeTestHandler timeTestHandler[] = 
    {
        [SECOND] = TestSeconds,
        [MILLISEC] = TestMillisecs,
        [MICROSEC] = TestMicrosecs,
        [GPIO_REVERSE] = TestGpioReverse
    };
    
    FIOMuxInit();

    FIOPadSetGpioMux(output_ctrl, output_pin);

    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DDR_OFFSET); /* set direction */
    reg_val |= BIT(output_pin); /* 1-output */
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DDR_OFFSET, reg_val);

    /* init gpio level be low_level*/
    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DR_OFFSET);  
    reg_val &= (~BIT(output_pin));
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET,reg_val);
    /*check set level right*/
    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DR_OFFSET);
    if(((BIT(output_pin) & reg_val) ? FGPIO_PIN_HIGH : FGPIO_PIN_LOW) != FGPIO_PIN_LOW)
    {
        printf("Gpio level set failed.\r\n");
        return -1;
     }
    /*set output pin to high-level*/
    reg_low_level = reg_val & (~BIT(output_pin));
    /*set output pin to low-level*/
    reg_high_level = reg_val | BIT(output_pin);

    
   /*delay interface test*/
    TimeTestHandler handler = timeTestHandler[timeType];
    handler(reg_low_level, reg_high_level);

    return 0;
    
}