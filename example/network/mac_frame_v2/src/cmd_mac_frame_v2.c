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
 * FilePath: cmd_mac_frame_v2.c
 * Created Date: 2025-07-03 11:25:44
 * Last Modified: 2025-07-03 15:41:48
 * Description:  This file is for mac frame loopback example v2 cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   huangjin     2025/07/03          first release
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

#include "mac_frame_loopback_example_v2.h"

/* usage info function for mac frame loopback example */
static void LwipStartupExampleV2Usage(void)
{
    printf("Usage:\r\n");
    printf("mac_frame_v2 loopback\r\n");
    printf("-- run mac frame loopback example v2\r\n");
}

/* entry function for mac frame loopback example */
static int LoopbackExampleV2Entry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        LwipStartupExampleV2Usage();
        return -1;
    }

    /* parser example input args and run example */
    else if (!strcmp(argv[1], "loopback"))
    {
        ret = FXmacMsgDmaIntrLoopbackExample();
    }    

    return ret;
}

/* register command for mac frame loopback example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), mac_frame_v2, LoopbackExampleV2Entry, mac frame loopback example v2);
#endif