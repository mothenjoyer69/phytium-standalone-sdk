/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-17 16:07:31
 * @LastEditTime: 2021-06-29 11:48:58
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "early_uart.h"

volatile unsigned int *const UART0DR = (unsigned int *)0x10009000u;
volatile unsigned int *const UART0FR = (unsigned int *)0x10009018u;

void OutByte(s8 byte)
{
    while ((*UART0FR) & (1 << 5))
    {
    }
    *UART0DR = byte; /* Transmit char */
}

char GetByte(void)
{
    while ((*UART0FR) & (1 << 4))
    {
        
    }
    return *UART0DR & 0xff;
}