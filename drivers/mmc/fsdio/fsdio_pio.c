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
 * FilePath: fsdio_pio.c
 * Date: 2022-06-01 14:21:47
 * LastEditTime: 2022-06-01 14:21:47
 * Description:  This files is for PIO transfer related function implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1   zhugengyu  2022/6/6     modify according to tech manual.
 */
/***************************** Include Files *********************************/

#include "ft_io.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_types.h"

#include "cache.h"

#include "fsdio_hw.h"
#include "fsdio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-PIO"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
extern FError FSdioTransferCmd(FSdio *const instance_p, FSdioCmdData *const cmd_data_p);
extern void FSdioCheckRawInts(FSdio *const instance_p, u32 raw_status);

/*****************************************************************************/
/**
 * @name: FSdioPIOWriteData
 * @msg: Write data to fifo
 * @return {FError} FSDIO_SUCCESS if write success
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioData} *data_p, contents of transfer data
 */
static FError FSdioPIOWriteData(FSdio *const instance_p, FSdioData *data_p)
{
    FASSERT(data_p);
    FError ret = FSDIO_SUCCESS;
    u32 loop;
    uintptr base_addr = instance_p->config.base_addr;
    const u32 wr_times = data_p->datalen / 4; /* u8 --> u32 */
    u32 *wr_buf = (u32 *)data_p->buf;

    /* NON_DMA模式读写，建议每次读写数据量不超过2KB */
    if (data_p->datalen > (SZ_1K * 2))
    {
        FSDIO_ERROR("Fifo do not support write more than 2Kb");
        return FSDIO_ERR_NOT_SUPPORT;
    }

    if (data_p->datalen % FSDIO_DEFAULT_BLOCK_SZ)
    {
        FSDIO_ERROR("Fifo only support 512 write");
        return FSDIO_ERR_NOT_SUPPORT;        
    }

    /* 向Fifo写入数据 */
    FSDIO_WRITE_REG(base_addr, FSDIO_CMD_OFFSET, FSDIO_CMD_DAT_WRITE);
    for (loop = 0; loop < wr_times; loop++)
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_DATA_OFFSET, wr_buf[loop]);
    }

    return ret;
}

/**
 * @name: FSdioPIOReadData
 * @msg: Read data from fifo
 * @return {FError} FSDIO_SUCCESS if read success
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioData} *data_p, contents of transfer data
 */
static FError FSdioPIOReadData(FSdio *const instance_p, FSdioData *data_p)
{
    FASSERT(data_p);
    FError ret = FSDIO_SUCCESS;
    u32 loop;
    uintptr base_addr = instance_p->config.base_addr;
    const u32 min_rd_times = FSDIO_DEFAULT_BLOCK_SZ / 4;
    const u32 buf_rd_times = data_p->datalen / 4; /* u8 --> u32 */
    const u32 rd_times = max(min_rd_times, buf_rd_times);
    u32 *rd_buf = (u32 *)data_p->buf;

    /* NON_DMA模式读写，建议每次读写数据量不超过2KB */
    if (data_p->datalen > (SZ_1K * 2))
    {
        FSDIO_ERROR("Fifo do not support read more than 2Kb");
        return FSDIO_ERR_NOT_SUPPORT;
    }

    /* 从Fifo读入数据 */
    FSDIO_INFO("start fifo read");
    for (loop = 0; loop < rd_times; loop++)
    {
        /* 至少读512个字节，如果不需要获取512字节，多余的字节丢弃 */
        if (loop < buf_rd_times)
        {
            rd_buf[loop] = FSDIO_READ_REG(base_addr, FSDIO_DATA_OFFSET);
        }
        else
        {
            FSDIO_READ_REG(base_addr, FSDIO_DATA_OFFSET); /* 丢弃多余字节 */
        }
    }

    return ret;
}

/**
 * @name: FSdioPIOTransfer
 * @msg: Start command and data transfer in PIO mode
 * @return {FError} FSDIO_SUCCESS if transfer success, otherwise failed
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioCmdData} *cmd_data_p, contents of transfer command and data
 */
FError FSdioPIOTransfer(FSdio *const instance_p, FSdioCmdData *const cmd_data_p)
{
    FASSERT(instance_p);
    FASSERT(cmd_data_p);
    FError ret = FSDIO_SUCCESS;
    const boolean read = cmd_data_p->flag & FSDIO_CMD_FLAG_READ_DATA;
    uintptr base_addr = instance_p->config.base_addr;

    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
	{
		FSDIO_ERROR("device is not yet initialized!!!");
        return FSDIO_ERR_NOT_INIT;
    }

    if (FSDIO_PIO_TRANS_MODE != instance_p->config.trans_mode)
    {
        FSDIO_ERROR("device is not configure in PIO transfer mode");
        return FSDIO_ERR_INVALID_STATE;
    }

    if (FALSE == FSdioCheckIfCardExists(base_addr))
    {
        FSDIO_ERROR("card not detected !!!");
        return FSDIO_ERR_NO_CARD;
    }

    if (NULL != cmd_data_p->data_p) 
    {
        /* 设置传输长度和块大小 */
        FSdioSetTransBytes(base_addr, cmd_data_p->data_p->datalen);
        FSdioSetBlockSize(base_addr, cmd_data_p->data_p->blksz);

        if (FALSE == read) /* 如果需要写卡，在发命令之前写 */
        {
            /* 保证写DMA缓冲区的Cache与DDR内容一致 */
            FCacheDCacheInvalidateRange((uintptr)cmd_data_p->data_p->buf, 
                                                cmd_data_p->data_p->datalen); 

            ret = FSdioPIOWriteData(instance_p, cmd_data_p->data_p);            
        }
    }

    if (FSDIO_SUCCESS != ret)
    {
        /* 发送命令 */
        ret = FSdioTransferCmd(instance_p, cmd_data_p);        
    }

    return ret;
}

