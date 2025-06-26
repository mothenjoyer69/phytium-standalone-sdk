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
 * FilePath: cmd_pwm.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for pwm cmd catalogue
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/3/14   first release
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

#include "pwm_dead_band_example.h"
#include "pwm_dual_channel_example.h"
#include "pwm_single_channel_example.h"

/* usage info function for pwm example */
static void FPwmExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("pwm single_channel\r\n");
    printf("-- run pwm single channel at controller \r\n");
    printf("pwm dead_band\r\n");
    printf("-- run pwm dead band example at controller \r\n");
    printf("pwm dual_channel\r\n");
    printf("-- run pwm dual channel at controller \r\n");
}

/* entry function for pwm example */
static int FPwmExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FPwmExampleUsage();
        return -1;
    }
    /* parser example input args and run example */
    if (!strcmp(argv[1], "single_channel"))
    {
        ret = FPwmSingleChannelExample();
    }
    if (!strcmp(argv[1], "dead_band"))
    {
        ret = FPwmDeadBandExample();
    }

    if (!strcmp(argv[1], "dual_channel"))
    {
        ret = FPwmDualChannelExample();
    }
    return ret;
}

/* register command for pwm example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pwm, FPwmExampleEntry, pwm example);
#endif