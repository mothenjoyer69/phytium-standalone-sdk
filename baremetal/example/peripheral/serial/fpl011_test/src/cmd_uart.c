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
 * FilePath: cmd_uart.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-03-21 17:08:10
 * Description:  This file is for commands to users
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  huanghe     2021/11/02  init
 * 1.1  liushengming 2022/02/17 fix bug
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "shell.h"
#include "fassert.h"
#include "uart_test.h"

#define HELLO_TEST_DEBUG_TAG "UART_TEST"

#define UART_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(HELLO_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(HELLO_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(HELLO_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

FPl011Format format;
FPl011 uart_p;

static void FUartCmdUsage(void)
{
    printf("usage:\r\n");
    printf("    uart init [num] [baudrate:115200 ; min 1200] [data_bits:8] [parity:0] [stopbits:1] \r\n");
    printf("        -- init uart num id = {0,2,3}\r\n");
#if defined(CONFIG_TARGET_E2000)
    printf("    uart initmio [num] [baudrate:115200 ; min 1200] [data_bits:8] [parity:0] [stopbits:1] \r\n");
    printf("        -- initmio uart num id = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16}\r\n");
    printf("    uart deinitmio [num]\r\n");
    printf("        -- deinitmio uart num id = {0,2,3}.\r\n");
#endif
    printf("    uart test \r\n");
    printf("        -- test hello world. \r\n");
    printf("    uart poll \r\n");
    printf("        -- poll mode to communication. \r\n");
    printf("    uart intr \r\n");
    printf("        -- intr mode to communication. \r\n");
    printf("    uart deinit [num]\r\n");
    printf("        -- deinit uart num id = {0,2,3}.\r\n");
}

