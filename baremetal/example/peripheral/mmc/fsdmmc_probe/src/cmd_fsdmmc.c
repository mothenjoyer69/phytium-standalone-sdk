/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-24 11:34:37
 * @LastEditTime: 2021-12-03 15:58:46
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "../src/shell.h"
#include "fsdmmc_trans_example.h"

static void FSdmmcCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    fsdmmc probe\r\n");
    printf("        -- find sd card\r\n");
}

static int FSdmmcCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 blk = 0;
    u32 cnt = 0;
    const char *str = NULL;

    if(argc < 2)
	{
		FSdmmcCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        ret = FSdmmcHostInit();
        if (0 == ret)
            ret = FSdmmcHostDetectCard();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fsdmmc, FSdmmcCmdEntry, test fsdmmc driver);