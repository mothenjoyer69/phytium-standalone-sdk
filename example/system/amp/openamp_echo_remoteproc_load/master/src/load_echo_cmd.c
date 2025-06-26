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
 * FilePath: load_echo_cmd.c
 * Created Date: 2024-04-29 14:49:04
 * Last Modified: 2024-11-29 14:07:29
 * Description:  This file is for load_echo command.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "openamp_configs.h"
#include "master_example.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

/* usage info function for can example */
static void FRpmsgEchoUsage(void)
{
    printf("Usage:\r\n");
    printf("openamp start0 \r\n");
    printf("-- [1] This application loads the remoteproc service for core %d and starts the echo application.\r\n",SLAVE_CORE_00);
#ifndef CONFIG_TARGET_PE2202
    printf("openamp start1 \r\n");
    printf("-- [2] This application loads the remoteproc service for core %d and starts the echo application.\r\n",SLAVE_CORE_01);
#endif
    printf("openamp exit0 \r\n");
    printf("-- [3] This application exits the remoteproc service for core %d.\r\n",SLAVE_CORE_00);
#ifndef CONFIG_TARGET_PE2202
    printf("openamp exit1 \r\n");
    printf("-- [4] This application exits the remoteproc service for core %d.\r\n",SLAVE_CORE_01);
#endif
}

/* entry function for can example */
static int FRpmsgEchoExampleEntry(int argc, char *argv[])
{
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FRpmsgEchoUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "start0"))
    {
        if(!master_00_init())
        {
            master_00_ept_create();
        }
    }
#ifndef CONFIG_TARGET_PE2202
    else if(!strcmp(argv[1], "start1"))
    {
        if(!master_01_init())
        {
            master_01_ept_create();
        }
    }
#endif
    else if (!strcmp(argv[1], "exit0"))
    {
        master_00_destroy_remoteproc(RPMSG_SERVICE_00_NAME) ;
    }
#ifndef CONFIG_TARGET_PE2202
    else if (!strcmp(argv[1], "exit1"))
    {
        master_01_destroy_remoteproc(RPMSG_SERVICE_01_NAME) ;
    }
#endif
    else
    {
        printf("Invalid input arg\n");
        FRpmsgEchoUsage();
        return -1;
    }
    return 0;
}

/* register command for can example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), openamp, FRpmsgEchoExampleEntry, rpmsg echo);
#endif