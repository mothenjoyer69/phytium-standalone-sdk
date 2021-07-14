/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-22 10:23:24
 * @LastEditTime: 2021-07-01 18:03:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "pl011_uart.h"
#include "interrupt.h"
#include "gicv3_cpuif.h"
#include "interrupt.h"
#include "stdio.h"
#include "string.h"

Pl011 pl011_obj;

volatile u64 get_uart_rx_flg = 0;
volatile u8 set_irq_priority = 0;
u8 get_byte;

static void FtFreeUartCallback(void *args, u32 event, u32 event_data)
{
    get_uart_rx_flg = 1;
    // printf("%x %x \r\n", set_irq_priority, getRunningPriority());
    get_byte = Pl011BlockReceive(&pl011_obj);
    Pl011IrqClearReciveTimeOut(&pl011_obj);
}

static void FtFreertosUartIrq(s32 vector, void *param)
{
    Pl011InterruptHandler(param);
}

void Uart1Init(void)
{
    Pl011CfgInitialize(&pl011_obj, Pl011LookupConfig(1));
    Pl011SetHandler(&pl011_obj, FtFreeUartCallback, NULL);
    InterruptSetPriority(pl011_obj.config.irq_num, set_irq_priority);
    InterruptInstall(pl011_obj.config.irq_num, FtFreertosUartIrq, &pl011_obj, "uart1");
    InterruptUmask(pl011_obj.config.irq_num);
    Pl011SetOptions(&pl011_obj, FUART_OPTION_UARTEN | FUART_OPTION_RXEN | FUART_OPTION_TXEN | FUART_OPTION_FIFOEN);
    Pl011IrqEnableReciveTimeOut(&pl011_obj);
}

void Uart1TestIrq(void)
{
    char temp_buffer[] = "0123456789abcdefghijklnmopqrstuvwxyz";
    while (1)
    {
        while (get_uart_rx_flg == 0)
            ;
        Pl011Send(&pl011_obj, temp_buffer, strlen(temp_buffer));
        get_uart_rx_flg = 0;
        Pl011IrqEnableReciveTimeOut(&pl011_obj);
    }
}
