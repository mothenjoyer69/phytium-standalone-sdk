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
 * FilePath: cmd_lwip.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:36:47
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

#include "fgmac_lwip_echo_example.h"

static void LwipCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    lwip setup <ip> <netmask> <gateway> <exit_time>\r\n");
    printf("        -- setup lwip network protocol and run last for 'exit_time'\r\n");
	printf("    lwip recv <exit_time>\r\n");
    printf("        -- run last for 'exit_time' \r\n");
    printf("    lwip ping <other_ip>\r\n");
    printf("        -- ping other host with ip 'other_ip' \r\n");
}

static int LwipCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *ip;
    const char *netmask;
    const char *gateway;
    int exit_time;
    int ping_times;

    if (argc < 2)
    {
		LwipCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "setup"))
    {
        if (argc >= 6)
        {
            ip = argv[2];
            netmask = argv[3];
            gateway = argv[4];
            exit_time = (int)simple_strtoul(argv[5], NULL, 16);
        }
        else
        {
            ip = "192.168.4.20";
            netmask = "255.255.255.0";
            gateway = "192.168.4.1";
            exit_time = 5000; /* 50 ms */
        }

        printf("setup lwip with ip [%s], netmask [%s], gateway [%s]\r\n",
                ip, netmask, gateway);
        ret = FGmacLwipSetup(ip, netmask, gateway, exit_time);
    }
    else if (!strcmp(argv[1], "recv"))
    {
        if (argc >= 3)
        {
            exit_time = (int)simple_strtoul(argv[2], NULL, 16);
        }
        else
        {
            exit_time = 100000; /* 10 seconds */
        }

        ret = FGmacLwipRecv(exit_time);
    }
    else if (!strcmp(argv[1], "ping"))
    {
        const char *op_ip;
        if (argc >= 3)
        {
            op_ip = argv[2];
        }
        else
        {
            op_ip = "192.168.4.50";
        }

        if (argc >= 4)
        {
            ping_times = (int)simple_strtoul(argv[3], NULL, 10);
        }
        else
        {
            ping_times = 5;
        }

        ret = FGmacLwipPing(op_ip, ping_times);   
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lwip, LwipCmdEntry, test lwip network protocol);