/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 16:10:29
 * @LastEditTime: 2021-09-06 14:56:29
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "../src/shell.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
// #include "gicv3.h"
#include "interrupt.h"
#include "pl011_uart.h"
#include "pl011_uart_hw.h"

Shell shell;
char shell_buffer[4096];

extern void LSUserShellWrite(char data);
extern signed char LSUserShellRead(char *data);
extern void LSSerialConfig();
extern void LSSerialWaitLoop();

/**
 * @brief 用户shell初始化
 *
 * Note: Call this function will lead to infinite loop
 */
void LSUserShellLoop(void)
{
    u32 reg_val;

    LSSerialConfig();

    shell.write = LSUserShellWrite;
    shell.read = LSUserShellRead;
    shellInit(&shell, shell_buffer, 4096);

    LSSerialWaitLoop();
}

