/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: cmd_sdio.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:41:58
 * Description:  This files is for 
 * 
 * Modify History: 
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