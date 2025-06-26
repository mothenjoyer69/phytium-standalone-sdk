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
 * FilePath: cmd_tacho.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for tacho cmd function implmentation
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

#include "tacho_get_fun_rpm_example.h"
#include "tacho_pulse_capture_count_example.h"

/* usage info function for tacho example */
static void FTachoExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("tacho getfunrpm \r\n");
    printf("-- run tacho get fun rpm example at controller \r\n");
    printf("tacho capture\r\n");
    printf("-- run tacho pulse capture count example at controller \r\n");
}

/* entry function for tacho example */
static int FTachoExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FTachoExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "getfunrpm"))
    {
        ret = FTachoGetFunRpmExample();
    }
    else if (!strcmp(argv[1], "capture"))
    {
        ret = FTachoPulseCaptureCountExample();    
    }

    return ret;
}

/* register command for tacho example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tacho, FTachoExampleEntry, tacho example);
#endif