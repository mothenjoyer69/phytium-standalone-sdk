/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-03 11:12:53
 * @LastEditTime: 2021-11-08 16:28:20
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
#include "qspi_sfud_example.h"

#ifdef CONFIG_QSPI_SFUD
#include "../src/shell.h"
#define FQSPI_SFUD_IO_BUF_LEN 64
static u8 io_buf[FQSPI_SFUD_IO_BUF_LEN + 1];



static void FQspiSfudCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    sf probe\r\n");
    printf("        -- probe and init QSPI flash\r\n");
    printf("    sf read addr size\r\n");
    printf("        -- read 'size' bytes starting at 'addr'\r\n");
    printf("    sf write addr str\r\n");
    printf("        -- write some bytes 'str' to flash starting at 'addr'\r\n");
    printf("    sf erase addr size\r\n");
    printf("        -- erase 'size' bytes starting at 'addr'\r\n");
    printf("    sf status [<volatile> <status>]\r\n");
    printf("        -- read or write '1:volatile|0:non-volatile' 'status'\r\n");
    printf("    sf bench\r\n");
    printf("        -- full chip benchmark. DANGER: It will erase full chip!\r\n");
}

static int FQspiSfudCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
	{
		FQspiSfudCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        ret = FQspiSfudInit();
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 4)
        {
            FQspiSfudCmdUsage();
            return -2;            
        }

        u32 addr = (u32)simple_strtoul(argv[2], NULL, 16);
        u8 len = (u8)simple_strtoul(argv[3], NULL, 16);
        if (FQSPI_SFUD_IO_BUF_LEN < len)
        {
            printf("failed!! max read length is %d\r\n", FQSPI_SFUD_IO_BUF_LEN);
            return -3;
        }

        memset(io_buf, 0, FQSPI_SFUD_IO_BUF_LEN);
        ret = FQspiSfudRead(addr, io_buf, len);

        if (0 == ret)
        {
            FtDumpHexByte(io_buf, len);
        }
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 4)
        {
            FQspiSfudCmdUsage();
            return -2;            
        }

        u32 addr = (u32)simple_strtoul(argv[2], NULL, 16);
        char *str = argv[3];
        if (FQSPI_SFUD_IO_BUF_LEN < strlen(str))
        {
            printf("failed!! max write length is %d\r\n", FQSPI_SFUD_IO_BUF_LEN);
            return -3;            
        }

        memset(io_buf, 0, FQSPI_SFUD_IO_BUF_LEN);
        memcpy(io_buf, str, strlen(str) + 1);
        ret = FQspiSfudWrite(addr, io_buf, strlen(str));
    }
    else if (!strcmp(argv[1], "erase"))
    {
        if (argc < 4)
        {
            FQspiSfudCmdUsage();
            return -2;            
        }

        u32 addr = (u32)simple_strtoul(argv[2], NULL, 16);
        u8 len = (u8)simple_strtoul(argv[3], NULL, 16);
        ret = FQspiSfudErase(addr, len);
    }
    else if (!strcmp(argv[1], "status"))
    {
        if (argc < 3)
        {
            u8 status = 0;
            ret = FQspiSfudReadStatus(&status);
            if (0 == ret)
                printf("flash status: 0x%x\r\n", status);
        }
        else if (argc == 4)
        {
            boolean is_volatile = (u8)simple_strtoul(argv[2], NULL, 16);
            u8 status = (u8)simple_strtoul(argv[3], NULL, 16);
            ret = FQspiSfudWriteStatus(status, is_volatile);
        }
    }
    else if (!strcmp(argv[1], "bench"))
    {
        if ((argc > 2 && strcmp(argv[2], "yes")) || argc < 3) 
        {
            printf("DANGER: It will erase full chip! Please run 'sf bench yes'.\r\n");
            return -4;
        }

        /* full chip benchmark test */
        ret = FQspiSfudBench();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sf, FQspiSfudCmdEntry, test qspi sfud);

#endif