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
 * FilePath: fspim_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:08:10
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include <string.h>
#include "ft_io.h"
#include "ft_error_code.h"
#include "ft_types.h"
#include "ft_assert.h"
#include "ft_debug.h"
#include "fspim_hw.h"
#include "fspim.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
/* be very careful to use print log in intrrupt handler */
#define FSPIM_DEBUG_TAG "SPIM-INTR"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)    FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
extern void FSpimFifoTx(FSpim *instance_p);
extern void FSpimFifoRx(FSpim *instance_p);

/************************** Variable Definitions *****************************/

/*****************************************************************************/

/**
 * @name: FSpimTransferIntrrupt
 * @msg: 先发送后接收数据 (中断处理)，利用Fifo进行处理 
 * @return {*}
 * @param {FSpim} *instance_p 驱动控制数据
 * @param {void} *tx_buf 写缓冲区
 * @param {void} *rx_buf 读缓冲区
 * @param {fsize_t} len 读写缓冲区长度 （必须相等）
 */
FError FSpimTransferIntrrupt(FSpim *instance_p, const void *tx_buf, void *rx_buf, fsize_t len)
{
	FASSERT(instance_p);
	u32 reg_val;
	uintptr base_addr = instance_p->config.base_addr;
	u32 data_width = instance_p->config.n_bytes;
	u32 tx_level;

	if (FT_COMPONENT_IS_READY != instance_p->is_ready)
	{
		FSPIM_ERROR("device is already initialized!!!");
		return FSPIM_ERR_NOT_READY;
	}

	if (TRUE == instance_p->is_busy)
	{
		FSPIM_ERROR("device is busy!!!");
		return FSPIM_ERR_BUS_BUSY;	
	}

	FSpimSetEnable(base_addr, FALSE);

	reg_val = FSpimGetCtrlR0(base_addr);

	reg_val &= ~FSPIM_CTRL_R0_DFS_MASK;
	reg_val = FSPIM_CTRL_R0_DFS((data_width << 3) - 1);

	reg_val &= ~FSPIM_CTRL_R0_TMOD_MASK;
	if (tx_buf && rx_buf)
		reg_val |= FSPIM_CTRL_R0_TMOD(FSPIM_TMOD_RX_TX);
    else if (rx_buf)
        reg_val |= FSPIM_CTRL_R0_TMOD(FSPIM_TMOD_RX_ONLY);
    else
        reg_val |= FSPIM_CTRL_R0_TMOD(FSPIM_TMOD_RX_TX);

	FSpimSetCtrlR0(base_addr, reg_val);

	FSpimMaskIrq(base_addr, 0xff);

	instance_p->is_busy = TRUE;
	instance_p->length = len;
	instance_p->tx_buff = tx_buf;
	instance_p->tx_buff_end = instance_p->tx_buff + len;
	instance_p->rx_buff = rx_buf;
	instance_p->rx_buff_end = instance_p->rx_buff + len;

	tx_level = min(instance_p->config.tx_fifo_len / 2, instance_p->length / data_width);
	FSpimSetTxFifoThreshold(base_addr, tx_level);
	FSpimUmaskIrq(base_addr, FSPIM_IMR_TXEIS | FSPIM_IMR_TXOIS | FSPIM_IMR_RXUIS | FSPIM_IMR_RXOIS);

	FSpimSetEnable(base_addr, TRUE);
	instance_p->is_busy = FALSE;

	return FSPIM_SUCCESS;
}

/**
 * @name: FSpimRegisterIntrruptHandler
 * @msg: 注册FSPIM中断事件处理函数
 * @return {*}
 * @param {FI2c} *instance_p
 * @param {u32} evt
 * @param {FI2cEvtHandler} handler
 */
void FSpimRegisterIntrruptHandler(FSpim *instance_p, u32 evt, FSpimEvtHandler handler, void *param)
{
	FASSERT(instance_p && evt < FSPIM_INTR_EVT_NUM);
	instance_p->evt_handler[evt] = handler;
	instance_p->evt_param[evt] = param;
}