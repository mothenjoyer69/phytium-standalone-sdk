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
 * FilePath: cmd_tcpserver. c
 * Created Date: 2024-06-05 18:43:36
 * Last Modified: 2024-06-12 17:36:19
 * Description:  This file is for tcp server example cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0   liuzhihong  2024/06/05          first release
 */
/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "tcp_server_example.h"

#define EXAMPLE_IDLE 0
#define TCP_SERVER_EXAMPLE_RUNNING 1

static u32 init_flag_mask=EXAMPLE_IDLE;

static void  TcpServerExampleCheckState(void)
{
    switch(init_flag_mask)
    {
        case TCP_SERVER_EXAMPLE_RUNNING:
            printf("Tcp server example is running, we need to deinitialize it first! \r\n");
            TcpServerDeinit();
            init_flag_mask=EXAMPLE_IDLE;
            break;
        default:
            break;
    }
}
/* entry function for tcp server example */
static int TcpServerExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    TcpServerExampleCheckState();
    ret = TcpServerCreate();
    init_flag_mask = TCP_SERVER_EXAMPLE_RUNNING;  
    return ret;
}

/* register command for tcp server example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tcpserver, TcpServerExampleEntry, Start Tcp server);
#endif