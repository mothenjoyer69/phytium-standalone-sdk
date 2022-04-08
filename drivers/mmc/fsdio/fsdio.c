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
 * FilePath: fsdio.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:48:59
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2021/12/2    init
 */

/***************************** Include Files *********************************/

#include "ft_io.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_types.h"

#include "cache.h"

#include "fsdio_hw.h"
#include "fsdio.h"
#include "fsdio_idma.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
static FError FSdioSetup(FSdio *instance_p);
static u32 FSdioMakeRawCmd(FSdioCmd *cmd_p);
static FError FSdioWaitCmdEnd(uintptr base_addr, FSdioCmd *cmd_p);
static FError FSdioWaitDatEnd(uintptr base_addr, FSdioCmd *cmd_p);
static FError FSdioTransferCmd(uintptr base_addr, FSdioCmd *cmd_p);
static FError FSdioTransferData(FSdio *instance_p, FSdioCmd *cmd_p);

/************************** Variable Definitions *****************************/

/*****************************************************************************/

/* 此文件主要为了完成用户对外接口，用户可以使用这些接口直接开始工作 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

/*
 * @name: FSdioCfgInitialize
 * @msg:  完成FSDIO驱动实例的初始化，使之可以使用
 * @param {FSdio *} instance_p FSDIO驱动控制数据
 * @param {const FSdioConfig *} input_config_p FSDIO驱动配置数据(输入)
 * @return 驱动初始化的错误码信息，FSDIO_SUCCESS 表示初始化成功，其它返回值表示初始化失败
 */
FError FSdioCfgInitialize(FSdio *instance_p, const FSdioConfig *input_config_p)
{
	FASSERT(instance_p && input_config_p);
	FError ret = FSDIO_SUCCESS;

	if (FT_COMPONENT_IS_READY == instance_p->is_ready)
	{
		FSDIO_WARN("device is already initialized!!!");
	}

	FSdioDeInitialize(instance_p);
	instance_p->config = *input_config_p;

	/* reset the device */
	ret = FSdioSetup(instance_p);

	if (FSDIO_SUCCESS == ret)
	{
		instance_p->is_ready = FT_COMPONENT_IS_READY;
	}

	return ret;
}

/**
 * @name: FSdioDeInitialize
 * @msg: 完成FSDIO驱动实例去使能，清零实例数据
 * @return {*}
 * @param {FSdio} *instance_p FSDIO驱动控制数据
 */
void FSdioDeInitialize(FSdio *instance_p)
{
	FASSERT(instance_p);
	instance_p->is_ready = 0;
}

/**
 * @name: FSdioSetup
 * @msg: 设置FSDIO控制器
 * @return {FError} FSDIO_SUCCESS 表示设置成功，其它返回值表示设置失败
 * @param {FSdio} *instance_p FSDIO驱动控制数据
 */
