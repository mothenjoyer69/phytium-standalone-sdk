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
 * FilePath: cmd_spim.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for spim example cmd catalogue
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/4/12   first release
 */

/***************************** Include Files *********************************/
#include<stdio.h>
#include <string.h>

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "spim_flash_example.h"
#include "spim_pressure_test.h"
#include "spim_intr_trigger_test.h"
#include "spim_polled_loopback_mode_example.h"
#include "spim_intr_loopback_mode_example.h"

/* usage info function for spim example */
static void FSpimExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("spim poll\r\n");
    printf("-- run spim poll loopback mode example at controller\r\n");
    printf("spim intr\r\n");
    printf("-- run spim intr loopback mode example at controller\r\n");
    printf("spim flash_example\r\n");
    printf("-- run spim flash example at controller\r\n");
    printf("spim intr_trigger_test\r\n");
    printf("-- run spim intr trigger test at controller.\r\n");
    printf("spim pressure_test\r\n");
    printf("-- run spim pressure_test at controller.\r\n");
}

/* entry function for spim example */
static int FSpimExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FSpimExampleUsage();
        return -1;
    }

    /* parser example input args and run example */

    if (!strcmp(argv[1], "flash_example"))
    {
        ret = FSpimFlashExample();
    }
    else if(!strcmp(argv[1], "pressure_test"))
    {
        ret = FSpimPressureTest();
    }
    else if(!strcmp(argv[1], "intr_trigger_test"))
    {
        ret = FSpimIntrTriggerTest();
    }
    else if(!strcmp(argv[1], "poll"))
    {
        ret = FSpimPolledLoopbackExample();
    }
    else if(!strcmp(argv[1], "intr"))
    {
        ret = FSpimIntrLoopbackExample();
    }

    return ret;
}

/* register command for spim example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), spim, FSpimExampleEntry, spim example);
#endif
