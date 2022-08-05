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
 * FilePath: cmd_qspi_flash.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:11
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
#include "qspi_flash_example.h"
#include "../src/shell.h"
#include "fqspi.h"

static void FQspiFlashCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    qspi probe\r\n");
    printf("        -- probe and init qspi flash\r\n");
    printf("    qspi readid\r\n");
    printf("        -- read nor flash id\r\n");
    printf("    qspi write addr str\r\n");
    printf("        -- write str to nor flash addr memory \r\n");
    printf("    qspi read addr cmd\r\n");
    printf("        -- read from nor flash addr memory by cmd\r\n");
    printf("    qspi channelset <channel> \r\n");
    printf("        -- set qspi channel number, corresponding to device number\r\n");
    printf("    qspi csfuncget <cs_num>\r\n");
    printf("        -- get qspi cs_num function config state\r\n");
}

static int FQspiFlashCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 offset = 0;
    u8 cmd = 0;
    u8 channel = 0;
    u8 cs_state = 0;
    u8 dummy = 0;
    int len = 0;

    if (argc < 2)
	{
		FQspiFlashCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        ret = FQspiInit();
    }
    else if (!strcmp(argv[1], "readid"))
    {
        ret = NorFlashReadID();
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 4)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }
        offset = (u32)simple_strtoul(argv[2], NULL, 16);
        ret = NorFlashWrite(offset, &argv[3]);
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 4)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }

        offset = (u32)simple_strtoul(argv[2], NULL, 16);
        cmd = (u8)simple_strtoul(argv[3], NULL, 16);
        ret = NorFlashRead(cmd, offset);
    }
    else if (!strcmp(argv[1], "reg"))
    {
        if (argc < 3)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }
       
        offset = (u32)simple_strtoul(argv[2], NULL, 16);
        ret = NorFlashReadRegister(offset);
    }
    else if (!strcmp(argv[1], "sfdp"))
    {
        if (argc < 3)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }

        offset = (u32)simple_strtoul(argv[2], NULL, 16);
        NorFlashReadSfdp(offset);
    }
    else if (!strcmp(argv[1], "channelset"))
    {
        if (argc < 3)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }
        channel = (u8)simple_strtoul(argv[2], NULL, 10);
        printf("channel = %d\n", channel);
        FQspiCsNumSetTest(channel);
    }
    else if (!strcmp(argv[1], "channelfuncget"))
    {
        if (argc < 3)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }
        channel = (u8)simple_strtoul(argv[2], NULL, 10);
        FQspiCsFuncGet(channel);
    }
    else if (!strcmp(argv[1], "portread"))
    {
        if (argc < 4)
        {
            FQspiFlashCmdUsage();
            return -1;           
        }
        offset = (u32)simple_strtoul(argv[2], NULL, 16);
        len = (u8)simple_strtoul(argv[3], NULL, 16);
        NorFlashPortRead(offset, len);
    }
    else if (!strcmp(argv[1], "portwrite"))
    {
        if (argc < 4)
        {
            FQspiFlashCmdUsage();
            return -1;            
        }
        offset = (u32)simple_strtoul(argv[2], NULL, 16);
        ret = NorFlashPortWrite(offset, &argv[3]);
    }
    
    

    return ret;
}

SHELL_EXPORT_EXIT_MSG(qspi) =
{
    {-1, "cmd input arg invalid"},
    {FQSPI_SUCCESS, "success"},
    {FQSPI_INVAL_PARAM, "invalid parameter"},
    {FQSPI_NOT_READY, "qspi nor ready"},
    {FQSPI_NOT_ALLIGN, "qspi addr is not aligned"},
    {FQSPI_NOT_SUPPORT, "qspi not support operation"},
    {FQSPI_TIMEOUT, "qspi operations wait timeout"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), qspi, FQspiFlashCmdEntry, test qspi flash);