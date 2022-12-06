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
 * FilePath: cmd_modbus.c
 * Date: 2022-10-13 19:17:05
 * LastEditTime: 2022-10-13 19:17:05
 * Description:  This file is for command modbus
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "shell.h"
#include "fassert.h"
#include "fparameters.h"
#include "fsleep.h"
#include "mb.h"

#include "fmodbus_example.h"
/************************** Function Prototypes ******************************/

static void FModBusCmdUsage()
{
    printf("usage:\r\n");
    printf("    modbus init <id> <baudrate>\r\n");
    printf("        -- uart init, modbus will use uart transport message.\r\n");
    printf("           <id>: uart id\r\n");
    printf("           <baudrate>: recommend 38400.\r\n");
    printf("    modbus poll\r\n");
    printf("        -- pooling loop of the Modbus protocol stack.\r\n");
    printf("    modbus auto\r\n");
    printf("        -- auto running,use uart2,baudrate 38400.\r\n");
}

static int FModBusCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
	{
		FModBusCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "init"))
    {
        u8 id = FUART2_ID;
        u32 baudrate = 38400;
        eMBErrorCode eStatus = MB_ENOERR;

        if (argc >= 3)
        {
            id = (u8)simple_strtoul(argv[2], NULL, 10);
        }
        if (argc >= 3)
        {
            baudrate = (u32)simple_strtoul(argv[3], NULL, 10);
        }
        eStatus = eMBInit( MB_RTU, 0x0A, id, baudrate, MB_PAR_EVEN );
        /* Enable the Modbus Protocol Stack. */
        eStatus = eMBEnable(  );
    }
    else if (!strcmp(argv[1],"poll"))
    {
        for( ;; )
        {
            ( void )eMBPoll(  );
            fsleep_millisec(1);
        }
    }
    else if (!strcmp(argv[1],"auto"))
    {
        FModbusRun(FUART2_ID, 38400);
    }
    else
    {
		FModBusCmdUsage();
        return -1;
    }
}

SHELL_EXPORT_EXIT_MSG(modbus) =
{
    {0, "success"},
    {-1, "input args is not enough"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), modbus, FModBusCmdEntry, test modbus);
