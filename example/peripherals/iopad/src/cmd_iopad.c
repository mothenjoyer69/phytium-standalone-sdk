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
 * FilePath: cmd_iopad.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for the iopad cmd catalogue.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifndef CONFIG_TARGET_PE220X
    #error "This example support only E2000 D/Q/S !!!"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"

#include "iopad_common.h"
#include "iopad_get_config_example.h"
#include "iopad_set_config_example.h"

/* usage info function for iopad example */
static void FIopadExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("iopad get_iopad_example\r\n");
    printf("-- run iopad config getting example on defult controller\r\n");
    printf("iopad set_iopad_example\r\n");
    printf("-- run iopad config setting example on defult controller\r\n");
}

/* entry function for iopad example */
static int FIopadExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FIopadExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "get_iopad_example"))
    {
        ret = FIopadGetCurrentSettingExample();
    }
    else if (!strcmp(argv[1], "set_iopad_example"))
    {
        ret = FIopadModifySettingExample();    
    }

    return ret;
}

/* register command for iopad example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), iopad, FIopadExampleEntry, iopad example);
#endif