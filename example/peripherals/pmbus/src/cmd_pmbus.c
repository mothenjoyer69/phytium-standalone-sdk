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
 * FilePath: cmd_pmbus.c
 * Date: 2023-10-08 17:15:16
 * LastEditTime: 2023-10-08 17:15:16
 * Description:  This file is for pmbus example cmd catalogues
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------    --------------------------------------
 *  1.0  liqiaozhong  2023/10/08   add mp detect and voltage examples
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

#include "pmbus_mp_detect_example.h"
#include "pmbus_mp_voltage_example.h"

/* usage info function */
static void FPmbusExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("pmbus mp_detect_example\r\n");
    printf("-- detect mp chip if connected.\r\n");
    printf("pmbus mp_voltage_example\r\n");
    printf("-- test reference output voltage change operation.\r\n");
    printf("pmbus write [size: 1 for 8-bits, 2 for 16-bits] [reg_id: in hex but ignore 0x] [data: in hex but ignore 0x]\r\n");
    printf("-- write data to certain register of mp chip. e.g. pmbus write 2 5e a28\r\n");
    printf("pmbus read [size: 1 for 8-bits, 2 for 16-bits] [reg_id: in hex but ignore 0x]\r\n");
    printf("-- read data from certain register of mp chip. e.g. pmbus read 2 8b\r\n");
}

/* entry function */
static int FPmbusCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    int size;
    u8 reg_id;
    u8 data[2]; /* [0] for low 8-bits and [1] for high 8-bits */

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FPmbusExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    else if (!strcmp(argv[1], "mp_detect_example"))
    {
        ret = FPmbusMpDetectExample();
    }
    else if (!strcmp(argv[1], "mp_voltage_example"))
    {
        ret = FPmbusMpVoltageExample();
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc != 5)
        {
            FPmbusExampleUsage();
            return -1; 
        }

        data[0] = 0;
        data[1] = 0;
        size = (int)simple_strtoul(argv[2], NULL, 10);
        reg_id = (u8)simple_strtoul(argv[3], NULL, 16);
        if (size == 1)
        {
            data[0] = (u8)simple_strtoul(argv[4], NULL, 16);
        }
        else if (size == 2)
        {
            data[0] = (u8)simple_strtoul(argv[4], NULL, 16);
            data[1] = (u16)simple_strtoul(argv[4], NULL, 16) >> 8;
        }
        else
        {
            printf("input size wrong!!!\r\n");
            FPmbusExampleUsage();
            return -1;
        }
        ret = FPmbusMpWriteExample(reg_id, size, data);
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc != 4)
        {
            FPmbusExampleUsage();
            return -1; 
        }

        data[0] = 0;
        data[1] = 0;
        size = (int)simple_strtoul(argv[2], NULL, 10);
        reg_id = (u8)simple_strtoul(argv[3], NULL, 16);
        if (size != 1 && size != 2)
        {
            printf("input size wrong!!!\r\n");
            FPmbusExampleUsage();
            return -1;
        }
        ret = FPmbusMpReadExample(reg_id, size, data);
    }
    else
    {
        FPmbusExampleUsage();
        return -1;
    }

    return ret;
}

/* register command  */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pmbus, FPmbusCmdEntry, pmbus example);
#endif

