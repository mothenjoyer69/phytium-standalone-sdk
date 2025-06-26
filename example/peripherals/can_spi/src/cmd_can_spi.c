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
 * FilePath: cmd_can_spi.c
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for can_spi cmd catalogue.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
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

#include "can_spi_polled_loopback_mode_example.h"
#include "can_spi_intr_loopback_mode_example.h"


/* usage info function for can example */
static void FCanSpiExampleUsage(void)
{
    printf("Usage:\r\n");

    printf("can_spi polled \r\n");
    printf("-- run can spi polled loopback mode example at controller\r\n");

    printf("can_spi intr \r\n");
    printf("-- run can spi intr loopback mode example at controller\r\n");

}

/* entry function for can_spi example */
static int FCanSpiExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FCanSpiExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "polled"))
    {
        ret = FCanSpiPolledLoopbackModeExample();
    }
    else if (!strcmp(argv[1], "intr"))
    {
        ret = FCanSpiInterruptModeExample();
    }
    return ret;
}

/* register command for can example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), can_spi, FCanSpiExampleEntry, can_spi example);
#endif