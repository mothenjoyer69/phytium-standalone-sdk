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
 * FilePath: cmd_delay.c
 * Date: 2024-05-27 14:53:42
 * LastEditTime: 2024-05-28 17:46:03
 * Description:  This file is for the delay cmd catalogue.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0    liyilun   2024/05/27   first commit
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif


#include "delay_test_example.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"




/* usage info function for pin example */
static void FDelayTestExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("- delay_test seconds \r\n");
    printf("- test fsleep_seconds() interface\r\n");
    printf("- delay_test msec \r\n");
    printf("- test fsleep_millisec() interface\r\n");
    printf("- delay_test usec \r\n");
    printf("- test fsleep_microsec() interface\r\n");
    printf("- delay_test gpio_reverse \r\n");
    printf("- test gpio reverse time\r\n");


}

/* entry function for pin example */
static int FDelayTestExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FDelayTestExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "seconds"))
    {
        ret = FDelayTestExample(SECOND);
    }
    if (!strcmp(argv[1], "msec"))
    {
        ret = FDelayTestExample(MILLISEC);
    }
    if (!strcmp(argv[1], "usec"))
    {
        ret = FDelayTestExample(MICROSEC);
    }
    if (!strcmp(argv[1], "gpio_reverse"))
    {
        ret = FDelayTestExample(GPIO_REVERSE);
    }
    return ret;
}

/* register command for pin example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), delay_test, FDelayTestExampleEntry, delay test example);
#endif