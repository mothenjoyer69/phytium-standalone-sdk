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
 * FilePath: wdt_polled_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for wdt polled example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "ftypes.h"
#include "ferror_code.h"
#include "fgeneric_timer.h"
#include "fassert.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fwdt.h"
#include "fwdt_hw.h"
#include "fsleep.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "wdt_polled_example.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/*wdt control handle*/
static FWdtCtrl wdt_ctrl;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of wdt polled example*/
int FWdtPolledExample()
{
     FError ret = 0;
    FWdtIdentifier wdt_identify;

    memset(&wdt_ctrl, 0, sizeof(wdt_ctrl));
    FWdtConfig pconfig = *FWdtLookupConfig(WDT_POLLED_TEST_ID);
    /* wdt init, include reset and read */
    ret = FWdtCfgInitialize(&wdt_ctrl, &pconfig);
    if (FWDT_SUCCESS != ret)
    {
        printf("The wdt init failed\n");
        goto exit;
    }

    memset(&wdt_identify, 0, sizeof(wdt_identify));
    ret = FWdtReadFWdtReadWIIDR(&wdt_ctrl, &wdt_identify);
    if (FWDT_SUCCESS != ret)
    {
        printf("The wdt init failed!!!\n");
        goto exit;
    }
    else
    {
        printf("The wdt version = %#x, continuation_code=%#x, identity_code=%#x\n",
               wdt_identify.version,
               wdt_identify.continuation_code,
               wdt_identify.identity_code);
    }
    
    /*set the timeout*/
    u32 timeout = (u32)(GenericTimerFrequecy() * WDT_POLLED_TEST_TIMEOUT);
    ret = FWdtSetTimeout(&wdt_ctrl, timeout);
    if (FWDT_SUCCESS != ret)
    {
        printf("set timeout failed\n");
        goto exit;
    }

    /*watchdog start timing*/
    FWdtStart(&wdt_ctrl);

    for (int i = 0; i < 5; i++)
    {
        FWdtRefresh(&wdt_ctrl);
        u32 seconds = GenericTimerRead(GENERIC_TIMER_ID0) / GenericTimerFrequecy();
        printf("Wdt time seconds: %d\r\n", seconds);
        fsleep_seconds(WDT_POLLED_TEST_TIMEOUT);
    }

    /*watchdog stop timing*/
    FWdtStop(&wdt_ctrl);

exit:
    /* watchdog deinit */
    FWdtDeInitialize(&wdt_ctrl);
    if (FT_SUCCESS == ret)
    {
        printf("%s@%d: wdt polled example test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: wdt polled example test [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}
