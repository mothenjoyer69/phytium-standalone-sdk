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
 * Date: 2023-07-31 11:23:42
 * LastEditTime: 2023-08-1 18:47:54
 * Description:  This file is for sfud example cmd catalogue.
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

#include "sfud_spi_probe_example.h"
#include "sfud_spi_wr_example.h"
#include "sfud_spi_bench_example.h"
#include "sfud_spi_multi_slave_example.h"
#include "sfud_qspi_probe_example.h"
#include "sfud_qspi_wr_example.h"
/******************************* Functions ***********************************/
/* usage info function for sfud example */
static void SfudCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("sfud spi_probe_example \r\n");
    printf("-- Run sfud probe example at one spi controllers.\r\n");
    printf("sfud qspi_probe_example \r\n");
    printf("-- Run sfud probe example at one qspi controllers.\r\n");
    printf("sfud spi_wr_example \r\n");
    printf("-- Run read write example at one spi controller.\r\n");
    printf("sfud qspi_wr_example \r\n");
    printf("-- Run read write example at one qspi controller.\r\n");
    printf("sfud spi_bench_example \r\n");
    printf("-- Run spi bench example at one spi controller.\r\n");
    printf("sfud spi_multi_slave_example \r\n");
    printf("-- Run spi wr example at one spi controller but different slave devices.\r\n");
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
    if (!strcmp(argv[1], "spi_probe_example"))
    {
        ret = FSfudSpiProbeExample();
    }
    else if (!strcmp(argv[1], "qspi_probe_example"))
    {
        ret = FSfudQspiProbeExample();
    }
    else if (!strcmp(argv[1], "spi_wr_example"))
    {
        ret = FSfudSpiWRExample();
    }
    else if (!strcmp(argv[1], "qspi_wr_example"))
    {
        ret = FSfudQspiWRExample();
    }
    else if (!strcmp(argv[1], "spi_bench_example"))
    {
        ret = FSfudSpiBenchExample();
    }
    else if (!strcmp(argv[1], "spi_multi_example"))
    {
        ret = FSfudSpiMultiSlaveExample();
    }

    return ret;
}
/* register command for the example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sfud, SfudCmdEntry, test sfud);
#endif //CONFIG_USE_LETTER_SHELL