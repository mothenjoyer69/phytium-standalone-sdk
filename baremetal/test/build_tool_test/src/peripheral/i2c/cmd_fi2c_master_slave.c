/*
 * @Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * @FilePath: cmd_fi2c_master_slave.c
 * @Date: 2023-04-12 22:53:17
 * @LastEditTime: 2023-04-12 22:53:17
 * @Description:  This file is for 
 * 
 * @Modify History: 
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 */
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
 * FilePath: cmd_fi2c_master_slave.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:41:12
 * Description:  This file is for i2c master_slave commands to users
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
#include "fi2c_master_slave_example.h"

static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

static u8 id_master = 0;
static u8 id_slave = 2;
static volatile u8 address;
static volatile u32 speed_rate;

static void I2cSlaveCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    fi2c slave init [id] [address] [speed]\r\n");
    printf("        -- Set fi2c [id] slave [address] [speed] simulation eeprom.\r\n");
    printf("    fi2c slave dump\r\n");
    printf("        -- Buf IO_BUF_LEN info\r\n");
    printf("    fi2c slave deinit\r\n");
    printf("        -- i2c0 slave deinit\r\n");
    printf("    fi2c master [id] write [offset] [string]\r\n");
    printf("        -- i2c0 write\r\n");
    printf("    fi2c master [id] read [offset] [len]\r\n");
    printf("        -- i2c0 read\r\n");
    printf("    fi2c master deinit\r\n");
    printf("        -- i2c0 master deinit\r\n");
}

static int I2cSlaveCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *input;
    u8 input_len;
    u8 offset;

    if (argc < 3)
    {
        I2cSlaveCmdUsage();
        return -1;
    }
    if (!strcmp(argv[1], "slave"))
    {
        if (!strcmp(argv[2], "init"))
        {
            if (argc < 6)
            {
                I2cSlaveCmdUsage();
                return -1;
            }
            id_slave = (u8)simple_strtoul(argv[3], NULL, 10);
            address = (u8)simple_strtoul(argv[4], NULL, 16);
            speed_rate = (u32)simple_strtoul(argv[5], NULL, 16);
            if (id_slave > FI2C_NUM)
            {
                id_slave = FI2C2_ID;
            }
            if (speed_rate < 400000)
            {
                speed_rate = FI2C_SPEED_STANDARD_RATE;
            }
            else
            {
                speed_rate = FI2C_SPEED_FAST_RATE;
            }
            printf("Init slave id %d address: 0x%x, speed_rate: %d b/s\r\n", id_slave, address, speed_rate);
            ret = FI2cSlaveInit(id_slave, address, speed_rate);
        }
        else if (!strcmp(argv[2], "dump"))
        {
            ret = FI2cSlaveDump();
        }
        else if (!strcmp(argv[2], "deinit"))
        {
            ret = FI2cSlaveDeinit();
        }
        else
        {
            I2cSlaveCmdUsage();
            return -1;
        }
    }
    else if (!strcmp(argv[1], "master"))
    {
        if (argc < 6)
        {
            I2cSlaveCmdUsage();
            return -1;
        }
        id_master = (u8)simple_strtoul(argv[2], NULL, 10);
        if (id_master > FI2C_NUM)
        {
            id_master = FI2C2_ID;
        }
        if (id_master == id_slave)
        {
            printf(" master id and slave id must be different.\r\n ");
            return -2;
        }

        if (!strcmp(argv[3], "write"))
        {
            if ((speed_rate != FI2C_SPEED_STANDARD_RATE) && (speed_rate != FI2C_SPEED_FAST_RATE))
            {
                printf("Slave init first.\r\n");
                return -2;
            }
            ret = FI2cMasterInit(address, id_master, speed_rate);
            if (FI2C_SUCCESS != ret)
            {
                return ret;
            }
            offset = (u8)simple_strtoul(argv[4], NULL, 16);
            input = argv[5];
            input_len = strlen(input);
            strncpy(write_buf, input, input_len);
            printf("write 0x%x len %d\r\n", offset, input_len);
            ret = FI2cMasterwrite(write_buf, input_len, offset);
            if (FI2C_SUCCESS != ret)
            {
                return ret;
            }
            ret = FI2cMasterDeinit();
            return ret;
        }
        else if (!strcmp(argv[3], "read"))
        {
            if (argc < 6)
            {
                I2cSlaveCmdUsage();
                return -1;
            }
            if ((speed_rate != FI2C_SPEED_STANDARD_RATE) && (speed_rate != FI2C_SPEED_FAST_RATE))
            {
                printf("Slave init first.\r\n");
                return -2;
            }
            ret = FI2cMasterInit(address, id_master, speed_rate);
            if (FI2C_SUCCESS != ret)
            {
                return ret;
            }
            offset = (u8)simple_strtoul(argv[4], NULL, 16);
            input_len = (u8)simple_strtoul(argv[5], NULL, 16);
            printf("read 0x%x len %d\r\n", offset, input_len);
            ret = FI2cMasterRead(read_buf, input_len, offset);
            if (FI2C_SUCCESS == ret)
            {
                FtDumpHexByte(read_buf, input_len);
            }
            ret = FI2cMasterDeinit();
            return ret;
        }
        else if (!strcmp(argv[2], "deinit"))
        {
            ret = FI2cMasterDeinit();
        }
        else
        {
            I2cSlaveCmdUsage();
            return -1;
        }
    }
    else
    {
        I2cSlaveCmdUsage();
        return -1;
    }
    return ret;
}

SHELL_EXPORT_EXIT_MSG(fi2c) =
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

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fi2c, I2cSlaveCmdEntry, test fi2c driver);