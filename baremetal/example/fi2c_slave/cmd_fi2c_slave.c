/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-26 08:37:22
 * @LastEditTime: 2021-10-29 15:12:40
 * @Description:  This files is for 
 * 
 * @Modify History: 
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