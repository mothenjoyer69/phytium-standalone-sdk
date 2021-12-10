/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-23 17:49:50
 * @LastEditTime: 2021-11-23 17:58:31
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
#include "fsdio_trans_example.h"

static void FSdioCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    fsdio probe\r\n");
    printf("        -- find sd card\r\n");
}

static int FSdioCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if(argc < 2)
	{
		FSdioCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        ret = FSdioHostInit();
        if (0 == ret)
            ret = FSdioHostDetectCard();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fsdio, FSdioCmdEntry, test fsdio driver);