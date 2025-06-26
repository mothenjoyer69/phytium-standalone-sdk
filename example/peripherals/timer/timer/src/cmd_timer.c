/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: cmd_timer.c
 * Date: 2023-05-22 14:53:42
 * LastEditTime: 2023-05-26 17:46:03
 * Description:  This file is for timer cmd function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "timer_once_timing_example.h"
#include "timer_cycle_timing_example.h"

/* usage info function for timer example */
static void FTimerExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("timer once_test \r\n");
    printf("-- run timer once timing example at controller \r\n");
    printf("timer cyc_test \r\n");
    printf("-- run timer cycle timing example at controller \r\n");
}

/* entry function for timer example */
static int FTimerExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FTimerExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "once_test"))
    {
        ret = FTimerOnceTimingExample();
    }
    else if (!strcmp(argv[1], "cyc_test"))
    {

        ret = FTimerCycleTimingExample();    
    }

    return ret;
}

/* register command for timer example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), timer, FTimerExampleEntry, timer example);
#endif