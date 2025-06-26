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
 * FilePath: cmd_lib.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for newlib example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong   2023/2/17   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#include "test.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"


/* usage info function for newlib example */
static void FNewlibExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("newlib test_libm\r\n");
    printf("-- run libm example\r\n");
    printf("newlib test_libc\r\n");
    printf("-- run libc example\r\n");
}

/* entry function for newlib example */
static int FNewlibExampleEntry(int argc, char *argv[])
{
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FNewlibExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "test_libm"))
    {
        /*run the libm example*/
        test_math();
        test_math2();
    }
    else if (!strcmp(argv[1], "test_libc"))
    {
        test_string();
        test_is();
    }
    
    return 0;
}

/* register command for newlib example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), newlib, FNewlibExampleEntry, newlib example);
#endif