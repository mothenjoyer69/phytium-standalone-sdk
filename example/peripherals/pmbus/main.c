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
 * FilePath: mian.c
 * Date: 2023-10-08 17:15:16
 * LastEditTime: 2023-10-08 17:15:16
 * Description:  This file is for pmbus example main function.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------    --------------------------------------
 *  1.0  liqiaozhong  2023/10/08   add mp detect and voltage examples
 */

#include <string.h>
#include <stdio.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include "pmbus_mp_detect_example.h"
#include "pmbus_mp_voltage_example.h"

int main()
{
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();
#else
    /* if shell command is not enabled, run example one by one */    
    FPmbusMpDetectExample();
    FPmbusMpVoltageExample();
#endif
    return 0;
}
