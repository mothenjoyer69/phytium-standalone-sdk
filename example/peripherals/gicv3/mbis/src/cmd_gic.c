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
 * FilePath: cmd_gic.c
 * Date: 2024-12-18 17:59:59
 * LastEditTime: 2024-12-18 17:59:59
 * Description:  This file is for the GIC MBIS feature test example cmd catalogue.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2024/12/18    first commit
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"

#include "gic_mbis_example.h"

/* usage info function for pin example */
static void FGicExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("gic mbis\r\n");
    printf("-- run GIC MBIS feature test example on defult controller\r\n");
}

/* entry function for pin example */
static int FGicExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FGicExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "mbis"))
    {
        ret = FGicMbisExample();
    }

    return ret;
}

/* register command for pin example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), gic, FGicExampleEntry, gic example);
#endif