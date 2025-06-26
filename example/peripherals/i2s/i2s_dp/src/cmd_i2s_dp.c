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
 * FilePath: cmd_i2s_dp.c
 * Created Date: 2023-08-03 10:51:32
 * Last Modified: 2023-12-21 16:20:23
 * Description:  This file is for the I2S DP example cmd catalogue.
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

#include "ferror_code.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "i2s_rx_example.h"
#include "i2s_dp_init.h"

/* usage info function for i2s example */
static void FI2sExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("i2s media\r\n");
    printf("-- run I2S DP media.\r\n");
    printf("i2s example\r\n");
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

    if (!strcmp(argv[1], "media"))
    {
        ret = FMediaInit();
        if (ret != FT_SUCCESS)
        {
            printf("FI2s transmmit error: 0x%x\r\n", ret);
            return ret;
        }
        return ret;
    }

    if (!strcmp(argv[1], "example"))
    {
        ret = FI2sDdmaDpExample();
        if (ret != FT_SUCCESS)
        {
            printf("FI2s transmmit error: 0x%x\r\n", ret);
            return ret;
        }
        return ret;
    }

    if (!strcmp(argv[1], "stop"))
    {
        ret = FI2sDdmaDpStopWork();
        if (ret != FT_SUCCESS)
        {
            printf("FI2S stop error :0x%x\r\n", ret);
            return ret;
        }
        return ret;
    }

    return ret;
}

/* register command for i2s example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), i2s, FI2SCmdEntry, I2S DP example);
#endif