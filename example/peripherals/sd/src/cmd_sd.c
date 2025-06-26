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
 * FilePath: cmd_sd.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for the SD example cmd catalogue.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/4/7    first commit with init and RW examples
 *  2.0   zhugengyu    2023/10/10  replace sdmmc component as fsl_sdmmc
 *  2.1   zhugengyu    2023/10/23  add sdio card detect examples 
 *  2.2   huangjin     2023/12/22  update according to pd2308
 *  2.3   zhugengyu   2025/4/10    update for pd2408
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "ftypes.h"

#if defined(CONFIG_FSL_SDMMC_USE_FSDMMC)
#include "sdmmc_tf_detect_example.h"
#include "sdmmc_tf_read_write_example.h"
#endif

#if defined(CONFIG_FSL_SDMMC_USE_FSDIF) || defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
#include "sdif_tf_detect_example.h"
#include "sdif_tf_read_write_example.h"
#include "sdif_tf_bench_example.h"
#include "sdif_tf_partition_example.h"
#include "sdif_tf_cyclic_bench_example.h"

#include "sdif_emmc_detect_example.h"
#include "sdif_emmc_read_write_example.h"
#include "sdif_emmc_bench_example.h"
#include "sdif_emmc_cyclic_bench_example.h"

#include "sdif_sdio_detect_example.h"
#endif

enum
{
    FSD_EXAMPLE_OK = 0,
    FSD_EXAMPLE_NOT_YET_INIT,
    FSD_EXAMPLE_INIT_FAILED,
    FSD_EXAMPLE_INVALID_PARAM,
    FSD_EXAMPLE_READ_WRITE_FAILED,
};
/* usage info function for xxx example */
static void FSdExampleUsage(void)
{
    printf("Usage:\r\n");
#if defined(CONFIG_FSL_SDMMC_USE_FSDIF) || defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
#if defined(CONFIG_FSL_SDMMC_ENABLE_SD)
    printf("sd sdif_tf_detect_example [uhs]\r\n");
    printf("-- run sdif TF card detect example.\r\n");
    printf("sd sdif_tf_read_write_example [uhs]\r\n");
    printf("-- run sdif TF card read and write example.\r\n");
    printf("sd sdif_tf_partition_example [uhs]\r\n");
    printf("-- run sdif TF card partition detect example.\r\n");
    printf("sd sdif_tf_bench_example [uhs] [start_mb]\r\n");
    printf("-- speed bench of sdif TF card read and write example.\r\n");
    printf("sd sdif_tf_cyclic_bench_example [uhs] [start_mb]\r\n");
    printf("-- continuse bench of sdif TF card read and write example.\r\n");   
#endif
#if defined(CONFIG_FSL_SDMMC_ENABLE_MMC)
    printf("sd sdif_emmc_detect_example\r\n");
    printf("-- run sdif eMMC card detect example.\r\n");
    printf("sd sdif_emmc_read_write_example\r\n");
    printf("-- run sdif eMMC card read and write example.\r\n");
    printf("sd sdif_emmc_bench_example\r\n");
    printf("-- speed bench of sdif eMMC card read and write example.\r\n");
    printf("sd sdif_emmc_cyclic_bench_example [start_mb]\r\n");
    printf("-- continuse bench of sdif eMMC read and write example.\r\n");
#endif
#if defined(CONFIG_FSL_SDMMC_ENABLE_SDIO)
    printf("sd sdif_sdio_detect_example\r\n");
    printf("-- run sdif SDIO card detect example.\r\n");
#endif
#endif
#if defined(CONFIG_FSL_SDMMC_USE_FSDMMC)
    printf("sd sdmmc_tf_detect_example\r\n");
    printf("-- run sdmmc TF card detect example.\r\n");
    printf("sd sdmmc_tf_read_write_example\r\n");
    printf("-- run sdmmc TF card read and write example.\r\n");
#endif
}

/* entry function for SD example */
static int FSdExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    _UNUSED u64 start_mb = 0U;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FSdExampleUsage();
        return FSD_EXAMPLE_INVALID_PARAM;
    }