int FUartCmdEntry(int argc, const char *argv[])
{
    int ret = 0;
    static int init_flg = 0;
    if (argc < 2)
    {
        FUartCmdUsage();
        UART_TEST_DEBUG_E("input less");
        return (1);
    }
    if (!strcmp(argv[1], "init"))
    {
        if (argc != 7)
        {
            FUartCmdUsage();
            UART_TEST_DEBUG_E("init input less or too much");
            return (1);
        }
        else
        {
            fsize_t id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
            if (id < 4)
            {
                fsize_t baudrate = (fsize_t)simple_strtoul(argv[3], NULL, 10);
                fsize_t data_bits = (fsize_t)simple_strtoul(argv[4], NULL, 10);
                fsize_t parity = (fsize_t)simple_strtoul(argv[5], NULL, 10);
                fsize_t stopbits = (fsize_t)simple_strtoul(argv[6], NULL, 10);
                /*
                check this argv.
                */
                if (1199 < baudrate)
                {
                    format.baudrate = baudrate;
                }
                else
                {
                    FUartCmdUsage();
                    UART_TEST_DEBUG_E("baudrate input less");
                    return (1);
                }
                switch (data_bits)
                {
                    case 8:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;
                        break;
                    case 7:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_7BIT;
                        break;
                    case 6:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_6BIT;
                        break;
                    case 5:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_5BIT;
                        break;
                    default:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;
                        break;
                }
                switch (parity)
                {
                    case 0:
                        format.parity = FPL011_FORMAT_NO_PARITY;
                        break;
                    case 1:
                        format.parity = (FPL011_FORMAT_EN_PARITY | FPL011_FORMAT_EVEN_PARITY);
                        break;
                    case 2:
                        format.parity = (FPL011_FORMAT_EN_PARITY | FPL011_FORMAT_ODD_PARITY);
                        break;
                    default:
                        format.parity = FPL011_FORMAT_NO_PARITY;
                        break;
                }
                switch (stopbits)
                {
                    case 1:
                        format.stopbits = FPL011_FORMAT_1_STOP_BIT;
                        break;
                    case 2:
                        format.stopbits = FPL011_FORMAT_2_STOP_BIT;
                        break;
                    default:
                        format.stopbits = FPL011_FORMAT_1_STOP_BIT;
                        break;
                }
            }
            else
            {
                FUartCmdUsage();
                UART_TEST_DEBUG_E("Init id num is error");
                return (1);
            }
            ret = FTestUartInit(id, &format, &uart_p);
            if (ret != FT_SUCCESS)
            {
                UART_TEST_DEBUG_E("FTestUartInit is error");
                return 0;
            }
            init_flg = 1;
        }
    }
#if defined(CONFIG_TARGET_E2000)
    else if (!strcmp(argv[1], "initmio"))
    {
        if (argc != 7)
        {
            FUartCmdUsage();
            UART_TEST_DEBUG_E("init input less or too much");
            return (1);
        }
        else
        {
            fsize_t id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
            if (id < 16)
            {
                fsize_t baudrate = (fsize_t)simple_strtoul(argv[3], NULL, 10);
                fsize_t data_bits = (fsize_t)simple_strtoul(argv[4], NULL, 10);
                fsize_t parity = (fsize_t)simple_strtoul(argv[5], NULL, 10);
                fsize_t stopbits = (fsize_t)simple_strtoul(argv[6], NULL, 10);
                /*
                check this argv.
                */
                if (1199 < baudrate)
                {
                    format.baudrate = baudrate;
                }
                else
                {
                    FUartCmdUsage();
                    UART_TEST_DEBUG_E("baudrate input less");
                    return (1);
                }
                switch (data_bits)
                {
                    case 8:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;
                        break;
                    case 7:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_7BIT;
                        break;
                    case 6:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_6BIT;
                        break;
                    case 5:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_5BIT;
                        break;
                    default:
                        format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;
                        break;
                }
                switch (parity)
                {
                    case 0:
                        format.parity = FPL011_FORMAT_NO_PARITY;
                        break;
                    case 1:
                        format.parity = (FPL011_FORMAT_EN_PARITY | FPL011_FORMAT_EVEN_PARITY);
                        break;
                    case 2:
                        format.parity = (FPL011_FORMAT_EN_PARITY | FPL011_FORMAT_ODD_PARITY);
                        break;
                    default:
                        format.parity = FPL011_FORMAT_NO_PARITY;
                        break;
                }
                switch (stopbits)
                {
                    case 1:
                        format.stopbits = FPL011_FORMAT_1_STOP_BIT;
                        break;
                    case 2:
                        format.stopbits = FPL011_FORMAT_2_STOP_BIT;
                        break;
                    default:
                        format.stopbits = FPL011_FORMAT_1_STOP_BIT;
                        break;
                }
            }
            else
            {
                FUartCmdUsage();
                UART_TEST_DEBUG_E("Init id num is error");
                return (1);
            }
            ret = FTestMioUartInit(id, &format, &uart_p);
            if (ret != FT_SUCCESS)
            {
                UART_TEST_DEBUG_E("FTestUartInit is error");
                return 0;
            }
            init_flg = 1;
        }
    }
#endif
    else
    {
        if (init_flg != 1)
        {
            UART_TEST_DEBUG_E("Uart moudle is not initialized");
            return 0;
        }

        if (!strcmp(argv[1], "test"))
        {
            FUartHelloWorld(&uart_p);
        }
        else if (!strcmp(argv[1], "poll"))
        {
            ret = FUartPolled(&uart_p);
            if (ret != FT_SUCCESS)
            {
                UART_TEST_DEBUG_E("FUartPolled is error");
                return 2;
            }
        }
        else if (!strcmp(argv[1], "intr"))
        {
            ret = FUartIntr(&uart_p);
            if (ret != FT_SUCCESS)
            {
                UART_TEST_DEBUG_E("FUartIntr is error");
                return 2;
            }
        }
        else if (!strcmp(argv[1], "deinit"))
        {
            ret = FTestUartDeinit(&uart_p);
        }
#if defined(CONFIG_TARGET_E2000)
        else if (!strcmp(argv[1], "deinitmio"))
        {
            ret = FTestMioUartDeinit(&uart_p);
        }
#endif
    }

    return (ret);
}

SHELL_EXPORT_EXIT_MSG(uart) =
{
    {0, "success"},
    {1, "invalid input arg"},
    {2, "invalid output"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), uart, FUartCmdEntry, uart command);
