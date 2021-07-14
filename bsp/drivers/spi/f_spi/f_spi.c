/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-13 16:48:42
 * @LastEditTime: 2021-07-14 09:05:01
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */
#include "f_spi.h"
#include "f_spi_hw.h"
#include "kernel.h"

static _INLINE u32 TxMax(FSpi *instance_p)
{
    FT_ASSERTVOID(instance_p != NULL);
    FSpiConfig *config_p;
    u32 tx_left, tx_room, rxtx_gap;
    config_p = &instance_p->config;
    tx_left = ((fsize_t)instance_p->send_buffer_end_p - (fsize_t)instance_p->send_buffer_p) / instance_p->buffer_number;
    tx_room = config_p->tx_fifo_len - F_SPI_READREG32(config_p->base_address, F_SPI_TXFL_R_OFFSET);
    rxtx_gap = (((fsize_t)instance_p->recv_buffer_end_p - (fsize_t)instance_p->recv_buffer_p) - ((fsize_t)instance_p->send_buffer_end_p - (fsize_t)instance_p->send_buffer_p)) / instance_p->buffer_number;
    return min3(tx_left, tx_room, (u32)(config_p->tx_fifo_len - rxtx_gap));
}

static _INLINE u32 RxMax(FSpi *instance_p)
{
    FT_ASSERTVOID(instance_p != NULL);
    FSpiConfig *config_p;
    u32 rx_left;
    config_p = &instance_p->config;
    rx_left = ((fsize_t)instance_p->recv_buffer_end_p - (fsize_t)instance_p->recv_buffer_p) / instance_p->buffer_number;

    return min(rx_left, F_SPI_READREG32(config_p->base_address, F_SPI_RXFL_R_OFFSET));
}

static void FSpiWrite(FSpi *instance_p, void *data, fsize_t len)
{
    FT_ASSERTVOID(instance_p != NULL);
    FT_ASSERTVOID(instance_p->is_ready == FT_COMPONENT_IS_READLY);
    FSpiConfig *config_p;
    u32 max;
    u16 txw = 0;
    config_p = &instance_p->config;
    max = TxMax(instance_p);

    while (max--)
    {
        //if send_buffer_p is null , Can't use this pointer
        if ((fsize_t)instance_p->send_buffer_end_p - instance_p->length)
        {
            if (instance_p->buffer_number == 1)
            {
                txw = *(u8 *)(instance_p->send_buffer_p);
            }
            else if (instance_p->buffer_number == 2)
            {
                txw = *(u16 *)(instance_p->send_buffer_p);
            }
            else
            {
                txw = *(u8 *)(instance_p->send_buffer_p);
            }
        }

        F_SPI_WRITEREG32(config_p->base_address, F_SPI_D_R_OFFSET, txw);
        (fsize_t) instance_p->send_buffer_p += instance_p->buffer_number;
    }
}

static void FSpiRead(FSpi *instance_p, void *data, fsize_t len)
{
    FT_ASSERTVOID(instance_p != NULL);
    FT_ASSERTVOID(instance_p->is_ready == FT_COMPONENT_IS_READLY);
    FSpiConfig *config_p;
    u32 max;
    u16 rxw = 0;
    config_p = &instance_p->config;

    while (max--)
    {
        rxw = F_SPI_READREG32(config_p->base_address, F_SPI_D_R_OFFSET);
        if ((fsize_t)instance_p->recv_buffer_end_p - instance_p->length)
        {
            if (instance_p->buffer_number == 1)
            {
                *(u8 *)instance_p->recv_buffer_p = rxw;
            }
            else if (instance_p->buffer_number == 2)
            {
                *(u16 *)instance_p->recv_buffer_p = rxw;
            }
            else
            {
                *(u8 *)instance_p->recv_buffer_p = rxw;
            }
        }
        (fsize_t) instance_p->recv_buffer_p += instance_p->buffer_number;
    }
}