static FError FSdioSetup(FSdio *instance_p)
{
	FASSERT(instance_p);
	uintptr base_addr = instance_p->config.base_addr;
	u32 reg_val;
	FError ret = FSDIO_SUCCESS;

	FSDIO_WRITE_REG(base_addr, FSDIO_REG_UHS_REG_OFFSET, FSDIO_UHS_REG_VOLT_180);                               /* select 3.3v */
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_PWREN_OFFSET, FSDIO_PWREN_ENABLE);                                     /* power on */
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_BUS_MODE_OFFSET, FSDIO_BUS_MODE_DE);                                   /* enable idma */
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_USE_INTERNAL_DMAC | FSDIO_CNTRL_INT_ENABLE); /* enable idma and global intr */

    reg_val = FSDIO_FIFOTH(FSDIO_FIFOTH_DMA_TRANS_128, 127, 128); /* 0x607f0080 */
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_FIFOTH_OFFSET, reg_val); /* set fifo */

    FSDIO_WRITE_REG(base_addr, FSDIO_REG_UHS_REG_EXT_OFFSET, 0x0);
    reg_val = FSDIO_UHS_CLK_DIV(5) | FSDIO_UHS_EXT_CLK_ENA;
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_UHS_REG_EXT_OFFSET, reg_val); /* set clk div and clk source */

	ret = FSdioWaitClkReady(base_addr, FSDIO_TIMEOUT);
	if (FSDIO_SUCCESS != ret)
		return ret;

    FSDIO_CLR_BITS(base_addr, FSDIO_REG_CLKENA_OFFSET, FSDIO_CLKENA_CCLK_ENABLE); /* disable clk */
    reg_val = FSDIO_CLK_DIV(0x7e, 0x7d, 0xfa); /* update clk div to set 400kHz clk */
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CLKDIV_OFFSET, reg_val);
    FSDIO_SET_BITS(base_addr, FSDIO_REG_CLKENA_OFFSET, FSDIO_CLKENA_CCLK_ENABLE); /* enable clk */	

	FSDIO_INFO("version is 0x%lx", FSDIO_READ_REG(base_addr, FSDIO_REG_VID_OFFSET));

	ret = FSdioResetCtrl(base_addr, FSDIO_CNTRL_CONTROLLER_RESET | FSDIO_CNTRL_FIFO_RESET | FSDIO_CNTRL_DMA_RESET, 
						FSDIO_TIMEOUT);
	if (FSDIO_SUCCESS != ret)
		return ret;

    FSDIO_SET_BITS(base_addr, FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_DMA_ENABLE);
    ret = FSdioResetIDma(base_addr, FSDIO_TIMEOUT);
    if (FSDIO_SUCCESS != ret)
        return ret;

	return ret;
}

static u32 FSdioMakeRawCmd(FSdioCmd *cmd_p)
{
	FASSERT(cmd_p);
	u32 raw_cmd = 0;

	raw_cmd |= FSDIO_CMD_INDX(cmd_p->cmdidx); /* append cmd opcode */

	if (cmd_p->flag & FSDIO_CMD_FLAG_NEED_STOP)
	{
		raw_cmd |= FSDIO_CMD_STOP_ABORT; /* stop abort cmd */
	}
	
	if (cmd_p->flag & FSDIO_CMD_FLAG_NEED_INIT)
	{
		raw_cmd |= FSDIO_CMD_INIT; /* init cmd */
	}

	if (cmd_p->flag & FSDIO_CMD_FLAG_EXP_RESP)
	{
		raw_cmd |= FSDIO_CMD_RESP_EXP; /* expect response */

		if (cmd_p->flag & FSDIO_CMD_FLAG_EXP_LONG_RESP)
		{
			raw_cmd |= FSDIO_CMD_RESP_LONG; /* expect 163-bits long response */
		}
	}

	if (cmd_p->flag & FSDIO_CMD_FLAG_NEED_RESP_CRC)
	{
		raw_cmd |= FSDIO_CMD_RESP_CRC; /* need crc for response */
	}

	raw_cmd |= FSDIO_CMD_USE_HOLD_REG;

	if (cmd_p->flag & FSDIO_CMD_FLAG_EXP_DATA)
	{
		raw_cmd |= FSDIO_CMD_DAT_EXP;

		if (cmd_p->flag & FSDIO_CMD_FLAG_WRITE_DATA)
		{
			raw_cmd |= FSDIO_CMD_DAT_WR; /* write data, otherwise read data */
		}

		FASSERT(cmd_p->data_p); /* expect no-NULL data buffer */

		if (cmd_p->flag & FSDIO_CMD_FLAG_NEED_AUTO_STOP)
		{
			raw_cmd |= FSDIO_CMD_SEND_AUTO_STOP;
		}
	}

	return raw_cmd;
}

