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
 * FilePath: fspim.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:08:32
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
#include "ft_debug.h"
#include "fspim_hw.h"
#include "fspim.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPIM"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)   FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

#define FSPIM_CALL_INTR_EVT_HANDLDER(instance_p, evt) \
	if (instance_p->evt_handler[evt])                 \
		instance_p->evt_handler[evt](instance_p, instance_p->evt_param[evt])

/************************** Function Prototypes ******************************/
static FError FSpimReset(FSpim *instance_p);

/************************** Variable Definitions *****************************/
static const char *FSPIM_ERROR_CODE_MSG[FSPIM_NUM_OF_ERR_CODE] =
{
	"FSPIM_SUCCESS : fspim success",
	"FSPIM_ERR_INVAL_STATE : fspim invalid state",
	"FSPIM_ERR_NOT_READY : fspim driver not ready",
	"FSPIM_ERR_INVAL_PARAM : fspim invalid input parameters",
	"FSPIM_ERR_BUS_BUSY : fspim bus is busy",
	"FSPIM_ERR_NOT_SUPPORT : fspim not support operation",
	"FSPIM_ERR_TIMEOUT : fspim wait timeout",
	"FSPIM_ERR_TRANS_FAIL : fspim data transfer failed",
};


/*****************************************************************************/

/* 此文件主要为了完成用户对外接口，用户可以使用这些接口直接开始工作 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

/*
 * @name: FSpimCfgInitialize
 * @msg:  Initializes a specific instance such that it is ready to be used.
 * @param {FSpim} *instance_p FSPIM驱动控制数据
 * @param {FSpimConfig} *config_p FSPIM驱动配置数据
 * @return 驱动初始化的错误码信息，FSPIM_SUCCESS 表示初始化成功，其它返回值表示初始化失败
 */
FError FSpimCfgInitialize(FSpim *instance_p, const FSpimConfig *input_config_p)
{
	FASSERT(instance_p && input_config_p);
	uintptr base_addr = instance_p->config.base_addr;

	FError ret = FSPIM_SUCCESS;
	/*
	* If the device is started, disallow the initialize and return a Status
	* indicating it is started.  This allows the user to de-initialize the device
	* and reinitialize, but prevents a user from inadvertently
	* initializing.
	*/
	if (FT_COMPONENT_IS_READY == instance_p->is_ready)
	{
		FSPIM_WARN("device is already initialized!!!");
	}

    /*
	* Set default values and configuration data, including setting the
	* callback handlers to stubs  so the system will not crash should the
	* application not assign its own callbacks.
	 */	
	FSpimDeInitialize(instance_p);
	instance_p->config = *input_config_p;

	/*
	* Reset the device.
	*/
	ret = FSpimReset(instance_p);
	if (FSPIM_SUCCESS == ret)
	{
		instance_p->is_ready = FT_COMPONENT_IS_READY;
	}

	return ret;
}

/**
 * @name: FSpimDeInitialize
 * @msg: DeInitialization function for the device instance
 * @return {*}
 * @param {FSpim} *instance_p FSPIM驱动控制数据
 */
void FSpimDeInitialize(FSpim *instance_p)
{
	FASSERT(instance_p);

	instance_p->is_ready = 0;
	memset(instance_p, 0, sizeof(*instance_p));

	return;
}

/**
 * @name: FSpimReset
 * @msg: 重置FSPIM控制器
 * @return {*}
 * @param {FSpim} *instance_p
 */
