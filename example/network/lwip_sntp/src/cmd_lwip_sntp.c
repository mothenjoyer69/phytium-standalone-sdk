/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: cmd_lwip_sntp.c
 * Created Date: 2024-07-30 15:16:18
 * Last Modified: 2024-07-30 17:36:18
 * Description:  This file is for lwip sntp example cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------    ---------------------------------
 *  1.0   huangjin     2024/07/30          first release
 */

#include <stdio.h>
#include <string.h>

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "lwip_sntp_example.h"

#define EXAMPLE_IDLE 0
#define SNTP_EXAMPLE_RUNNING 1

static u32 init_flag_mask = EXAMPLE_IDLE;

static void  LwipSntpExampleCheckState(void)
{
    switch(init_flag_mask)
    {
        case SNTP_EXAMPLE_RUNNING:
            printf("Lwip sntp example is running, we need to deinitialize it first! \r\n");
            LwipSntpDeinit();
            init_flag_mask = EXAMPLE_IDLE;
            break;
        default:
            break;
    }
}

/* usage info function for lwip sntp example */
static void LwipSntpExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("lwip sntp\r\n");
    printf("-- run lwip sntp example to initialize mac controller and run sntp test\r\n");
}

/* entry function for lwip sntp example */
static int LwipSntpExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        LwipSntpExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "sntp"))
    {
        LwipSntpExampleCheckState();
        ret = LwipSntpCreate();
        init_flag_mask = SNTP_EXAMPLE_RUNNING;       
    }

    return ret;
}

/* register command for lwip sntp example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lwip, LwipSntpExampleEntry, lwip sntp example);
#endif