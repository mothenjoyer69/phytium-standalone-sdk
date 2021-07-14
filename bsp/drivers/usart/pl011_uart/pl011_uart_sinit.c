/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-04-07 09:53:07
 * @LastEditTime: 2021-04-07 13:44:56
 * @Description:  This files is for uart static init
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "pl011_uart.h"
#include "parameters.h"

extern Pl011Config Pl011ConfigTable[FT_UART_NUM];

/**
 * @name: Ft_Uart_LookupConfig
 * @msg:  获取串口的基本配置
 * @param {u16} instance_id FT_UARTX_ID
 * @return {*}
 */
Pl011Config *Pl011LookupConfig(u32 instance_id)
{
    Pl011Config *CfgPtr = NULL;
    u32 Index;

    for (Index = 0; Index < (u32)FT_UART_NUM; Index++)
    {
        if (Pl011ConfigTable[Index].instance_id == instance_id)
        {
            CfgPtr = &Pl011ConfigTable[Index];
            break;
        }
    }

    return (Pl011Config *)CfgPtr;
}
