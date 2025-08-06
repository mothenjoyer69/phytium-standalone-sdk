/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: cmd_fdt.c
 * Date: 2023-05-28 14:53:42
 * LastEditTime: 2023-06-4 17:46:03
 * Description:  This file is for fdt cmd function implmentation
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

#include "fdt_wdt_driver_example.h"
#include "fdt_display_table_example.h"

/* usage info function for wdt example */
static void FFdtExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("fdt run_fdt_wdt_example\r\n");
    printf("-- run wdt intr example at controller \r\n");
    printf("fdt dump_fdt_wdt_info_example\r\n");
    printf("-- dump detailed information of WDT. \r\n");
    printf("fdt bsd_ofwdump_example\r\n");
    printf("-- dump detailed information of FDT. \r\n");
}

/* entry function for wdt example */
static int FFdtExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FFdtExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "run_fdt_wdt_example"))
    {
        ret = FWdtIntrExample();    
    }
    else if (!strcmp(argv[1], "dump_fdt_wdt_info_example"))
    {
        ret = FFdtFindWdtNodeExample();
    }
    else if (!strcmp(argv[1], "bsd_ofwdump_example"))
    {
        ret = FFdtTableDisplayExample(); 
    }

    return ret;
}

/* register command for wdt example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fdt, FFdtExampleEntry, fdt example);
#endif