static FError FSpimReset(FSpim *instance_p)
{
	FASSERT(instance_p);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSPIM_SUCCESS;
	u32 reg_val;
	u32 fifo;

	/* 禁用SPI控制器 */
	FSpimSetEnable(base_addr, FALSE);

	/* 选择数据长度和帧格式 */
	reg_val = FSPIM_CTRL_R0_DFS(FSPIM_DEFAULT_DFS) |
			  FSPIM_CTRL_R0_FRF(FSPIM_DEFAULT_FRF) | 
			  FSPIM_CTRL_R0_CFS(FSPIM_DEFAULT_CFS) |
			  FSPIM_CTRL_R0_SLV_SRL(FSPIM_SRL_NORAML);
	FSpimSetCtrlR0(base_addr, reg_val);

	/* 选择串行时钟极性和相位 */
	FSpimSetCpha(base_addr, instance_p->config.cpha);
	FSpimSetCpol(base_addr, instance_p->config.cpol);

	/* 设置传输模式 */
	FSpimSetTransMode(base_addr, instance_p->config.trans_mode);

	/* 禁用slave */
	FSpimSetSlaveEnable(base_addr, FALSE);

	/* 禁用SPI 中断，设置slave设备 */
	FSpimMaskIrq(base_addr, 0xff);
	FSpimSelSlaveDev(base_addr, instance_p->config.slave_dev_id);

	/* 获取SPI RX/TX FIFO 深度 */
	if (0 == instance_p->config.tx_fifo_len)
	{
		fifo = FSpimGetTxFifoDepth(base_addr);
		instance_p->config.tx_fifo_len = ((fifo == 1) ? 0 : fifo);
		FSPIM_INFO("fifo %d tx_fifo_len %d", fifo, instance_p->config.tx_fifo_len);
	}

	ret = FSpimSetSpeed(base_addr, 
						instance_p->config.max_freq_hz);
	if (FSPIM_SUCCESS != ret)
		return ret;

	FSPIM_WRITE_REG32(base_addr, FSPIM_RX_SAMPLE_DLY_OFFSET, FSPIM_DEFAULT_RSD);

	/* 使能SPI控制器 */
	FSpimSetEnable(base_addr, TRUE);

	return ret;
}

/**
 * @name: FSpimTransOneByte
 * @msg: 通过SPI总线阻塞发送-接收一个字节
 * @return {*}
 * @param {FSpim} *instance_p
 * @param {u8} tx_dat
 * @param {u8} *rx_data_p
 */
static FError FSpimTransOneByte(FSpim *instance_p, u8 tx_dat, u8 *rx_data_p)
{
	FError ret = FSPIM_SUCCESS;
	uintptr base_addr = instance_p->config.base_addr;
	u8 data;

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

	ret = FSpimWaitTxFifoNotEmpty(base_addr);
	if (FSPIM_SUCCESS != ret)
		return ret;

	FSpimWriteData(base_addr, (u16)tx_dat);

	ret = FSpimWaitRxFifoEmpty(base_addr);
	if (FSPIM_SUCCESS != ret)
		return ret;

	data = (u8)FSpimReadData(base_addr);
	if (rx_data_p)
		*rx_data_p = data;

	return ret;
}

/**
 * @name: FSpimPollTransByByte
 * @msg: 按字节进行接收-发送
 * @return {*}
 * @param {FSpim} *instance_p
 */
static FError FSpimPollTransByByte(FSpim *instance_p)
{
	fsize_t xfer_len = instance_p->length;
	u8 *rx_buf = (u8 *)instance_p->rx_buff;
	const u8 *tx_buf = (const u8 *)instance_p->tx_buff;
	fsize_t loop;
	FError ret = FSPIM_SUCCESS;

	for (loop = 0; loop < xfer_len; loop++)
	{
		if (rx_buf && tx_buf)
		{
			ret = FSpimTransOneByte(instance_p, *tx_buf, rx_buf);
			tx_buf++;
			rx_buf++;
		}
		else if (tx_buf)
		{
			ret = FSpimTransOneByte(instance_p, *tx_buf, NULL);
			tx_buf++;
		}
		else
		{
			ret = FSpimTransOneByte(instance_p, 0xff, rx_buf);
			rx_buf++;
		}

		if (FSPIM_SUCCESS != ret)
			break;
	}

	return ret;
}

/**
 * @name: 
 * @msg: 
 * FSpim *instance_p, 驱动控制数据
 * const void *tx_buf, 写缓冲区，可以为空，为空时表示只关注读数据，此时驱动会发送0xff读数据
 * fsize_t tx_size, 写缓冲区字节数，写缓冲区为空时等于0
 * void *rx_buf, 读缓冲区, 可以为空，为空时表示值关注写数据，此时SPI总线上返回的数据会被抛弃
 * fsize_t rx_size, 读缓冲区字节数，读缓冲区为空时等于0
 * - 使用此函数前需要确保FSPIM驱动初始化成功
 * - 从函数不会使用中断，会安装TX FIFO的深度进行传输，每次发送填满TX FIFO后触发发送/接收动作
 * @return {*}
 */
