/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-10-26 15:43:57
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "uart_test.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#define UART_TEST_TEST_DEBUG_TAG "UART_TEST_TEST"

#define UART_TEST_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(UART_TEST_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(UART_TEST_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(UART_TEST_TEST_DEBUG_TAG, format, ##__VA_ARGS__)



int main()
{
    FError ret;
    ret = TestUartInit();

    if(ret != FT_SUCCESS)
    {
        UART_TEST_TEST_DEBUG_E("TestUartInit is error");
        return 0;
    }

    UartHelloWorld(&uart_p);
    ret = UartPolled(&uart_p);
    if(ret != FT_SUCCESS)
    {
        UART_TEST_TEST_DEBUG_E("UartPolled is error");
        return 0;
    }

    ret = UartIntr(&uart_p);
    if(ret != FT_SUCCESS)
    {
        UART_TEST_TEST_DEBUG_E("UartIntr is error");
        return 0;
    }

    printf("test is finished \r\n");
    return 0;
}