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
 * FilePath: cmd_i2s.c
 * Created Date: 2023-08-03 10:51:32
 * Last Modified: 2024-03-22 14:51:22
 * Description:  This file is for the I2S board example cmd catalogue.
 *
 * Modify History:
 *  Ver       Who             Date         Changes
 * -----   ----------       --------     ---------------------------------
 *  1.0   wangzongqiang    2023/07/23    init
 *  1.1   liqiaozhong      2023/12/19    solve bdl miss intr issue
 */

#include <stdio.h>

#include "strto.h"
#include <string.h>

#include "sdkconfig.h"
#include "ferror_code.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "i2s_example.h"

/* usage info function for i2s example */
static void FI2sExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("i2s rx_example\r\n");
    printf("-- run I2S RX example.\r\n");
    printf("i2s stop\r\n");
    printf("-- stop I2S RX and TX task.\r\n");
}

static int FI2SCmdEntry(int argc, char *argv[])
{
    FError ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FI2sExampleUsage();
        return -1;
    }

    if (!strcmp(argv[1], "rx_example"))
    {
        ret = FI2sDdmaPlayExample();
        if (ret != FT_SUCCESS)
        {
            printf("I2S transmmit error: 0x%x\r\n", ret);
            return ret;
        }
    }
    if (!strcmp(argv[1], "stop"))
    {
        ret = FI2sDdmaPlayStopWork();
        if (ret != FT_SUCCESS)
        {
            printf("I2S transmmit error: 0x%x\r\n", ret);
            return ret;
        }
    }

    return ret;
}

/* register command for i2s example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), i2s, FI2SCmdEntry, I2S board example);
#endif