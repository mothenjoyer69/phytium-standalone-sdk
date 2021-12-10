/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 14:53:25
 * @LastEditTime: 2021-11-12 17:28:43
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
#include "fgmac_lwip_tftp_client.h"

static void TftpClientCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    tftpclient setup <ip> <server-ip> <netmask> <gateway> <exit_time>\r\n");
    printf("        -- init tftp-client\r\n");
    printf("    tftpclient get <file_name>\r\n");
    printf("        -- get file through tftp\r\n");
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
            exit_time = (int)simple_strtoul(argv[6], NULL, 16);
        }
        else
        {
            ip = "192.168.4.20";
            srv_ip = "192.168.4.50";
            netmask = "255.255.255.0";
            gateway = "192.168.4.1";
            exit_time = 5000; /* 50 ms */
        }


        printf("setup tftp with local-ip [%s], remote-ip [%s], netmask [%s], gateway [%s]\r\n",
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

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tftpclient, TftpClientCmdEntry, test tftp client);