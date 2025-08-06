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
 * FilePath: acpi_wdt_driver_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for wdt interrupt example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 * 2.0   zhugengyu  2025/7/19   modify for ACPI wdt driver example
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

#include "phytium_wdt_acpi.h"
#include "acpi_wdt_driver_example.h"
/************************** Constant Definitions *****************************/
/*wdt interrupt example test id*/
#define WDT_INTR_TEST_ID 0
/*wdt interrupt example test timeout in seconds */
#define WDT_INTR_TEST_TIMEOUT 2
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/*wdt control handle*/
static struct phytium_wdt_acpi_cfg wdt_cfg = 
{
    .base_addr = FWDT0_REFRESH_BASE_ADDR,
};
static FWdtCtrl *wdt_ctrl = &wdt_cfg.hc;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FWdtHandler(s32 vector, void *param)
{
    FASSERT(param != NULL);
    FWdtRefresh((FWdtCtrl *)param);
    u32 seconds = GenericTimerRead(GENERIC_TIMER_ID0) / GenericTimerFrequecy();
    printf("Wdt interrupt time seconds: %d\r\n", seconds);
}

static void FWdtIntrEnable()
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(wdt_ctrl->config.irq_num, cpu_id);

    /* interrupt init */
    FWdtConfig *pconfig = &(wdt_ctrl->config);
    InterruptSetPriority(pconfig->irq_num, pconfig->irq_prority);
    InterruptInstall(pconfig->irq_num, FWdtHandler, (void *)wdt_ctrl, pconfig->instance_name);
    InterruptUmask(pconfig->irq_num);
}

int FWdtIntrExample()
{
    FError ret = 0;
    FWdtIdentifier wdt_identify;

    if (phytium_wdt_acpi_init(&wdt_cfg, 1U))
    {
        ret = FWDT_ERR_INVAL_PARM;
        goto err_exit;
    }

    memset(&wdt_identify, 0, sizeof(wdt_identify));
    /*read wdt version and code*/
    ret = FWdtReadFWdtReadWIIDR(wdt_ctrl, &wdt_identify);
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

    /*interrupt init*/
    FWdtIntrEnable();

    /*set the timeout*/
    u32 timeout = (u32)(GenericTimerFrequecy() * WDT_INTR_TEST_TIMEOUT);
    ret = FWdtSetTimeout(wdt_ctrl, timeout);
    if (FWDT_SUCCESS != ret)
    {
        printf("set timeout failed\n");
        goto exit;
    }
    /*watchdog start timing*/
    FWdtStart(wdt_ctrl);
    /*open the watchdog for 8 seconds*/
    fsleep_seconds(8);
    /*watchdog stop timing*/
    FWdtStop(wdt_ctrl);

exit:
    /* interrupt deinit */
    InterruptMask(wdt_ctrl->config.irq_num);
    /* watchdog deinit */
    phytium_wdt_acpi_deinit();
err_exit:
    if (FT_SUCCESS == ret)
    {
        printf("%s@%d: ACPI wdt interrupt example test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: ACPI wdt interrupt example test [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}