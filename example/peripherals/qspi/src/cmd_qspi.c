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
 * FilePath: cmd_qspi.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for qspi cmd catalogue
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/3/8   first release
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
#include "qspi_flash_connection_check_example.h"
#include "qspi_flash_polled_example.h"
#include "qspi_dual_flash_stack_example.h"
#include "qspi_flash_indirect_example.h"

/* usage info function for qspi example */
static void FQspiExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("qspi check \r\n");
    printf("-- run qspi flash connection check example at controller \r\n");
    printf("qspi polled\r\n");
    printf("-- run qspi flash polled example at controller\r\n");
    printf("qspi dual_flash_test \r\n");
    printf("-- run qspi dual flash stack example at controller\r\n");
    printf("qspi indirect \r\n");
    printf("-- run qspi flash indirect example at controller\r\n");
}

/* entry function for qspi example */
static int FQspiExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FQspiExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "check"))
    {
        ret = FQspiFlashConnectCheckExample();
    }

    if (!strcmp(argv[1], "polled"))
    {
        ret = FQspiFlashPolledExample();
    }

    if (!strcmp(argv[1], "dual_flash_test"))
    {
        ret = FQspiDualFlashStackExample();
    }

    if (!strcmp(argv[1], "indirect"))
    {
        ret = FQspiFlashIndirectExample();
    }
    
    return ret;
}

/* register command for qspi example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), qspi, FQspiExampleEntry, qspi example);
#endif