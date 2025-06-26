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
 * @FilePath: cmd_i2c.c
 * @Date: 2023-07-12 16:37:01
 * @LastEditTime: 2023-07-12 16:37:01
 * @Description:  This file is for i2c example cmd catalogue
 * 
 * @Modify History: 
 *  Ver     Who     Date        Changes
 * -----    ------  --------    --------------------------------------
 * 1.0      liusm   2023/7/12   first release
 */
#include "sdkconfig.h"
#include "ferror_code.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"
#include <stdio.h>
#include <string.h>

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#include "i2c_ds1339_rtc_example.h"
#endif

#if defined(CONFIG_PD2308_DEMO_BOARD)
#include "i2c_master_slave_example.h"
#endif

#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD) 
#include "i2c_master_slave_example.h"

#endif

/* usage info function for i2c example */
static void FI2cExampleUsage(void)
{
    printf("Usage:\r\n");
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
    printf("i2c rtc_example\r\n");
    printf("-- use rtc example.\r\n");
#endif
#if defined(CONFIG_PD2308_DEMO_BOARD)
    printf("i2c ms_example\r\n");
    printf("-- use master and slave communicate example.\r\n");
#endif
#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD)
    printf("i2c ms_example\r\n");
    printf("-- use master and slave communicate example.\r\n");
#endif
}

/* entry function for i2c example */
static int FI2cCmdEntry(int argc, char *argv[])
{
    FError ret = 0;
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FI2cExampleUsage();
        return -1;
    }

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
    /* parser example input args and run example */
    else if (!strcmp(argv[1], "rtc_example"))
    {
        ret = FI2cRtcExample();
        if (ret != FT_SUCCESS)
        {
            printf("FSerialPollInit error :0x%x!\n",ret);
            return ret;
        }
    }
#endif

#if defined(CONFIG_PD2308_DEMO_BOARD)
    else if (!strcmp(argv[1], "ms_example"))
    {
        ret = FI2cMasterSlaveExample();
        if (ret != FT_SUCCESS)
        {
            printf("FI2cMasterSlaveExample error :0x%x!\n",ret);
            return ret;
        }
    }

#endif
#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD)
    else if (!strcmp(argv[1], "ms_example"))
    {
        ret = FI2cMasterSlaveExample();
        if (ret != FT_SUCCESS)
        {
            printf("FI2cMasterSlaveExample error :0x%x!\n",ret);
            return ret;
        }
    }

#endif
    return ret;
}

/* register command for i2c example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), i2c, FI2cCmdEntry, i2c example);
#endif

