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
 * FilePath: cmd_ddma.c
 * Date: 2022-03-30 13:42:53
 * LastEditTime: 2022-03-30 13:42:54
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "kernel.h"

#include "sdkconfig.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "parameters.h"

#include "../src/shell.h"
#include "fddma_spi.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
static void FDdmaCmdUsage()
{
    printf("usage:\r\n");
    printf("    ddma spi-loopback <rx channel> <tx channel> <bytes> <intr>\r\n");
    printf("        -- ddma spi-loopback test, 'bytes' of data will be transferred from 'tx' to 'rx' channel\r\n");
    printf("           <rx channel>: 0 ~ 7\r\n");
    printf("           <tx channel>: 0 ~ 7\r\n");
    printf("           <bytes>: 0 ~ 64\r\n");
    printf("           <intr>: 1 = wait end in interrupt\r\n");
    printf("    ddma selftest\r\n");
    printf("        -- ddma register read/write test\r\n");
    printf("    ddma seq <bytes>\r\n");
    printf("        -- ddma tx rx sequence\r\n");
    printf("           <bytes>: 0 ~ 64\r\n");
}

static int FDdmaCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
	{
		FDdmaCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "spi-loopback"))
    {
        u32 rx_chan = 0;
        u32 tx_chan = 1;
        u32 bytes = 32;
        boolean poll_mode = TRUE;

        if (argc >= 3)
        {
            rx_chan = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            tx_chan = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            bytes = (u32)simple_strtoul(argv[4], NULL, 10);
        }

        if (argc >= 6)
        {
            printf("loopback in interrupt mode \r\n");
            poll_mode = FALSE;
        }

        ret = FDdmaSpimLoopback(tx_chan, rx_chan, bytes, poll_mode);
    }
    else if (!strcmp(argv[1], "selftest"))
    {
        FDdmaSelfTest(FDDMA0_BASE_ADDR);
    }
    else if (!strcmp(argv[1], "seq"))
    {
        u32 bytes = 32;

        if (argc >= 3)
        {
            bytes = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        ret = FDdmaSpimTxRxSeq(bytes);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(ddma) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {FDDMA_OPS_INVALID_STATE, "invalid state"},
    {FDDMA_OPS_INIT_SPI_FAILED, "init spi failed"},
    {FDDMA_OPS_INIT_DDMA_FAILED, "init ddma failed"},
    {FDDMA_OPS_ALLOCATE_CHAN_FAILED, "allocate channel failed"},
    {FDDMA_OPS_START_DDMA_FAILED, "start ddma failed"},
    {FDDMA_OPS_START_CHAN_FAILED, "start ddma channel failed"},
    {FDDMA_OPS_DELLOCATE_CHAN_FAILED, "deallocate channel failed"},
    {FDDMA_OPS_STOP_DDMA_FAILED, "stop ddma failed"},
    {FDDMA_OPS_STOP_DDMA_FAILED, "stop ddma channle failed"},
    {FDDMA_OPS_SPI_TRANS_FAILED, "spi transfer failed"},
    {FDDMA_OPS_SPI_TRANS_TIMEOUT, "spi transfer timout"},
    {FDDMA_OPS_SPI_TEST_FAILED, "loopback test failed"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), ddma, FDdmaCmdEntry, test ddma driver);