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
 * FilePath: cmd_fi2c_slave.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:41:12
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "parameters.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "../src/shell.h"
#include "fi2c_slave_example.h"

#define IO_BUF_LEN 64
static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

static void I2cSlaveCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    fi2cslave probe\r\n");
    printf("        -- find slave device\r\n");
}

static int I2cSlaveCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if(argc < 2)
	{
		I2cSlaveCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        ret = FI2cSlaveInit(I2C_INSTANCE_3);
    }
    else if (!strcmp(argv[1], "dump"))
    {
        ret = FI2cSlaveDump();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fi2cslave, I2cSlaveCmdEntry, test fi2c driver);