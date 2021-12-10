/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-02 10:19:01
 * @LastEditTime: 2021-11-08 17:51:17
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