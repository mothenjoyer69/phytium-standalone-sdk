/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-22 14:32:44
 * @LastEditTime: 2021-10-29 15:12:48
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
#include "fi2c_eeprom_example.h"

#define IO_BUF_LEN 64
static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

static void I2cEepromCmdUsage(void)
{
	printf("usage:\r\n");
    printf("    fi2ceeprom probe\r\n");
    printf("        -- init i2c ctrl\r\n");
    printf("    fi2ceeprom write [offset] [string]\r\n");
    printf("        -- init i2c ctrl\r\n");
    printf("    fi2ceeprom read [offset] [len] \r\n");
    printf("        -- init i2c ctrl\r\n");
    printf("    fi2ceeprom info\r\n");
    printf("        -- print i2c driver info\r\n");
}

static int I2cEepromCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *input;
    u8 input_len;
    u8 offset;

    if (argc < 2)
	{
		I2cEepromCmdUsage();
        return -1;
	} 

    if(!strcmp(argv[1], "probe")) 
    {
        ret = FI2cEepromInit(I2C_INSTANCE_0);
    }
    else if(!strcmp(argv[1], "write"))
    {
        if (argc < 4)
        {
            I2cEepromCmdUsage();
            return -1;            
        }

        offset = (u8)simple_strtoul(argv[2], NULL, 16);
        input = argv[3];
        input_len = strlen(input);
        strncpy(write_buf, input, input_len);
        printf("write 0x%x len %d\r\n", offset, input_len);
        ret = FI2cEepromWrite(write_buf, input_len, offset);
    }
    else if(!strcmp(argv[1], "read"))
    {
        if (argc < 4)
        {
            I2cEepromCmdUsage();
            return -1;            
        }

        offset = (u8)simple_strtoul(argv[2], NULL, 16);
        input_len = (u8)simple_strtoul(argv[3], NULL, 16);
        printf("read 0x%x len %d\r\n", offset, input_len);
        ret = FI2cEepromRead(read_buf, input_len, offset);
        if (0 == ret)
            FtDumpHexByte(read_buf, input_len);
    }
    else if(!strcmp(argv[1], "info"))
    {
        ret = FI2cEepromDriverInfo();
    }

    if (0 != ret)
    {
        printf("failed: 0x%x\r\n", ret);
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fi2ceeprom, I2cEepromCmdEntry, test fi2c driver);