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
 * FilePath: cmd_eth_recv.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:40:09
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
#include "fgamc_recv_example.h"

static void FGmacCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    fgmac setup\r\n");
    printf("        -- setup gmac ctrl instance\r\n");
	printf("    fgmac recv <work_ticks>\r\n");
    printf("        -- recv packet for several ticks (by default 10 seconds)\r\n");    
    printf("    fgmac dump\r\n");
    printf("        -- dump gmac driver information\r\n");
}

static int FGmacCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if(argc < 2)
	{
		FGmacCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "setup"))
    {
        ret = EthLinkRecvSetup();
    }
    else if (!strcmp(argv[1], "recv"))
    {
        u32 work_time;
        if (argc < 3)
            work_time = 100000; /* 100000 * 100us = 10 seconds */
        else
            work_time = (u32)simple_strtoul(argv[2], NULL, 16);

        ret = EthLinkRecvLoop(work_time);
    }
    else if (!strcmp(argv[1], "dump"))
    {
        EthLinkDumpInfo();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fgmac, FGmacCmdEntry, test fgmac driver);