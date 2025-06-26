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
 * FilePath: timer_cycle_timing_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for timer cycle timing example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "ftimer_tacho.h"
#include "ftypes.h"
#include "fsleep.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "timer_common.h"
#include "timer_cycle_timing_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

int FTimerCycleTimingExample()
{
    FError ret = 0;
    u32 id = TIMER_EXAMPLE_TEST_ID;

    printf("Cyc timer id:%d start... \r\n", id);
    /*1 second cycle timing*/
    ret = FTimerFunctionInit(id, 1, 1000000); 
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        goto exit;
    }

    /*Using initialization values, immediately take effect timer*/
    ret = FTimerStartTest();
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        goto exit;
    }
    /*5.1s*/
    fsleep_millisec(5100);

exit:
    /*interrupt deinit and timer control deinit*/
    FTimerDeInitTest();
    /*print message on example run result */
    if (FTIMER_TACHO_SUCCESS == ret)
    {
        printf("%s@%d: timer cycle timing example test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: timer cycle timing example test [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}