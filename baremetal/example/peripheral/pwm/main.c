/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: main.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-06-17 17:46:30
 * Description: This file is for creating a main loop from which the programme will start.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/6/17   init commit
 */


#include <stdio.h>
#include "sdkconfig.h"
#include "ftypes.h"
#include "shell_port.h"

#ifndef CONFIG_USE_FPWM
    #error "Please include pwm componet first!!"
#endif

int main()
{
    printf("********************************\n");
    LSUserShellLoop();
    return 0;
}