static FError FSdioWaitCmdEnd(uintptr base_addr, FSdioCmd *cmd_p)
{
	FASSERT(cmd_p);
	u32 reg_val = 0x0;

	FError ret = FSdioWaitStatus(base_addr, FSDIO_TIMEOUT);
	if (FSDIO_SUCCESS == ret)
		return ret;

	if (cmd_p->flag & FSDIO_CMD_FLAG_EXP_RESP)
	{
		if (cmd_p->flag & FSDIO_CMD_FLAG_EXP_LONG_RESP)
		{
            cmd_p->response[0] = FSDIO_READ_REG(base_addr, FSDIO_REG_RESP0_OFFSET);
            cmd_p->response[1] = FSDIO_READ_REG(base_addr, FSDIO_REG_RESP1_OFFSET);
            cmd_p->response[2] = FSDIO_READ_REG(base_addr, FSDIO_REG_RESP2_OFFSET);
            cmd_p->response[3] = FSDIO_READ_REG(base_addr, FSDIO_REG_RESP3_OFFSET);			
		}
		else
		{
            cmd_p->response[0] = FSDIO_READ_REG(base_addr, FSDIO_REG_RESP0_OFFSET);
            cmd_p->response[1] = 0;
            cmd_p->response[2] = 0;
            cmd_p->response[3] = 0;			
		}
	}

    FSDIO_INFO("get cmd resp: 0x%x:0x%x:0x%x:0x%x",
               cmd_p->response[0],
               cmd_p->response[1],
               cmd_p->response[2],
               cmd_p->response[3]);

	return FSDIO_SUCCESS;
}

static FError FSdioWaitDatEnd(uintptr base_addr, FSdioCmd *cmd_p)
{
	FASSERT(cmd_p);
	const boolean read = (FSDIO_CMD_FLAG_READ_DATA == (cmd_p->flag | FSDIO_CMD_FLAG_READ_DATA));
	u32 reg_val = 0;
	FError ret = FSDIO_SUCCESS;

	/* wait data transfer status */
	ret = FSdioWaitStatus(base_addr, FSDIO_TIMEOUT);
	if (FSDIO_SUCCESS == ret)
		return ret;

	/* wait DMA status */
	ret = FSdioWaitDMAStatus(base_addr, FSDIO_TIMEOUT);

	return ret;
}

static FError FSdioTransferCmd(uintptr base_addr, FSdioCmd *cmd_p)
{
	FASSERT(cmd_p);
	u32 raw_cmd = FSdioMakeRawCmd(cmd_p);

    /* 清除状态寄存器 */
    FSDIO_W1C_BITS(base_addr, FSDIO_REG_RAW_INTS_OFFSET, FSDIO_INT_ALL);
    FSDIO_W1C_BITS(base_addr, FSDIO_REG_DMAC_STATUS_OFFSET, FSDIO_DMAC_STATUS_ALL);	

	/* 如果需要写数据但是卡处于写保护状态，返回错误 */
	if ((FALSE == FSdioCheckIfWriteProtected(base_addr)) && 
		(cmd_p->flag & FSDIO_CMD_FLAG_EXP_DATA) && 
		(cmd_p->flag & FSDIO_CMD_FLAG_WRITE_DATA))
	{
		FSDIO_ERROR("card not able to write !!! fsdio ctrl base 0x%x", base_addr);
		return FSDIO_ERR_CARD_CANNOT_WRITE;
	}

	return FSdioSendPrivateCmd(base_addr, raw_cmd, cmd_p->cmdarg);
}

