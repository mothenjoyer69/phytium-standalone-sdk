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
 * FilePath: cmd_sfud.c
 * Date: 2025-03-31 11:23:42
 * LastEditTime: 2025-03-31 18:47:54
 * Description:  This file is for sfud spi msg example catalogue. 
 *
 * Modify History:
 *  Ver       Who         Date           Changes
 * -----     ------     --------     --------------------------------------
 *  1.0      liyilun    2025/4/2      first release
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

#include "sfud_spi_msg_probe_example.h"
#include "sfud_spi_msg_wr_example.h"
/******************************* Functions ***********************************/
/* usage info function for sfud example */
static void SfudCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("sfud spi_msg_probe_example \r\n");
    printf("-- Run sfud spi msg probe example at one spi controllers.\r\n");
    printf("sfud spi_msg_wr_example \r\n");
    printf("-- Run spi msg wr example at one spi controller.\r\n");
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

    if (!strcmp(argv[1], "spi_msg_wr_example"))
    {
        ret = FSfudSpiMsgWRExample();
    }
    if (!strcmp(argv[1], "spi_msg_probe_example"))
    {
        ret = FSfudSpiMsgProbeExample();
    }

    return ret;
}
/* register command for the example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sfud, SfudCmdEntry, test sfud);
#endif //CONFIG_USE_LETTER_SHELL