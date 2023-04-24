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
 * FilePath: uart_test.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:47:31
 * Description:  This file is for uart defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  huanghe     2021/11/02  init
 * 1.1  liushengming 2022/02/17 fix bug
 */


#ifndef UART_TEST_H
#define UART_TEST_H


#include "ferror_code.h"
#include "fpl011.h"


#ifdef __cplusplus
extern "C"
{
#endif

extern FPl011 uart_p;
extern FPl011Format format;

FError FTestUartInit(u32 id, FPl011Format *format, FPl011 *uart_p);
FError FTestMioUartInit(u32 id, FPl011Format *format, FPl011 *uart_p);
FError FTestMioUartDeinit(FPl011 *uart_p);
FError FTestUartDeinit(FPl011 *uart_p);
FError FUartIntr(FPl011 *uart_ptr);
FError FUartPolled(FPl011 *uart_ptr);
void FUartHelloWorld(FPl011 *uart_ptr);
FError FUartNormalTest(FPl011 *uart_ptr);
void FTestUartTestRxFifo(FPl011 *uart_ptr, u8 fifo_level);
void FTestUartTestTxFifo(FPl011 *uart_ptr, u8 fifo_level);

#ifdef __cplusplus
}
#endif

#endif