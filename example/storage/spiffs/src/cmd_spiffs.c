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
 * FilePath: cmd_spiffs.c
 * Date: 2023-07-31 11:23:42
 * LastEditTime: 2023-08-1 18:47:54
 * Description:  This file is for spiffs example cmd catalogue.
 *
 * Modify History:
 *  Ver       Who         Date           Changes
 * -----     ------     --------     --------------------------------------
 *  1.0    liqiaozhong  2023/8/1     first release
 *  1.1    zhangyan     2023/8/8     modify
 *  1.2    liqiaozhong  2023/10/8    divide example into spi and qspi parts
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>
#include "strto.h"
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"

#include "spiffs_spi_mount_example.h"
#include "spiffs_qspi_mount_example.h"
#include "spiffs_spi_basic_example.h"
#include "spiffs_qspi_basic_example.h"
/******************************* Functions ***********************************/
/* usage info function for sfud example */
static void SfudCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("spiffs spi_mount_example \r\n");
    printf("-- Run spiffs mount example at one spi controller.\r\n");
    printf("spiffs qspi_mount_example \r\n");
    printf("-- Run spiffs mount example at one qspi controller.\r\n");
    printf("spiffs spi_basic_example \r\n");
    printf("-- Run spiffs basic example at one spi controller.\r\n");
    printf("spiffs qspi_basic_example \r\n");
    printf("-- Run spiffs basic example at one qspi controller.\r\n");
}

/* entry function for sfud example */
static int SfudCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        SfudCmdUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "spi_mount_example"))
    {
        ret = FSpiffsSpiMountExample();
    }
    else if (!strcmp(argv[1], "qspi_mount_example"))
    {
        ret = FSpiffsQspiMountExample();
    }
    else if (!strcmp(argv[1], "spi_basic_example"))
    {
        ret = FSpiffsSpiBasicExample();
    }
    else if (!strcmp(argv[1], "qspi_basic_example"))
    {
        ret = FSpiffsQspiBasicExample();
    }

    return ret;
}
/* register command for the example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), spiffs, SfudCmdEntry, test spiffs);
#endif //CONFIG_USE_LETTER_SHELL