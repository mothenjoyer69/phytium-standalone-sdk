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
 * FilePath: cmd_uart_flow_dma.c
 * Date: 2022-09-13 18:30:21
 * LastEditTime: 2022-09-13 18:30:21
 * Description:  This file is for uart_flow_dma commands to users
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0    liushengming   2022/09/13  init
 * 1.1    liushengming   2023/06/15  add mio uart ddma
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "shell.h"
#include "fassert.h"
#include "uart_flow_dma.h"
#include "fparameters.h"

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FDDMA_DEBUG_TAG "DDMA-PL011-CMD"
#define FDDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Variable Definitions *****************************/

static const u8 tx_const[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

/************************** Function Prototypes ******************************/

static void FDdmaCmdUsage()
{
    printf("usage:\r\n");
    printf("    pl011 init <id> <mode> <rx channel> <tx channel> <string>\r\n");
    printf("        -- ddma pl011 test, 'bytes' of data will be transferred from 'tx' to 'rx' channel\r\n");
    printf("           <id>: uart id\r\n");
    printf("           <mode>:0~FPL011_FLOW_DMA_NONE 1~FPL011_FLOW_MODE_ONLY 2~FPl011_DMA_MODE_ONLY 3~FPL011_FLOW_DMA_BOTH.\r\n");
    printf("           <rx channel>: 0 ~ 7\r\n");
    printf("           <tx channel>: 0 ~ 7\r\n");
    printf("           <string>: what you want,strlen: 0 ~ 16.\r\n");
    printf("    pl011 initmio <id> <rx channel> <tx channel> <string> \r\n");
    printf("        -- initmio id = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16}\r\n");
    printf("        mode = FPl011_DMA_MODE_ONLY");
    printf("    pl011 deinitmio \r\n");
    printf("        -- deinit mio uart.\r\n");
    printf("    pl011 send\r\n");
    printf("        -- send \"Hello World.\" use flow control uart.But need deinit,if you want use other mode.\r\n");
    printf("    pl011 deinit\r\n");
    printf("        -- deinit flow control.\r\n");
}

static int FDdmaCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FDdmaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        u32 mode = FPL011_FLOW_DMA_BOTH;/*default*/
        u32 rx_chan = 0;/*default*/
        u32 tx_chan = 1;/*default*/
        u32 uart_id = FUART2_ID;/*default,for release board.*/
        const u8 *input = tx_const; /*default*/

        if (argc >= 3)
        {
            uart_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            mode = (u32)simple_strtoul(argv[3], NULL, 10);
            if (mode > FPL011_FLOW_DMA_MODE_NUM)
            {
                return -1;
            }
        }

        if (argc >= 5)
        {
            rx_chan = (u32)simple_strtoul(argv[4], NULL, 10);
        }

        if (argc >= 6)
        {
            tx_chan = (u32)simple_strtoul(argv[5], NULL, 10);
        }

        if (argc >= 7)
        {
            input = argv[6];
        }
        
        ret = FDdmaFlowUartTest(uart_id, mode, tx_chan, rx_chan, input, strlen(input), strlen(input));

        if (mode == FPl011_DMA_MODE_ONLY || mode == FPl011_DMA_MODE_ONLY)
        {
            /* code */
            FDdmaUartDeinit(FALSE);
        }
    }
    else if (!strcmp(argv[1], "send"))
    {
        FUartHelloWorld();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FPl011DeInitialize();
    }
    else if (!strcmp(argv[1], "initmio"))
    {
        u32 rx_chan = 0;/*default*/
        u32 tx_chan = 1;/*default*/
        u32 uart_id = 15;/*default,for release board.*/
        const u8 *input = tx_const; /*default,FDDMA_MAX_TRANSFER_LEN/4*/

        printf("tx_const:%d\r\n", strlen(tx_const));

        if (argc >= 3)
        {
            uart_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            rx_chan = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            tx_chan = (u32)simple_strtoul(argv[4], NULL, 10);
        }

        if (argc >= 6)
        {
            input = argv[5];
        }
        printf("input:%d\r\n", strlen(input));
        ret = FDdmaMioUartTest(uart_id, tx_chan, rx_chan, input, strlen(input), strlen(input));
        if (ret != FT_SUCCESS)
        {
            FDDMA_ERROR("MIO deinit is error.\r\n ");
            return ret;
        }
        ret = FDdmaUartDeinit(TRUE);
        if (ret != FT_SUCCESS)
        {
            FDDMA_ERROR("MIO deinit is error.\r\n ");
            return ret;
        }
    }
    else
    {
        FDdmaCmdUsage();
        return -1;
    }
    
    return ret;
}

SHELL_EXPORT_EXIT_MSG(pl011) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {FDDMA_OPS_INVALID_STATE, "invalid state"},
    {FDDMA_OPS_INIT_UART_FAILED, "init uart failed"},
    {FDDMA_OPS_INIT_DDMA_FAILED, "init ddma failed"},
    {FDDMA_OPS_ALLOCATE_CHAN_FAILED, "allocate channel failed"},
    {FDDMA_OPS_START_DDMA_FAILED, "start ddma failed"},
    {FDDMA_OPS_START_CHAN_FAILED, "start ddma channel failed"},
    {FDDMA_OPS_DELLOCATE_CHAN_FAILED, "deallocate channel failed"},
    {FDDMA_OPS_STOP_DDMA_FAILED, "stop ddma failed"},
    {FDDMA_OPS_STOP_DDMA_FAILED, "stop ddma channle failed"},
    {FDDMA_OPS_UART_TRANS_FAILED, "uart transfer failed"},
    {FDDMA_OPS_UART_TRANS_TIMEOUT, "uart transfer timout"},
    {FDDMA_OPS_UART_TEST_FAILED, "loopback test failed"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pl011, FDdmaCmdEntry, test uart ddma driver);
