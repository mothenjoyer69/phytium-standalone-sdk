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
 * FilePath: cmd_serial.c
 * Created Date: 2024-10-17 15:35:11
 * Last Modified: 2025-06-09 16:34:19
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0     LiuSM     2024-10-17   first version
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"
#include "serial_msg_example_intr.h"
#include "serial_msg_example_poll.h"

/* usage info function for serial example */
static void FSerialExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("uart msgp\r\n");
    printf("-- use poll mode to communicate with msg.\r\n");
    printf("uart msgi\r\n");
    printf("-- use intr mode to communicate with msg.\r\n");
}

/* entry function for serial example */
static int FSerialExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FSerialExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "msgp"))
    {
        ret = FSerialMsgPollExample();
        return ret;
    }

    if (!strcmp(argv[1], "msgi"))
    {
        ret = FSerialMsgIntrExample();
        return ret;
    }
    
    FSerialExampleUsage();
    return -1;
}

/* register command for serial example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), uart, FSerialExampleEntry, serial example);
#endif
