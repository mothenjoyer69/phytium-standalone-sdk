/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-30 09:00:59
 * @LastEditTime: 2021-09-06 14:56:34
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
#include "../shell_port.h"
// #include "gicv3.h"
#include "interrupt.h"
#include "pl011_uart.h"
#include "pl011_uart_hw.h"

static Pl011 serial;
volatile boolean shell_rx_data = FALSE;

/**
 * @brief 用户shell写
 *
 * @param data 数据
 */
void LSUserShellWrite(char data)
{
    Pl011BlockSend(&serial, &data, 1);
}

/**
 * @brief 用户shell读
 *
 * @param data 数据
 * @return char 状态
 */
signed char LSUserShellRead(char *data)
{
    *data = Pl011BlockReceive(&serial);
    return 0;
}

static void LSUartIrqHandler(s32 vector, void *param)
{
    Pl011InterruptHandler(param);
}

static void LSUartIrqCallback(void *args, u32 event, u32 event_data)
{
    shell_rx_data = TRUE;
    Pl011IrqClearReciveTimeOut(&serial);
}

void LSSerialConfig()
{
    s32 ret = FT_SUCCESS;
    Pl011Config *config_p = &serial.config;
    memset(&serial, 0, sizeof(serial));

    /* 初始化PL011 */
    ret = Pl011CfgInitialize(&serial, Pl011LookupConfig(FT_UART1_ID));
    FT_ASSERTVOID(FT_SUCCESS == ret);

    Pl011SetHandler(&serial, LSUartIrqCallback, NULL);
    InterruptSetPriority(config_p->irq_num, 0);
    InterruptInstall(config_p->irq_num, LSUartIrqHandler, &serial, "Little-Shell-Uart");
    InterruptUmask(config_p->irq_num);
    Pl011SetOptions(&serial, FUART_OPTION_UARTEN | FUART_OPTION_RXEN | FUART_OPTION_TXEN | FUART_OPTION_FIFOEN );
    Pl011IrqEnableReciveTimeOut(&serial);
    
    return;
}

void LSSerialWaitLoop()
{
    char data;
    
    while (TRUE)
    {
        while (FALSE == shell_rx_data)
        {

        }

        data = Pl011BlockReceive(&serial);
        InterruptMask(serial.config.irq_num);
        shellHandler(&shell, data);
        shell_rx_data = FALSE;
        InterruptUmask(serial.config.irq_num);
        Pl011IrqEnableReciveTimeOut(&serial);
    }
}