#if defined(CONFIG_FSL_SDMMC_USE_FSDIF) || defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
#if defined(CONFIG_FSL_SDMMC_ENABLE_SD)
    /* parser example input args and run example */
    if (!strcmp(argv[1], "sdif_tf_detect_example"))
    {
        if ((argc >= 3) && (!strcmp(argv[2], "uhs")))
            ret = FSdifUHSICardDetectExample();
        else
            ret = FSdifSDHCCardDetectExample();
    }
    else if (!strcmp(argv[1], "sdif_tf_read_write_example"))
    {
        if ((argc >= 3) && (!strcmp(argv[2], "uhs")))
            ret = FSdifUHSICardReadWriteExample();
        else
            ret = FSdifSDHCCardReadWriteExample();
    }
    else if (!strcmp(argv[1], "sdif_tf_bench_example"))
    {
        if ((argc >= 4))
            start_mb = (u64)strtoul(argv[3], NULL, 0);
        else
            start_mb = 0;

        if ((argc >= 3) && (!strcmp(argv[2], "uhs")))
            ret = FSdifUHSICardBenchExample(start_mb);
        else
            ret = FSdifSDHCCardBenchExample(start_mb);
    }
    else if (!strcmp(argv[1], "sdif_tf_partition_example"))
    {
        if ((argc >= 3) && (!strcmp(argv[2], "uhs")))
            ret = FSdifUHSICardDetectPartitionExample();
        else
            ret = FSdifSDHCCardDetectPartitionExample();
    }
    else if (!strcmp(argv[1], "sdif_tf_cyclic_bench_example"))
    {
        if ((argc >= 4))
            start_mb = (u64)strtoul(argv[3], NULL, 0);
        else
            start_mb = 0;

        if ((argc >= 3) && (!strcmp(argv[2], "uhs")))
            ret = FSdifUHSITfCyclicBenchExample(start_mb);
        else
            ret = FSdifSDHCTfCyclicBenchExample(start_mb);
    }
#endif
#if defined(CONFIG_FSL_SDMMC_ENABLE_MMC)
    else if (!strcmp(argv[1], "sdif_emmc_detect_example"))
    {
        ret = FSdifEmmcDetectExample();
    }
    else if (!strcmp(argv[1], "sdif_emmc_read_write_example"))
    {
        ret = FSdifEmmcReadWriteExample();
    }
    else if (!strcmp(argv[1], "sdif_emmc_bench_example"))
    {
        if ((argc >= 3))
            start_mb = (u64)strtoul(argv[2], NULL, 0);
        else
            start_mb = 0;

        ret = FSdifEmmcBenchExample(start_mb);
    }
    else if (!strcmp(argv[1], "sdif_emmc_cyclic_bench_example"))
    {
        if ((argc >= 3))
            start_mb = (u64)strtoul(argv[2], NULL, 0);
        else
            start_mb = 0;

        ret = FSdifEmmcCyclicBenchExample(start_mb);
    }
#endif
#if defined(CONFIG_FSL_SDMMC_ENABLE_SDIO)
    else if (!strcmp(argv[1], "sdif_sdio_detect_example"))
    {
        ret = FSdifSdioCardDetectExample();
    }
#endif
#endif
#if defined(CONFIG_FSL_SDMMC_USE_FSDMMC)
    if (!strcmp(argv[1], "sdmmc_tf_detect_example"))
    {
        ret = FSdmmcTfCardDetectExample();
    }
    else if (!strcmp(argv[1], "sdmmc_tf_read_write_example"))
    {
        ret = FSdmmcTfCardReadWriteExample();
    }
#endif

    return ret;
}

SHELL_EXPORT_EXIT_MSG(sd) =
{
    {0, "Success."},
    {1, "Instance not init."},
    {2, "Instance init fail."},
    {3, "Invalid parameters."},
    {4, "SD read or write fail."}
};
/* register command for SD example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sd, FSdExampleEntry, SD example);
#endif