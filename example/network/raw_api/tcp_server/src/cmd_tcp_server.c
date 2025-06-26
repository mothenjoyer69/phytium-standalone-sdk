/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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