static FError FSdioTransferData(FSdio *instance_p, FSdioCmd *cmd_p)
{
	FASSERT(instance_p && cmd_p && cmd_p->data_p);
	const boolean read = (FSDIO_CMD_FLAG_READ_DATA == (cmd_p->flag & FSDIO_CMD_FLAG_READ_DATA));
	uintptr base_addr = instance_p->config.base_addr;
	FSdioData *dat_p = cmd_p->data_p;
	u32 card_addr;
	u32 blk_cnt;
	FError ret = FSDIO_SUCCESS;

	if ((dat_p->datalen >= 4) && (dat_p->datalen % 4 != 0))
	{
		FSDIO_ERROR("invalid size: total = %d ", dat_p->datalen);
		return FSDIO_ERR_INVALID_BUF;
	}

	if (((uintptr)(dat_p->buf) % 4) != 0)
	{
		FSDIO_ERROR("buffer %p can not be used for DMA", dat_p->buf);
		return FSDIO_ERR_INVALID_BUF;
	}

	card_addr = cmd_p->cmdarg;
	blk_cnt = dat_p->blkcnt;
	if (dat_p->datalen % dat_p->blkcnt)
		blk_cnt++;

	FSDIO_INFO("card addr: 0x%x, blk cnt: %d, is read: %s",
               card_addr, blk_cnt, read ? "true" : "false");

	if (read)
	{
		if (cmd_p->flag & FSDIO_CMD_FLAG_ADTC)
		{
			ret = FSdioTransferCmd(base_addr, cmd_p);
			if (FSDIO_SUCCESS != ret)
				goto err_handle;
		}

		ret = FSdioResetIDmaTable(instance_p, dat_p->buf, dat_p->blksz, dat_p->blkcnt);
		if (FSDIO_SUCCESS != ret)
			goto err_handle;
	}
	else
	{
		FCacheDCacheInvalidateRange((uintptr)(dat_p->buf), dat_p->datalen);
		ret = FSdioResetIDmaTable(instance_p, dat_p->buf, dat_p->blksz, dat_p->blkcnt);
		if (FSDIO_SUCCESS != ret)
			goto err_handle;		
	}

	ret = FSdioWaitCmdEnd(base_addr, cmd_p);
	if (FSDIO_SUCCESS != ret)
		goto err_handle;

	ret = FSdioWaitDatEnd(base_addr, cmd_p);
	if (FSDIO_SUCCESS != ret)
		goto err_handle;

	/* invalidate read/write buf */
	FCacheDCacheInvalidateRange((uintptr)(dat_p->buf), dat_p->datalen);
err_handle:
	return ret;
}

FError FSdioTransfer(FSdio *instance_p, FSdioCmd *cmd_data_p)
{
	FASSERT(instance_p && cmd_data_p);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSDIO_SUCCESS;

	if (FALSE == FSdioCheckIfCardExists(base_addr))
	{
		FSDIO_ERROR("card not found !!! fsdio ctrl base 0x%x", base_addr);
		return FSDIO_ERR_CARD_NO_FOUND;
	}

	if (cmd_data_p->flag & FSDIO_CMD_FLAG_EXP_DATA)
	{
		/* transfer data */
		FSDIO_INFO("====DATA [%d] START: buf: %p=====", cmd_data_p->cmdidx, cmd_data_p->data_p);
		ret = FSdioTransferData(instance_p, cmd_data_p);
		if (FSDIO_SUCCESS != ret)
		{
			FSDIO_ERROR("start data 0x%x failed", cmd_data_p->cmdidx);
			return ret;
		}

		FSDIO_INFO("====DATA [%d] END 0x%x=====", cmd_data_p->cmdidx, ret);
	}
	else
	{
		/* transfer command */
		FSDIO_INFO("=====CMD [%d] START=====", cmd_data_p->cmdidx);
		ret = FSdioTransferCmd(base_addr, cmd_data_p);
		if (FSDIO_SUCCESS != ret)
		{
			FSDIO_ERROR("start cmd 0x%x failed", cmd_data_p->cmdidx);
			return ret;
		}

		ret = FSdioWaitCmdEnd(base_addr, cmd_data_p);
		if (FSDIO_SUCCESS != ret)
		{
			FSDIO_ERROR("wait cmd 0x%x failed", cmd_data_p->cmdidx);
			return ret;
		}		
		FSDIO_INFO("=====CMD [%d] END: 0x%x=====", cmd_data_p->cmdidx, ret);
	}

	return ret;
}