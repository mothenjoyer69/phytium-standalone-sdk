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
 * FilePath: cmd_gdma.c
 * Created Date: 2023-08-15 13:58:06
 * Last Modified: 2023-10-27 15:22:59
 * Description:  This file is for the gdma cmd catalogue.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2023/3/28    first commit
 *  2.0  liqiaozhong   2023/10/20   adapt to modified driver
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

#include "gdma_direct_transfer_example.h"
#include "gdma_bdl_transfer_example.h"
#include "gdma_performance_example.h"
#include "gdma_abort_example.h"
#include "gdma_multi_channel_example.h"
/* usage info function */
static void FGdmaExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("gdma direct_transfer_example\r\n");
    printf("-- use direct mode to transfer\r\n");
    printf("gdma bdl_transfer_example\r\n");
    printf("-- use bdl mode to transfer\r\n");
    printf("gdma performance_example\r\n");
    printf("-- gdma performance test\r\n");
    printf("gdma abort_example\r\n");
    printf("-- gdma abort operation\r\n");
    printf("gdma multi_channel_example\r\n");
    printf("-- gdma mutli-channel transfer\r\n");
}

/* entry function */
static int FGdmaExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FGdmaExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "direct_transfer_example"))
    {
        ret = FGdmaDirectTransferExample();
    }
    else if (!strcmp(argv[1], "bdl_transfer_example"))
    {
        ret = FGdmaBDLTransferExample(); 
    }
    else if (!strcmp(argv[1], "performance_example"))
    {
        ret = FGdmaPerformanceExample(); 
    }
    else if (!strcmp(argv[1], "abort_example"))
    {
        ret = FGdmaAbortExample(); 
    }
    else if (!strcmp(argv[1], "multi_channel_example"))
    {
        ret = FGdmaMultiChannelExample(); 
    }
    return ret;
}

/* register command */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), gdma, FGdmaExampleEntry, gdma example);
#endif