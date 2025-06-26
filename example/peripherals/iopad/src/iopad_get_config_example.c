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
 * FilePath: iopad_get_config_example.c
 * Date: 2022-03-01 15:56:42
 * LastEditTime: 2022-03-05 18:26:08
 * Description:  This file is for iopad config getting example function implmentation.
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

#ifndef CONFIG_TARGET_PE220X
    #error "This example support only E2000 D/Q/S !!!"
#endif

#include <stdio.h>
#include <string.h>
#include "ftypes.h"
#include "fiopad.h"


#include "iopad_get_config_example.h"
/************************** Constant Definitions *****************************/
#define FPIN_IOPAD_NUM      147U

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FIOPadCtrl iopad_ctrl;
static uintptr beg_off = FIOPAD_REG0_BEG_OFFSET;
static uintptr end_off = FIOPAD_REG0_END_OFFSET;
static const char *pull_state[FIOPAD_NUM_OF_PULL] = {"none", "down", "up"}; 
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FPinGetIoPadSetting(u32 pin_reg_off)
{   
    FIOPadFunc func = FIOPAD_FUNC0;
    FIOPadPull pull = FIOPAD_PULL_NONE; 
    FIOPadDrive drive = FIOPAD_DRV0;

    FIOPadGetConfig(&iopad_ctrl ,pin_reg_off, &func, &pull, &drive);

    printf("[@0x%x] func: %d, ds: %d, pull: %s\r\n",
            pin_reg_off,
            func,
            drive,
            pull_state[pull]);

    return;    
}

static void FPinGetIoPadDelaySetting(u32 pin_reg_off)
{

    FIOPadDelay in_roungh_delay = FIOPadGetDelay(&iopad_ctrl, pin_reg_off, FIOPAD_INPUT_DELAY, FIOPAD_DELAY_COARSE_TUNING);
    FIOPadDelay in_delicate_delay = FIOPadGetDelay(&iopad_ctrl, pin_reg_off, FIOPAD_INPUT_DELAY, FIOPAD_DELAY_FINE_TUNING);
    FIOPadDelay out_roungh_delay = FIOPadGetDelay(&iopad_ctrl, pin_reg_off, FIOPAD_OUTPUT_DELAY, FIOPAD_DELAY_COARSE_TUNING);
    FIOPadDelay out_delicate_delay = FIOPadGetDelay(&iopad_ctrl, pin_reg_off, FIOPAD_OUTPUT_DELAY, FIOPAD_DELAY_FINE_TUNING);    

    printf("[@0x%x] delay(roungh-delicate): in %d-%d, out %d-%d\r\n",
            pin_reg_off,
            in_roungh_delay,
            in_delicate_delay,
            out_roungh_delay, 
            out_delicate_delay);    
    
    return;
}

int FIopadGetCurrentSettingExample(void)
{
    int ret = 0;
    uintptr iopad_off;

    ret = FIOPadCfgInitialize(&iopad_ctrl, FIOPadLookupConfig(FIOPAD0_ID));
    if (ret)
    {
        printf("IOPAD init fail.\n");
        goto exit;
    }
    /* iopad is in continuous array */
    for (iopad_off = beg_off; iopad_off <= end_off; iopad_off += sizeof(u32))
    {
        FPinGetIoPadSetting(iopad_off);
    }

    /* iopad is not in continuous array */
    FPinGetIoPadDelaySetting(FIOPAD_AE55_REG1_OFFSET);

exit:
    FIOPadDeInitialize(&iopad_ctrl);
    if (0 == ret)
    {
        printf("%s@%d: IOPAD get pin setting example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: IOPAD get pin setting example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}