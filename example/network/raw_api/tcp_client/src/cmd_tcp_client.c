/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: cmd_tcp_client.c
 * Created Date: 2024-06-06 11:30:42
 * Last Modified: 2024-06-12 17:34:52
 * Description:  This file is for tcp client example cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0   liuzhihong  2024/06/06          first release
 */
#include <stdio.h>
#include <string.h>

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "tcp_client_example.h"

#define EXAMPLE_IDLE 0
#define TCP_CLIENT_EXAMPLE_RUNNING 1

static u32 init_flag_mask=EXAMPLE_IDLE;

static void  TcpClientExampleCheckState(void)
{
    switch(init_flag_mask)
    {
        case TCP_CLIENT_EXAMPLE_RUNNING:
            printf("Tcp client example is running, we need to deinitialize it first! \r\n");
            TcpClientDeinit();
            init_flag_mask=EXAMPLE_IDLE;
            break;
        default:
            break;
    }
}
/* entry function for tcp client example */
static int TcpClientExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    TcpClientExampleCheckState();
    ret = TcpClientCreate();
    init_flag_mask = TCP_CLIENT_EXAMPLE_RUNNING;  
    return ret;
}

/* register command for tcp client example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tcpclient, TcpClientExampleEntry, Start Tcp client);
#endif