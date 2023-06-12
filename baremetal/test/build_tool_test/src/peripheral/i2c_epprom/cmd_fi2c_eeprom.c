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
 * FilePath: cmd_fi2c_eeprom.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:40:42
 * Description:  This file is for i2c_eeprom commands to users
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming 2022/02/17    first commit
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fparameters.h"
#include "ftypes.h"
#include "fdebug.h"
#include "../src/shell.h"
#include "fi2c_eeprom_example.h"

#define IO_BUF_LEN 64
static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

static void I2cEepromCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    fi2ceeprom probe <speed>\r\n");
    printf("        -- init i2c ctrl in standard-rate or fast-rate\r\n");
    printf("    fi2ceeprom write [type] [offset] [string]\r\n");
    printf("        -- i2c write [poll] or [intr] \r\n");
    printf("    fi2ceeprom read [type] [offset] [len]\r\n");
    printf("        -- i2c read [poll] or [intr] \r\n");
    printf("    fi2ceeprom info\r\n");
    printf("        -- print i2c driver info\r\n");
    printf("    fi2ceeprom deinit\r\n");
    printf("        -- deinit i2c device");
}

static int I2cEepromCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *input;
    u8 input_len;
    u8 type;
    u8 offset;

    if (argc < 2)
    {
        I2cEepromCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        int speed_rate = FI2C_SPEED_STANDARD_RATE;
        if (argc >= 3)
        {
            if (!strcmp(argv[2], "standard")) /* standard speed rate */
            {
                speed_rate = FI2C_SPEED_STANDARD_RATE;
            }
            else if (!strcmp(argv[2], "fast")) /* fast speed rate */
            {
                speed_rate = FI2C_SPEED_FAST_RATE;
            }
        }

        ret = FI2cEepromInit(FI2C0_ID, speed_rate);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = FI2cEepromDeinit();
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 5)
        {
            I2cEepromCmdUsage();
            return -1;
        }

        if (!strcmp(argv[2], "poll"))
        {
            type = 0;
        }
        else if (!strcmp(argv[2], "intr"))
        {
            type = 1;
        }
        else
        {
            I2cEepromCmdUsage();
            return -1;
        }

        offset = (u8)simple_strtoul(argv[3], NULL, 16);
        input = argv[4];
        input_len = strlen(input);
        strncpy(write_buf, input, input_len);
        printf("write 0x%x len %d\r\n", offset, input_len);
        ret = FI2cEepromWrite(type, write_buf, input_len, offset);
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 5)
        {
            I2cEepromCmdUsage();
            return -1;
        }

        if (!strcmp(argv[2], "poll"))
        {
            type = 0;
        }
        else if (!strcmp(argv[2], "intr"))
        {
            type = 1;
        }
        else
        {
            I2cEepromCmdUsage();
            return -1;
        }

        offset = (u8)simple_strtoul(argv[3], NULL, 16);
        input_len = (u8)simple_strtoul(argv[4], NULL, 16);
        printf("read 0x%x len %d\r\n", offset, input_len);
        ret = FI2cEepromRead(type, read_buf, input_len, offset);
        if (0 == ret)
        {
            FtDumpHexByte(read_buf, input_len);
        }
    }
    else if (!strcmp(argv[1], "info"))
    {
        ret = FI2cEepromDriverInfo();
    }

    if (0 != ret)
    {
        printf("Failed: 0x%x\r\n", ret);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(fi2ceeprom) =
{
    {0, "Success."},
    {-1, "Input args is not enough."},
    {-2, "Invalid input args."},
    {-3, "Invalid output."},
    {FI2C_ERR_INVAL_PARM, "fi2c invalid input parameters."},
    {FI2C_ERR_NOT_READY, "fi2c driver not ready."},
    {FI2C_ERR_TIMEOUT, "fi2c wait timeout."},
    {FI2C_ERR_NOT_SUPPORT, "fi2c non support operation."},
    {FI2C_ERR_INVAL_STATE, "fi2c invalid state."},
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fi2ceeprom, I2cEepromCmdEntry, test fi2c driver);