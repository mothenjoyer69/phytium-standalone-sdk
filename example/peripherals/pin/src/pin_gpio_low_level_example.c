/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: pin_gpio_low_level_example.c
 * Date: 2022-03-01 14:56:42
 * LastEditTime: 2022-03-05 18:36:06
 * Description:  This file is for pin gpio register operation example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
 *  1.1  liqiaozhong  2023/8/11    adapt to new iomux
 *  2.0  zhugengyu    2024/5/8     update interface to use gpio by pin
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
#include "fdebug.h"
#include "fassert.h"
#include "fsleep.h"
#include "fio_mux.h"

#include "fparameters.h"

#include "fgpio_hw.h"

#include "pin_common.h"
#include "pin_gpio_low_level_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#if defined(CONFIG_FIREFLY_DEMO_BOARD)
static uintptr input_base = FGPIO0_BASE_ADDR;
static const u32 input_ctrl = FGPIO_CTRL_0;
static u32 input_pin = (u32)FGPIO_PIN_0;
static uintptr output_base = FGPIO4_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_4;
static u32 output_pin = (u32)FGPIO_PIN_13;
#elif defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_E2000D_DEMO_BOARD)
static uintptr input_base = FGPIO4_BASE_ADDR;
static const u32 input_ctrl = FGPIO_CTRL_4;
static u32 input_pin = (u32)FGPIO_PIN_11;
static uintptr output_base = FGPIO4_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_4;
static u32 output_pin = (u32)FGPIO_PIN_12;
#elif defined(CONFIG_PD2308_DEMO_BOARD)
static uintptr input_base = FGPIO0_BASE_ADDR;
static const u32 input_ctrl = FGPIO_CTRL_0;
static u32 input_pin = (u32)FGPIO_PIN_8;
static uintptr output_base = FGPIO0_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_0;
static u32 output_pin = (u32)FGPIO_PIN_10;
#elif defined(CONFIG_D2000_TEST_BOARD)
static uintptr input_base = FGPIO1_BASE_ADDR;
static const u32 input_ctrl = FGPIO_CTRL_1;
static u32 input_port = FGPIO_PORT_A;
static u32 input_pin = (u32)FGPIO_PIN_6;
static uintptr output_base = FGPIO1_BASE_ADDR;
static const u32 output_ctrl = FGPIO_CTRL_1;
static u32 output_port = FGPIO_PORT_A;
static u32 output_pin = (u32)FGPIO_PIN_7;
#endif

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of gpio low level example */
int FPinGpioLowLevelExample(void)
{
    int ret = 0;
    int flag = 1;
    u32 reg_val;
    u32 set_level = FGPIO_PIN_HIGH;

    /* init pin */
    FIOMuxInit();
#if defined(CONFIG_D2000_TEST_BOARD)
    FIOPadSetGpioMux(input_ctrl, input_port, input_pin);
    FIOPadSetGpioMux(output_ctrl, output_port, output_pin);
#else
    FIOPadSetGpioMux(input_ctrl, input_pin);
    FIOPadSetGpioMux(output_ctrl, output_pin);
#endif

    reg_val = FGpioReadReg32(input_base, FGPIO_SWPORTA_DDR_OFFSET); /* set direction */
    reg_val &= ~BIT(input_pin); /* 0-input */
    FGpioWriteReg32(input_base, FGPIO_SWPORTA_DDR_OFFSET, reg_val);

    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DDR_OFFSET); /* set direction */
    reg_val |= BIT(output_pin); /* 1-output */
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DDR_OFFSET, reg_val);

    /* operations */
    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DR_OFFSET); /* set output pin to low-level */
    reg_val &= ~BIT(output_pin);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_val);

    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DR_OFFSET); /* set output pin to high-level */
    reg_val |= BIT(output_pin); 
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_val);
    reg_val = FGpioReadReg32(input_base, FGPIO_EXT_PORTA_OFFSET); /* get input pin level */
    if (((BIT(input_pin) & reg_val) ? FGPIO_PIN_HIGH : FGPIO_PIN_LOW) == FGPIO_PIN_HIGH)
    {
        printf("Low level operation works for the first time.\n");
    }
    else
    {
        printf("Low level operation does not work for the first time.\n");
        flag = 0;
    }

    fsleep_millisec(10); /* delay 10ms */

    reg_val = FGpioReadReg32(output_base, FGPIO_SWPORTA_DR_OFFSET); /* set output pin to low-level */
    reg_val &= ~BIT(output_pin);
    FGpioWriteReg32(output_base, FGPIO_SWPORTA_DR_OFFSET, reg_val);
    reg_val = FGpioReadReg32(input_base, FGPIO_EXT_PORTA_OFFSET); /* get input pin level */
    if (((BIT(input_pin) & reg_val) ? FGPIO_PIN_HIGH : FGPIO_PIN_LOW) == FGPIO_PIN_LOW)
    {
        printf("Low level operation works for the second time.\n");
    }
    else
    {
        printf("Low level operation does not work for the second time.\n");
        flag = 0;
    }

    /* print message on example run result */
    if (1 == flag)
    {
        printf("%s@%d: pin GPIO low level example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: pin GPIO low level example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}
