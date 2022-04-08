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
 * FilePath: cmd_fspim_nor_flash.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:47:52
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
#include "fspim_nor_flash_example.h"

#define FSPIM_IO_BUF_LEN 64
static u8 io_buf[FSPIM_IO_BUF_LEN + 1];

static void FSpimNorFlashCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    fspiflash probe\r\n");
    printf("        -- find spi flash and build ctrl instance\r\n");
    printf("    fspiflash remove\r\n");
    printf("        -- remove spi flash ctrl instace\r\n");
    printf("    fspiflash dump\r\n");
    printf("        -- dump fspim driver info\r\n");
}

static int FSpimNorFlashCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if(argc < 2)
	{
		FSpimNorFlashCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        ret = FSpimNorflashInit();
    }
    else if (!strcmp(argv[1], "remove"))
    {
        ret = FSpimNorflashDeInit();
    }
    else if (!strcmp(argv[1], "dump"))
    {
        ret = FSpimDriverInfo();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fspiflash, FSpimNorFlashCmdEntry, test fspim driver);