FError FSpimTransferPollByte(FSpim *instance_p, const void *tx_buf, fsize_t tx_size, 
                             void *rx_buf, fsize_t rx_size)
{
	FASSERT(instance_p);
	FError ret = FSPIM_SUCCESS;

	if ((tx_size > 0) && tx_buf)
	{
		/* send data */
		instance_p->tx_buff = tx_buf;
		instance_p->rx_buff = NULL;
		instance_p->length = tx_size;
		ret = FSpimPollTransByByte(instance_p);
		if (FSPIM_SUCCESS != ret)
			return ret;
	}

	if ((rx_size > 0) && rx_buf)
	{
		/* recv data */
		instance_p->tx_buff = NULL;
		instance_p->rx_buff = rx_buf;
		instance_p->length = rx_size;
		ret = FSpimPollTransByByte(instance_p);		
	}

	return ret;
}

/**
 * @name: FSpimGetTxRound
 * @msg: 计算当前FIFO支持的发送字节数
 * @return {*}
 * @param {FSpim} *instance_p
 */
static fsize_t FSpimGetTxRound(FSpim *instance_p)
{
	fsize_t data_width = instance_p->config.n_bytes;
	uintptr base_addr = instance_p->config.base_addr;
	fsize_t tx_left_round, tx_fifo_room, rx_tx_gap;

	tx_left_round = (fsize_t)(instance_p->tx_buff_end - instance_p->tx_buff) / data_width;
	tx_fifo_room = instance_p->config.tx_fifo_len - 
					FSpimGetTxFifoLevel(base_addr);
	rx_tx_gap = ((fsize_t)(instance_p->rx_buff_end - instance_p->rx_buff) - 
					(fsize_t)(instance_p->tx_buff_end - instance_p->tx_buff)) / data_width;

	return min3(tx_left_round, 
				tx_fifo_room, 
				((fsize_t)(instance_p->config.tx_fifo_len) - rx_tx_gap));
}

/**
 * @name: FSpimFifoTx
 * @msg: 利用Fifo进行发送
 * @return {*}
 * @param {FSpim} *instance_p
 */
void FSpimFifoTx(FSpim *instance_p)
{
	FASSERT(instance_p);
	fsize_t tx_round = FSpimGetTxRound(instance_p);
	uintptr base_addr = instance_p->config.base_addr;
	u32 data_width = instance_p->config.n_bytes;
	u16 data = 0xff;

	while (tx_round)
	{
		if (instance_p->tx_buff_end - instance_p->length)
		{
			if (FSPIM_1_BYTE == data_width)
			{
				/*
				* Data Transfer Width is Byte (8 bit).
				*/			
				data = *(u8 *)(instance_p->tx_buff);
			}
			else if (FSPIM_2_BYTE == data_width)
			{
				/*
				* Data Transfer Width is Half Word (16 bit).
				*/
				data = *(u16 *)(instance_p->tx_buff);
			}
			else
			{
				FASSERT(0);
			}			
		}

		FSpimWriteData(base_addr, data);
		instance_p->tx_buff += data_width;
		tx_round--;
	}
}

/**
 * @name: FSpimGetRxRound
 * @msg: 获取当前Fifo支持的接收字节数
 * @return {*}
 * @param {FSpim} *instance_p
 */
static fsize_t FSpimGetRxRound(FSpim *instance_p)
{
	fsize_t data_width = instance_p->config.n_bytes;
	uintptr base_addr = instance_p->config.base_addr;

	fsize_t rx_left_round = (fsize_t)(instance_p->rx_buff_end - instance_p->rx_buff) / data_width;
	
	return min(rx_left_round, (fsize_t)FSpimGetRxFifoLevel(base_addr));
}

/**
 * @name: FSpimFifoRx
 * @msg: 利用Fifo进行接收
 * @return {*}
 * @param {FSpim} *instance_p
 */
void FSpimFifoRx(FSpim *instance_p)
{
	FASSERT(instance_p);
	fsize_t rx_round = FSpimGetRxRound(instance_p);
	uintptr base_addr = instance_p->config.base_addr;
	u32 data_width = instance_p->config.n_bytes;
	u16 data;

	while (rx_round)
	{
		data = FSpimReadData(base_addr);
		if ((fsize_t)(instance_p->rx_buff_end - instance_p->length))
		{
			if (FSPIM_1_BYTE == data_width)
			{
				/*
				* Data Transfer Width is Byte (8 bit).
				*/
				*(u8 *)(instance_p->rx_buff) = (u8)data;
			}
			else if (FSPIM_2_BYTE == data_width)
			{
				/*
				* Data Transfer Width is Half Word (16 bit).
				*/
				*(u16 *)(instance_p->rx_buff) = (u16)data;
			}
			else
			{
				FASSERT(0);
			}

		}

		instance_p->rx_buff += data_width;
		rx_round--;
	}
}

