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
 * FilePath: pin_get_current_setting_example.c
 * Date: 2022-03-01 15:56:42
 * LastEditTime: 2022-03-05 18:26:08
 * Description:  This file is for pin iopad config getting example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0   zhugengyu  2023/03/05    first commit
 */


/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifndef CONFIG_TARGET_E2000
    #error "This example support only E2000 D/Q/S !!!"
#endif

#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fpinctrl.h"

#include "pin_get_config_example.h"
/************************** Constant Definitions *****************************/
#define FPIN_IOPAD_NUM      147U

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static uintptr beg_off = FIOPAD_0_FUNC_OFFSET;
static uintptr end_off = FIOPAD_147_FUNC_OFFSET;
static const char *pull_state[FPIN_NUM_OF_PULL] = {"none", "down", "up"}; 
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FPinGetIoPadSetting(uintptr iopad_offset)
{   
    FPinIndex pin = {
        .reg_off = iopad_offset,
        .reg_bit = 0U
    };
    FPinFunc func = FPIN_FUNC0;
    FPinPull pull = FPIN_PULL_NONE; 
    FPinDrive drive = FPIN_DRV0;

    FPinGetConfig(pin, &func, &pull, &drive);

    printf("[@0x%x] func: %d, ds: %d, pull: %s\r\n",
            pin.reg_off,
            func,
            drive,
            pull_state[pull]);

    return;    
}

static void FPinGetIoPadDelaySetting(uintptr iopad_delay_offset)
{
    FPinIndex pin_delay = {
        .reg_off = iopad_delay_offset,
        .reg_bit = 0U
    };

    FPinDelay in_roungh_delay = FPIN_DELAY_NONE;
    FPinDelay in_delicate_delay = FPIN_DELAY_NONE;
    FPinDelay out_roungh_delay = FPIN_DELAY_NONE;
    FPinDelay out_delicate_delay = FPIN_DELAY_NONE;    

    FPinGetDelayConfig(pin_delay, &in_roungh_delay, &in_delicate_delay, &out_roungh_delay, &out_delicate_delay);

    printf("[@0x%x] delay(roungh-delicate): in %d-%d, out %d-%d\r\n",
            pin_delay.reg_off,
            in_roungh_delay, in_delicate_delay,
            out_roungh_delay, out_delicate_delay);    
    
    return;
}

int FPinGetCurrentSettingExample(void)
{
    int ret = 0;
    uintptr iopad_off;

    /* iopad is in continuous array */
    for (iopad_off = beg_off; iopad_off <= FIOPAD_147_FUNC_OFFSET; iopad_off += sizeof(u32))
    {
        FPinGetIoPadSetting(iopad_off);
    }

    /* iopad is not in continuous array */
    FPinGetIoPadDelaySetting(FIOPAD_10_DELAY_OFFSET);

    if (0 == ret)
    {
        printf("%s@%d: get pin setting example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: get pin setting example failed !!!, ret = %d \r\n", __func__, __LINE__, ret);
    }

    return 0;
}