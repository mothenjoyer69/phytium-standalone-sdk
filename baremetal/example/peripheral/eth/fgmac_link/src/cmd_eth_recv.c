/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-11 14:36:45
 * @LastEditTime: 2021-11-15 10:01:15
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