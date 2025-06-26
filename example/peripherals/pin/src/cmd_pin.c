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
 * FilePath: cmd_pin.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for the pin cmd catalogue.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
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

#include "pin_common.h"
#include "pin_gpio_intr_example.h"
#include "pin_gpio_multi_input_example.h"
#include "pin_gpio_low_level_example.h"
#include "pin_gpio_pwm_example.h"

/* usage info function for pin example */
static void FPinExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("pin gpio_intr_example\r\n");
    printf("-- run pin gpio interrupt trigger example on defult controller\r\n");
    printf("pin gpio_multi_input_example\r\n");
    printf("-- run pin gpio multi input interrupt example on defult controller\r\n");
    printf("pin gpio_low_level_example\r\n");
    printf("-- run pin gpio register operation example on defult controller\r\n");
    printf("pin gpio_pwm_example\r\n");
    printf("-- run pin gpio pwm output example on defult controller\r\n");
}

/* entry function for pin example */
static int FPinExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FPinExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "gpio_intr_example"))
    {
        ret = FPinGpioIntrExample();
    }
    else if (!strcmp(argv[1], "gpio_multi_input_example"))
    {
        ret = FPinGpioMultiInputExample();
    }
    else if (!strcmp(argv[1], "gpio_low_level_example"))
    {
        ret = FPinGpioLowLevelExample();    
    }
    else if (!strcmp(argv[1], "gpio_pwm_example"))
    {
        ret = FPinGpioPwmExample();    
    }

    return ret;
}

/* register command for pin example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pin, FPinExampleEntry, pin example);
#endif