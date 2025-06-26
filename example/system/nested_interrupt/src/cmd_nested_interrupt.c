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
 * FilePath: cmd_nested_interrupt_example.c
 * Date: 2023-07-31 11:23:42
 * LastEditTime: 2023-08-1 18:47:54
 * Description:  This file is for nested interrupt sgi and generic timer test example cmd catalogue.
 *
 * Modify History:
 *  Ver       Who         Date           Changes
 * -----     ------     --------     --------------------------------------
 *  1.0    liqiaozhong  2023/8/1     add nested interrupt sgi test example
 *  1.0    wangxiaodong  2023/9/26     add nested interrupt generic timer test example
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "strto.h"
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"

#include "nested_interrupt_sgi_example.h"
#include "nested_interrupt_timer_example.h"

/******************************* Functions ***********************************/
/* usage info function for nested interrupt test example */
static void NestedIntrCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("nestedinterrupt sgi_example\r\n");
    printf("-- Run nested interrupt sgi test.\r\n");
    printf("nestedinterrupt timer_example\r\n");
    printf("-- Run nested interrupt generic timer test.\r\n");
}

/* entry function for nested interrupt test example */
static int NestedIntrCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        NestedIntrCmdUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "sgi_example"))
    {
        ret = FNestedIntrSgiExample();
    }

    if (!strcmp(argv[1], "timer_example"))
    {
        ret = FNestedIntrTimerExample();
    }

    return ret;
}
/* register command for the example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), nestedinterrupt, NestedIntrCmdEntry, test nested interrupt);
#endif //CONFIG_USE_LETTER_SHELL