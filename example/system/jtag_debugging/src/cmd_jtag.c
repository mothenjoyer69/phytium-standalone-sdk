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
 * FilePath: cmd_jtag.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for jtag example cmd
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/10/30   first release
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

#include "jtag_walk_through_c_example.h"
#include "jtag_walk_through_cxx_example.h"

/* usage info function for spim example */
static void FJtagExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("jtag debug_c\r\n");
    printf("-- walk through c source code\r\n");
#ifdef CONFIG_ENABLE_CXX
    printf("jtag debug_cxx\r\n");
    printf("-- walk through cxx source code\r\n");
#endif
    printf("jtag brk\r\n");
    printf("-- manually insert a unhandled breakpoint cause sync error\r\n");
}

/* entry function for spim example */
static int FJtagExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FJtagExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "debug_c"))
    {
        ret = JtagWalkThroughCExample();
    }
#ifdef CONFIG_ENABLE_CXX
    else if (!strcmp(argv[1], "debug_cxx"))
    {
        ret = JtagWalkThroughCXXExample();
    }
#endif
    else if (!strcmp(argv[1], "brk"))
    {
        ret = JtagUnhandledSoftBrk();
    }

    return ret;
}

/* register command for spim example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), jtag, FJtagExampleEntry, jtag debugging example);
#endif