/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-04-07 09:53:07
 * @LastEditTime: 2021-04-07 13:42:30
 * @Description:  This files is for uart config
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "pl011_uart.h"
#include "parameters.h"

Pl011Config Pl011ConfigTable[FT_UART_NUM] = {
    {FT_UART0_ID,
     FT_UART0_BASE_ADDR,
     FT_UART0_CLK_FREQ_HZ,
     FT_UART0_IRQ_NUM},
    {FT_UART1_ID,
     FT_UART1_BASE_ADDR,
     FT_UART1_CLK_FREQ_HZ,
     FT_UART1_IRQ_NUM},
    {FT_UART2_ID,
     FT_UART2_BASE_ADDR,
     FT_UART2_CLK_FREQ_HZ,
     FT_UART2_IRQ_NUM},
    {FT_UART3_ID,
     FT_UART3_BASE_ADDR,
     FT_UART3_CLK_FREQ_HZ,
     FT_UART3_IRQ_NUM}};
