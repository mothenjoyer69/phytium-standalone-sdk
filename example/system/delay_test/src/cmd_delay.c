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