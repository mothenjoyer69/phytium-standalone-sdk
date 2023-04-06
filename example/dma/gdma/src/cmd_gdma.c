/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
 * All Rights Reserved.
 *
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
 *
 *
 * FilePath: cmd_gdma.c
 * Date: 2023-03-27 14:54:41
 * LastEditTime: 2023-03-28 17:46:17
 * Description:  This file is for the gdma cmd catalogue.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2023/3/28    first commit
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

#include "common_gdma.h"
#include "gdma_bdl_transfer_example.h"
#include "gdma_direct_transfer_example.h"
#include "gdma_performance_test_example.h"
/* usage info function for GDMA example */
static void FGdmaExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("gdma direct_transfer_example\r\n");
    printf("-- use direct mode to transfer twice\r\n");
    printf("gdma bdl_transfer_example\r\n");
    printf("-- use bdl mode to transfer twice\r\n");
    printf("gdma performance_test_example\r\n");
    printf("-- gdma performance test\r\n");
}

/* entry function for GDMA example */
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
    else if (!strcmp(argv[1], "performance_test_example"))
    {
        ret = FGdmaPerformanceTestExample(); 
    }

    return ret;
}

/* register command for GDMA example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), gdma, FGdmaExampleEntry, gdma example);
#endif