/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:49:10
 * @LastEditTime: 2021-10-26 09:15:21
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "ft_types.h"
#include "fpl011.h"
#include "stdio.h"
#include "ft_debug.h"
#include <string.h>

#define HELLO_TEST_DEBUG_TAG "HELLO_TEST"

#define HELLO_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(HELLO_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define HELLO_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(HELLO_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define HELLO_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(HELLO_TEST_DEBUG_TAG, format, ##__VA_ARGS__)




void UartHelloWorld(FPl011 *uart_p)
{
    u8 HelloWorld[] = "Hello World";
    u32 i = 0;

    while (i < (sizeof(HelloWorld) - 1)) {
		/* Transmit the data */
		i += FPl011Send(uart_p,
					&HelloWorld[i], 1);
    }

    HELLO_TEST_DEBUG_I("uart_hello_world is passed ");
}