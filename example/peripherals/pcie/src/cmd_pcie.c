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
 * FilePath: cmd_pcie.c
 * Date: 2023-05-09 13:26:58
 * LastEditTime: 2023-05-09 17:23:07
 * Description:  This file is for PCIe example cmd catalogue.
 *
 * Modify History:
 *  Ver       Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 * 1.0     huanghe    2023/08/07    first release
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"
#include <stdio.h>
#include <string.h>

/* usage info function for PCIe example */


extern int FPcieConfigReadExample(void) ;

static void FPcieExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("pcie enum_test\r\n");
    printf("-- run PCIe probe and enumerate example.\r\n");
}

/* entry function for PCIe example */
static int FPcieExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FPcieExampleUsage();
        return -1;
    }

    if (!strcmp(argv[1], "enum_test"))
    {
        ret = FPcieConfigReadExample() ;
    }
    else
    {
        FPcieExampleUsage();
    }

    return ret;
}

/* register command for PCIe example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pcie, FPcieExampleEntry, PCIe example);
#endif