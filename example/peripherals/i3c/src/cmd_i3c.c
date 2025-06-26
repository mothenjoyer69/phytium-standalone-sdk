/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: cmd_i3c.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for i3c demo function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2023/9/11  first commit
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
#include "i3c_ism6dso_example.h"
#include "i3c_ds1339_rtc_example.h"
#include "i3c_at24c04_eeprom_example.h"

/* usage info function for i3c example */
static void FI3cExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("i3c rtc\r\n");
    printf("-- run ds1339 rtc example at controller \r\n");
    printf("i3c eeprom \r\n");
    printf("-- run at24c04 eeprom example at controller \r\n");
    printf("i3c ism6dso \r\n");
    printf("-- run ism6dso example at controller \r\n");
}

/* entry function for i3c example */
static int FI3cExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FI3cExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "ism6dso"))
    {
        ret = FI3cIsm6dsoExample();
    }

    if (!strcmp(argv[1], "rtc"))
    {
        ret = FI3cDs1339RtcExample();
    }

    if (!strcmp(argv[1], "eeprom"))
    {
        ret = FAt24c04EepromExample();
    }

    return ret;
}

/* register command for i3c example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), i3c, FI3cExampleEntry, i3c example);
#endif