/**
 * @name: FSpimTransferPollFifo
 * @msg: 先发送后接收数据 (阻塞处理)，利用Fifo进行处理
 * @return {*} 错误码信息
 * @param {FSpim} *instance_p 驱动控制数据
 * @param {void} *tx_buf 写缓冲区，可以为空，为空时表示只关注读数据，此时驱动会发送0xff读数据
 * @param {void} *rx_buf 读缓冲区, 可以为空，为空时表示值关注写数据，此时SPI总线上返回的数据会被抛弃
 * @param {fsize_t} len 进行传输的长度，如果tx_buf或者rx_buf不为空，则两个buf的长度必须为len
	- 使用此函数前需要确保FSPIM驱动初始化成功
	- 从函数不会使用中断，会按照TX FIFO的深度进行传输，每次发送填满TX FIFO后触发发送/接收动作
 */
FError FSpimTransferPollFifo(FSpim *instance_p, const void *tx_buf, void *rx_buf, fsize_t len)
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
	instance_p->tx_buff_end = tx_buf + len;
	instance_p->rx_buff = rx_buf;
	instance_p->rx_buff_end = rx_buf + len;

	FSpimSetEnable(base_addr, TRUE);

	do
	{
		FSpimFifoTx(instance_p);
		FSpimFifoRx(instance_p);
	} while (instance_p->rx_buff_end > instance_p->rx_buff);

	instance_p->is_busy = FALSE;

	return FSPIM_SUCCESS;
}

/**
 * @name: FSpimErrorToMessage
 * @msg: 获取FSPIM模块错误码对应的错误信息
 * @return {const char *}, 错误码信息，NULL表示失败
 * @param {FError} error, FSPIM输入错误码
 */
const char *FSpimErrorToMessage(FError error)
{
	const char *msg = NULL;
	if (FSPIM_SUCCESS != error && (FSPIM_ERR_CODE_PREFIX != error & (FT_ERRCODE_SYS_MODULE_MASK | FT_ERRCODE_SUB_MODULE_MASK)) )
	{
		/* if input error do not belong to this module */
		return msg;
	}
	u32 index = error & FT_ERRCODE_TAIL_VALUE_MASK;

	if (index < FSPIM_NUM_OF_ERR_CODE)
	{
		msg = FSPIM_ERROR_CODE_MSG[index];
	}

	return msg;
}

/**
 * @name: FSpimInterruptHandler
 * @msg: SPIM中断处理函数
 * @return {*}
 * @param {s32} vector，中断向量号，此处不关心此参数
 * @param {void} *param, 中断输入参数, 指向FSPIM的驱动控制实例
 */
void FSpimInterruptHandler(s32 vector, void *param)
{
    FASSERT(param);
    FSpim *instance_p = (FSpim *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 intr_status = FSPIM_RIS_R_ALL_BITS & FSPIM_READ_REG32(base_addr, FSPIM_RIS_R_OFFSET);

	if (0 == intr_status)
	{
		return;
	}

	if ((FSPIM_RIS_R_TXOIR | FSPIM_RIS_R_RXOIR | FSPIM_RIS_R_RXUIR) & intr_status)
	{
		FSPIM_WARN("Fifo overflow or underflow");
		return;
	}

	FSpimFifoRx(instance_p);

	if (instance_p->rx_buff_end == instance_p->rx_buff)
	{
		FSpimMaskIrq(base_addr, FSPIM_IMR_TXEIS);
		FSPIM_CALL_INTR_EVT_HANDLDER(instance_p, FSPIM_INTR_EVT_RX_DONE);
		return;
	}

	if (FSPIM_RIS_R_TXEIR & intr_status)
	{
		FSpimMaskIrq(base_addr, FSPIM_IMR_TXEIS);
		FSpimFifoTx(instance_p);
		FSpimUmaskIrq(base_addr, FSPIM_IMR_TXEIS);
	}

	return;
}