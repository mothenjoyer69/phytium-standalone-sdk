/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: cmd_i2s_msg.c
 * Created Date: 2025-05-19 17:52:09
 * Last Modified: 2025-05-27 16:25:41
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
#warning "Please include sdkconfig.h"
#endif
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "i2s_msg_example.h"


/* usage info function for i2s example */
static void FI2sExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("i2s example\r\n");
    printf("-- run i2s msg capture and playback  example \r\n");
    printf("i2s stop\r\n");
    printf("-- stop example \r\n");
}

/* entry function for i2s example */
static int FI2sExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FI2sExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "example"))
    {
        ret = FI2sMsgPlayExample();
    }

        if (!strcmp(argv[1], "stop"))
    {
        ret = FI2sMsgStop();
    }

    return ret;
}

/* register command for pin example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), i2s, FI2sExampleEntry, i2s example);

#endif

