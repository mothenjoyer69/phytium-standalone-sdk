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
 * FilePath: iopad_set_config_example.c
 * Date: 2022-03-01 12:46:47
 * LastEditTime: 2022-03-05 14:22:18
 * Description:  This file is for iopad config setting example function implmentation.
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
#include "fsleep.h"
#include "fpinctrl.h"

#include "iopad_common.h"
#include "iopad_set_config_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static const uintptr ctrl_iopad = FIOPAD_47_FUNC_OFFSET; /* uart1_sin for E2000 D/Q/S */
static FPinFunc prev_func = FPIN_FUNC0;
static FPinPull prev_pull = FPIN_PULL_NONE; 
static FPinDrive prev_drive = FPIN_DRV0;
static FPinDelay prev_in_roungh_delay = FPIN_DELAY_NONE;
static FPinDelay prev_in_delicate_delay = FPIN_DELAY_NONE;
static FPinDelay prev_out_roungh_delay = FPIN_DELAY_NONE;
static FPinDelay prev_out_delicate_delay = FPIN_DELAY_NONE;    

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

static void FPinSetIoPadSetting(uintptr iopad_offset)
{
    FPinIndex pin = {
        .reg_off = iopad_offset,
        .reg_bit = 0U
    };

    FPinGetConfig(pin, &prev_func, &prev_pull, &prev_drive);
    FPinSetConfig(pin, FPIN_FUNC1, FPIN_PULL_UP, FPIN_DRV1);
    return;
}

static void FPinRecoverIoPadSetting(uintptr iopad_offset)
{
    FPinIndex pin = {
        .reg_off = iopad_offset,
        .reg_bit = 0U
    };

    FPinSetConfig(pin, prev_func, prev_pull, prev_drive);
    return;
}

/* function of iopad set config example */
int FIopadModifySettingExample(void)
{
    uintptr iopad_off;

    printf("[uart-1 rx pin] \r\n");
    FPinGetIoPadSetting(ctrl_iopad);

    printf("[uart-1 rx pin] modified \r\n");
    FPinSetIoPadSetting(ctrl_iopad);
    FPinGetIoPadSetting(ctrl_iopad);

    FPinRecoverIoPadSetting(ctrl_iopad);
    printf("[uart-1 rx pin] recovered \r\n");
    FPinGetIoPadSetting(ctrl_iopad);

    printf("%s@%d: set pin setting example success !!! \r\n", __func__, __LINE__);
    printf("Failed if you cannot input char by uart-1 \r\n");
    return 0;
}