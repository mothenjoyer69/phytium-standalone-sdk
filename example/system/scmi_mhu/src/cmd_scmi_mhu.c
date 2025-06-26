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
 * FilePath: cmd_scmi_mhu.c
 * Date: 2023-07-27 14:53:42
 * LastEditTime: 2023-07-27 18:55:74
 * Description:  This file is for scmi mhu search example function implementation.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0   liqiaozhong  2023/7/27   add scmi mhu search example
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <stdio.h>
#include <string.h>

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"

#include "scmi_mhu_search_example.h"
/************************** Function Prototypes ******************************/
#define FCHAN_ID (1U << 0)

static void FScmiCmdUsage()
{
    printf("Usage:\r\n");
    printf("scmi mhu_auto\r\n");
    printf("-- Run AP search SE by SCMI-MHU example.\r\n");
}

static int FScmiMhuExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FScmiCmdUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "mhu_auto"))
    {
        ret = FScmiMhuSearchExample();
    }
    else
    {
        FScmiCmdUsage();
        return -1;
    }

    return ret;
}

/* register command for serial example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), scmi, FScmiMhuExampleEntry, scmi example);
#endif //CONFIG_USE_LETTER_SHELL