/**
 * @name: FSdioPollWaitPIOEnd
 * @msg: Wait PIO transfer finished by poll
 * @return {FError} FSDIO_SUCCESS if wait success, otherwise wait failed
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioCmdData} *cmd_data_p, contents of transfer command and data
 * @param {FSdioRelaxHandler} relax, handler of relax when wait busy
 */
FError FSdioPollWaitPIOEnd(FSdio *const instance_p, FSdioCmdData *const cmd_data_p, FSdioRelaxHandler relax)
{
    FASSERT(instance_p);
    FASSERT(cmd_data_p);
    FError ret = FSDIO_SUCCESS;
    u32 loop;
    u32 reg_val;
    int delay;
    const boolean read = cmd_data_p->flag & FSDIO_CMD_FLAG_READ_DATA;
    uintptr base_addr = instance_p->config.base_addr;

    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
	{
		FSDIO_ERROR("device is not yet initialized!!!");
        return FSDIO_ERR_NOT_INIT;
    }

    if (FSDIO_PIO_TRANS_MODE != instance_p->config.trans_mode)
    {
        FSDIO_ERROR("device is not configure in PIO transfer mode");
        return FSDIO_ERR_INVALID_STATE;
    }

    /* 等待命令传输完成或者超时 */
    FSDIO_INFO("wait for PIO cmd to finish ...");
    delay = 5000;
    do
    {
        reg_val = FSdioGetRawStatus(base_addr);
        if (relax)
            relax();
    } while (!(FSDIO_INT_CMD_BIT & reg_val) && (--delay > 0));
    
    if (!(FSDIO_INT_CMD_BIT & reg_val) && (delay <= 0))
    {
        FSDIO_ERROR("wait cmd done timeout, raw ints: 0x%x", reg_val);
        FSdioCheckRawInts(instance_p, reg_val);
        return FSDIO_ERR_CMD_TIMEOUT;
    }

    /* 如果需要读卡数据，在命令完成之后读 */
    if ((NULL != cmd_data_p->data_p) && (read)) 
    {
        /* 等待数据传输完成或者传输超时 */
        FSDIO_INFO("wait for PIO data to read ...");
        delay = FSDIO_TIMEOUT;
        do
        {
            reg_val = FSdioGetRawStatus(base_addr);
            if (relax)
                relax();
        } while (!(FSDIO_INT_DTO_BIT & reg_val) && (--delay > 0));

        /* 清除中断状态 */
        FSdioClearRawStatus(base_addr);
        FSDIO_INFO("card cnt: 0x%x, fifo cnt: 0x%x", 
                    FSDIO_READ_REG(base_addr, FSDIO_TRAN_CARD_CNT_OFFSET),
                    FSDIO_READ_REG(base_addr, FSDIO_TRAN_FIFO_CNT_OFFSET));

        if (!(FSDIO_INT_DTO_BIT & reg_val) && (delay <= 0))
        {
            FSDIO_ERROR("wait PIO transfer timeout, raw ints: 0x%x", reg_val);
            FSdioCheckRawInts(instance_p, reg_val);
            return FSDIO_ERR_TRANS_TIMEOUT;
        }

        ret = FSdioPIOReadData(instance_p, cmd_data_p->data_p);
        FtDumpHexWord((const u32 *)cmd_data_p->data_p->buf, cmd_data_p->data_p->datalen);
    }

    /* 清除中断状态 */
    FSdioClearRawStatus(base_addr);

    if (FSDIO_CMD_FLAG_EXP_RESP & cmd_data_p->flag)
    {
        if (FSDIO_CMD_FLAG_EXP_LONG_RESP & cmd_data_p->flag)
        {
            cmd_data_p->response[0] = FSDIO_READ_REG(base_addr, FSDIO_RESP0_OFFSET);
            cmd_data_p->response[1] = FSDIO_READ_REG(base_addr, FSDIO_RESP1_OFFSET);
            cmd_data_p->response[2] = FSDIO_READ_REG(base_addr, FSDIO_RESP2_OFFSET);
            cmd_data_p->response[3] = FSDIO_READ_REG(base_addr, FSDIO_RESP3_OFFSET);
            FSDIO_DEBUG("    resp: 0x%x-0x%x-0x%x-0x%x",
                            cmd_data_p->response[0], cmd_data_p->response[1],
                            cmd_data_p->response[2], cmd_data_p->response[3]);
        }
        else
        {
            cmd_data_p->response[0] = FSDIO_READ_REG(base_addr, FSDIO_RESP0_OFFSET);
            FSDIO_DEBUG("    resp: 0x%x", cmd_data_p->response[0]);
        }
    }

    FSDIO_DEBUG("============[CMD-%d]@0x%x end  ============", cmd_data_p->cmdidx, base_addr);
    return ret;
}