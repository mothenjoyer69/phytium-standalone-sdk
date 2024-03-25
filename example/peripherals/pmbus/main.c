/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
 * All Rights Reserved.
 *
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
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
