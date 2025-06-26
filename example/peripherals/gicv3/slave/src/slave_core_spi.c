/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: slave_core_spi.c
 * Date: 2023-04-26 08:37:22
 * LastEditTime: 2022-04-27 11:00:53
 * Description:  This file is for slave core spi functions.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   liqiaozhong   2023/4/27    first commit and add spi, sgi, spi functions
 */

#include <stdio.h>
#include <string.h>

#include "fpl011.h"
#include "finterrupt.h"
#include "fparameters.h"
#include "fcache.h"
#include "fmmu.h"
#include "fcache.h"

#include "gic_common.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static u32 *share_flg_pointor;
static u8 *share_recv_buffer;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
FPl011 *uart_p = (FPl011 *)FGIC_SPI_UART_INSTANCE_ADDRESS;

static void SlaveCoreSpiHandler(s32 vector, void *param)
{
    FPl011 *uart_p = (FPl011 *)param;
    u32 reg_value = 0;
    u32 recv_cnt = 0;
    FASSERT(uart_p != NULL);
    FASSERT(uart_p->is_ready == FT_COMPONENT_IS_READY);
    FCacheDCacheInvalidateRange((intptr)uart_p, sizeof(FPl011));
    reg_value = FUART_READREG32(uart_p->config.base_address, FPL011IMSC_OFFSET);
    reg_value &= FUART_READREG32(uart_p->config.base_address, FPL011MIS_OFFSET);

    if ((reg_value & ((u32)FPL011MIS_RTMIS)) != (u32)0)
    {
        /* Received Timeout interrupt */
        recv_cnt = FPl011Receive(uart_p, share_recv_buffer, SHARE_BUFFER_DATA_OFFSET);
    }

    if ((reg_value & ((u32)FPL011MIS_RXMIS)) != (u32)0)
    {
        /* Received data interrupt */
        recv_cnt += FPl011Receive(uart_p, share_recv_buffer, SHARE_BUFFER_DATA_OFFSET);
    }

    if (recv_cnt != 0)
    {
        for (size_t i = 0; i < recv_cnt; i++)
        {
            FGIC_INFO("Slave get byte %c.", share_recv_buffer[i]);
        }

        *share_flg_pointor   = SHARE_BUFFER_FLG_FROM_SLAVE;
    }

    /* Clear the interrupt status. */
    FUART_WRITEREG32(uart_p->config.base_address, FPL011ICR_OFFSET, reg_value);
}

void SlaveCoreSpiEarlyInit(void)
{
    FGicV3TestInit();
    share_flg_pointor = (u32 *)SHARE_BUFFER_BASE;
    share_recv_buffer = (u8 *)(SHARE_BUFFER_BASE + SHARE_BUFFER_DATA_OFFSET);
    InterruptInstall(FGIC_SPI_UART_IRQ_VECTOR, SlaveCoreSpiHandler, uart_p, "slave_uart");
}
