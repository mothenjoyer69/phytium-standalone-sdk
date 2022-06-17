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
 * FilePath: cmd_tftp.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:38:47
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
#include "fgmac_lwip_tftp_client.h"

static void TftpClientCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    tftpclient setup <ip> <server-ip> <netmask> <gateway> <exit_time>\r\n");
    printf("        -- init tftp-client\r\n");
    printf("    tftpclient get <file_name>\r\n");
    printf("        -- get file through tftp\r\n");
    printf("    tftpclient deinit\r\n");
    printf("        -- deinit tftp-client\r\n");
}

static int TftpClientCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *ip;
    const char *netmask;
    const char *gateway;
    const char *srv_ip;
    const char *file_name;
    int exit_time;

    if(argc < 2)
	{
		TftpClientCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "setup"))
    {
        if (argc >= 7)
        {
            ip = argv[2];
            srv_ip = argv[3];
            netmask = argv[4];
            gateway = argv[5];
            exit_time = (int)simple_strtoul(argv[6], NULL, 10);
        }
        else
        {
            ip = "192.168.4.20";
            srv_ip = "192.168.4.50";
            netmask = "255.255.255.0";
            gateway = "192.168.4.1";
            exit_time = 5000; /* 50 ms */
        }

        printf("exit_time=%d\n", exit_time);
        printf("setup tftp with local-ip [%s], remote-ip [%s], netmask [%s], gateway [%s],\r\n",
                ip, srv_ip, netmask, gateway);
        ret = FGmacTftpClientSetup(ip, srv_ip, netmask, gateway, "0:/", exit_time);
    }
    else if (!strcmp(argv[1], "get"))
    {
        if (argc >= 3)
        {
            file_name = argv[2];
        }
        else
        {
            file_name = "test.txt";
        }

        printf("get file [%s] \r\n", file_name);
        ret = FGmacTftpClientGet(file_name);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tftpclient, TftpClientCmdEntry, test tftp client);