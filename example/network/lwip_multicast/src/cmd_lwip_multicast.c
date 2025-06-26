/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: cmd_lwip_multicast.c
 * Created Date: 2023-10-26 11:30:40
 * Last Modified: 2024-04-10 17:36:35
 * Description:  This file is for lwip multicast example cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   liuzhihong   2023/10/26         first release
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

#include "lwip_multicast_example.h"

#define EXAMPLE_IDLE 0
#define MULTICAST_EXAMPLE_RUNNING 1

static u32 init_flag_mask=EXAMPLE_IDLE;

static void  LwipMulticastExampleCheckState(void)
{
    switch(init_flag_mask)
    {
        case MULTICAST_EXAMPLE_RUNNING:
            printf("Lwip multicast example is running, we need to deinitialize it first! \r\n");
            LwipMulticastDeinit();
            init_flag_mask=EXAMPLE_IDLE;
            break;
        default:
            break;
    }
}
/* usage info function for lwip multicast example */
static void LwipMulticastExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("lwip multicast\r\n");
    printf("-- run lwip ipv4 mode example to initialize mac controller and open multicast test\r\n");
}

/* entry function for lwip multicast example */
static int LwipMulticastExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        LwipMulticastExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "multicast"))
    {
        LwipMulticastExampleCheckState();
        ret = LwipMulticastCreate();
        init_flag_mask = MULTICAST_EXAMPLE_RUNNING;       
    }

    return ret;
}

/* register command for lwip multicast example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lwip, LwipMulticastExampleEntry, lwip multicast example);
#endif