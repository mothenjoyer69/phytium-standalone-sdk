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
 * FilePath: fgdma_ops.c
 * Date: 2022-05-17 17:22:01
 * LastEditTime: 2022-05-17 17:22:01
 * Description:  This files is for gdma memcpy implmentation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2021-11-5    init commit
 * 1.1   zhugengyu  2022-5-16    modify according to tech manual.
 */

/***************************** Include Files *********************************/
#include "ft_io.h"
#include "parameters.h"
#include "ft_debug.h"
#include "kernel.h"

#include "interrupt.h"
#include "fsleep.h"
#include "cache.h"
#include "fmemory_pool.h"

#include "fgdma.h"
#include "fgdma_hw.h"

#include "fgdma_ops.h"

/************************** Constant Definitions *****************************/
#define FGDMA_OPS_PRE_CHAN_BDL_NUM  2 /* 每个通道有两个BDL */

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static u32 src_buf[256] __attribute__((aligned(256))) = {0};
static u32 dst_buf[256] __attribute__((aligned(256))) = {0};
static u32 src1_buf[256] __attribute__((aligned(256))) = {0};
static u32 dst1_buf[256] __attribute__((aligned(256))) = {0};
static FGdmaBdlDesc bdl_desc[2] __attribute__((aligned(256))) = {0};

static boolean init_ok = FALSE;
static FGdmaConfig gdma_config;
static FGdma gdma;
static FMemp memp;
static u8 memp_buf[SZ_16K] = {0};
static boolean wait_end_in_irq = TRUE;
static volatile boolean dma_chan_trans_end[FGDMA_NUM_OF_CHAN] = {FALSE};
/***************** Macros (Inline Functions) Definitions *********************/
#define FGDMA_DEBUG_TAG "GDMA-OPS"
#define FGDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
/**
 * @name: FGdmaOpsSetupInterrupt
 * @msg: 设置GDMA的中断
 * @return {*}
 * @param {FGdma} *instance
 */
static void FGdmaOpsSetupInterrupt(FGdma *const instance)
{
	FASSERT(instance);
    FGdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;

    InterruptSetPriority(config->irq_num, config->irq_prority);

    /* register intr callback */
    InterruptInstall(config->irq_num, 
                     FGdmaIrqHandler, 
                     instance, 
                     NULL);

    /* enable gdma irq */
    InterruptUmask(config->irq_num);

    FGDMA_INFO("gdma interrupt setup done !!!");
    return;
}

/**
 * @name: FGdmaOpsInit
 * @msg: 初始化GDMA驱动
 * @return {int} FGDMA_OPS_OK 表示成功
 * @param {u32} id, GDMA控制器id
 * @param {boolean} intr_wait, TRUE: 用中断等待DMA传输完成
 */
int FGdmaOpsInit(u32 id, boolean intr_wait)
{
	if (TRUE == init_ok)
		return FGDMA_OPS_ALREADY_INITED;

	if (id >= FGDMA_INSTANCE_NUM)
		return FGDMA_OPS_INVALID_PARAM;

	FError err = FGDMA_SUCCESS;

    wait_end_in_irq = intr_wait;
    gdma_config = *FGdmaLookupConfig(id);
    err = FGdmaCfgInitialize(&gdma, &gdma_config);
	if (FGDMA_SUCCESS != err)
	{
		FGDMA_ERROR("init gdma-%d failed, 0x%x", id, err);
		return FGDMA_OPS_INIT_FAILED;
	}

    if (wait_end_in_irq)
    {
        FGdmaOpsSetupInterrupt(&gdma);
    }

    err = FMempInit(&memp, memp_buf, memp_buf + sizeof(memp_buf));
	if (FMEMP_SUCCESS != err)
	{
		FGDMA_ERROR("init memp failed, 0x%x", err);
		return FGDMA_OPS_INIT_FAILED;
	}

	init_ok = TRUE;
	return FGDMA_OPS_OK;
}

/**
 * @name: FGDMA_OPS_OK
 * @msg: 去初始化GDMA驱动
 * @return {int} FGDMA_OPS_OK 表示成功
 */
int FGdmaOpsDeInit(void)
{
	if (FALSE == init_ok)
		return FGDMA_OPS_NOT_YET_INIT;

	FMempRemove(&memp);
	FGdmaDeInitialize(&gdma);

	init_ok = FALSE;
	return FGDMA_OPS_OK;
}

/**
 * @name: FGdmaOpsDMATransferEnd
 * @msg: DMA中断回调函数，等待特定通道的传输完成
 * @return {void} 无
 * @param {FGdmaChan} *chan, DMA通道
 * @param {void} *args, 中断回调函数参数
 */
static void FGdmaOpsDMATransferEnd(FGdmaChan *const chan, void *args)
{
    FGDMA_INFO("transfer finished !!!");
    dma_chan_trans_end[chan->config.chan_id] = TRUE;
}

/**
 * @name: FGdmaWaitDMAChanEnd
 * @msg: 等待DMA通道传输完成标志位
 * @return {*}
 * @param {FGdmaChan} *chan, DMA通道
 */
static void FGdmaWaitDMAChanEnd(FGdmaChan *const chan)
{
    int timeout = 10000;
    FGdma *const instance_p = chan->gdma;
    uintptr base_addr = instance_p->config.base_addr;
    FGdmaChanIndex chan_id = chan->config.chan_id;

    if (wait_end_in_irq)
    {
        /* wait DMA end in interrupt */
        while (TRUE)
        {
            if (TRUE == dma_chan_trans_end[chan->config.chan_id])
                break;

            if (--timeout <= 0)
                break;

            fsleep_microsec(10);
        }
    }
    else
    {
        /* wait DMA end by poll */
        u32 status, chan_status;

        while (TRUE)
        {
            status = FGdmaReadStatus(base_addr);
            chan_status = FGdmaReadChanStatus(base_addr, chan_id);
        
            if ((status & FGDMA_CHX_INTR_STATE(chan_id)) && 
                (chan_status & FGDMA_CHX_INT_STATE_TRANS_END))
            {
                /* 等通道完成状态、传输完成状态(Direct模式)/BDL完成状态(BDL模式) */
                break;
            }

            if (--timeout <= 0)
                break;

            fsleep_microsec(10);
        }
    }

    if (timeout > 0)
    {
        FGDMA_INFO("DMA transfer finished !!!");
    }
    else
    {
        FGDMA_ERROR("wait DMA transfer timeout !!! status: 0x%x chan status: 0x%x",
                    FGdmaReadStatus(base_addr),
                    FGdmaReadChanStatus(base_addr, chan_id));
    }

    return;
}

/**
 * @name: FGdmaOpsMemCopy
 * @msg: 利用GDMA通道，将数据从src搬运到dst
 * @return {int} FGDMA_OPS_OK 表示成功
 * @param {u32} chan_id, 传输用的GDMA通道号
 * @param {u8} *dst, 搬运目的地址
 * @param {u8} *src, 搬运源地址
 * @param {fsize_t} bytes, 搬运数据量
 */
int FGdmaOpsMemCopy(u32 chan_id, u8 *dst, const u8 *src, fsize_t bytes)
{
	FASSERT_MSG(NULL != dst, "invalid dst addr !!!");
	FASSERT_MSG(NULL != src, "invalid src addr !!!");
	FASSERT_MSG(0U < bytes, "invalid bytes !!!");

	if (FALSE == init_ok)
		return FGDMA_OPS_NOT_YET_INIT;

	if (chan_id >= FGDMA_NUM_OF_CHAN)
		return FGDMA_OPS_INVALID_PARAM;

    FCacheDCacheFlushRange((uintptr)src, bytes);

    /* 搬运前打印目的buff和源buff的内容 */
    printf("<GDMA transfer in direct mode>\r\n");
    printf("before dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src, bytes);
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst, bytes); 

	FError err = FGDMA_SUCCESS;
	int ret = FGDMA_OPS_OK;

    /* 从内存池分配GDMA通道，通道配置和数据配置用的内存 */
    FGdmaChan *gdma_chan = FMempCalloc(&memp, 1, sizeof(FGdmaChan));
    FGdmaChanConfig *gdma_chan_config = FMempCalloc(&memp, 1, sizeof(FGdmaChanConfig));
	FGdmaDirectConfig *gdma_data_desc = FMempCalloc(&memp, 1, sizeof(FGdmaDirectConfig));
	if ((NULL == gdma_chan) || (NULL == gdma_chan_config) || 
        (NULL == gdma_data_desc))
    {
        FGDMA_ERROR("allocate buffer failed !!!");
		return FGDMA_OPS_ALLOCATE_FAILED;
    }

    /* 启动GDMA控制器，然后才开始配置GDMA通道 */
    err = FGdmaStart(&gdma);
	if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CHAN_TRANS_FAILED;
		goto free_mem_exit;
	}

    /* 获取默认的通道配置，操作模式为直接模式 */
    memset(gdma_chan_config, 0, sizeof(*gdma_chan_config));
    *gdma_chan_config = FGDMA_DEFAULT_CHAN_CONFIG(chan_id, FGDMA_OPER_DIRECT);

    /* 申请获取通道资源，完成配置 */
    err = FGdmaAllocateChan(&gdma, gdma_chan, gdma_chan_config);
    if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CREATE_CHAN_FAILED;
		goto free_mem_exit;
	}

    if (wait_end_in_irq)
    {
        /* 注册中断回调函数 */
        dma_chan_trans_end[chan_id] = FALSE;
        FGdmaChanRegisterEvtHandler(gdma_chan,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaOpsDMATransferEnd,
                                    NULL);
    }

    /* 配置数据传输的源和目的，传输的字节数，然后启动通道传输 */
	gdma_data_desc->dst_addr = (uintptr)dst;
	gdma_data_desc->src_addr = (uintptr)src;
	gdma_data_desc->data_len = (u32)bytes;
	err = FGdmaDirectTransfer(gdma_chan, gdma_data_desc);
	if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CHAN_TRANS_FAILED;
		goto free_chan_exit;
	}

    /* 等待通道传输完成或者超时 */
    FGdmaWaitDMAChanEnd(gdma_chan);

    FCacheDCacheInvalidate();

    /* 打印传输完成后的内存 */
    printf("after dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src, bytes);
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst, bytes);

    /* 比较判断传输是否成功 */
    if (0 == memcmp(src, dst, bytes))
	{
		printf("memcpy test success !!!\r\n");
	}
	else
	{
		FGDMA_ERROR("memcpy test failed !!!");
		ret = FGDMA_OPS_MEMCPY_TEST_FAILED;
		goto free_chan_exit;		
	}

free_chan_exit:
    FGdmaStop(&gdma); /* 停止GDMA控制器工作 */
	(void)FGdmaDellocateChan(gdma_chan); /* 释放之前申请的GDMA通道 */

free_mem_exit:
    /* 释放之前申请的动态内存 */
	FMempFree(&memp, gdma_chan);
	FMempFree(&memp, gdma_chan_config);
	FMempFree(&memp, gdma_data_desc);
	return ret;
}

/**
 * @name: FGdmaOpsMemCopy2D
 * @msg: 利用GDMA通道，将数据从src搬运到dst, 将buf划分成若干个大小为pre_buf_len的子buf, 
 *       每个buf用一条BDL进行传输
 * @return {int} FGDMA_OPS_OK 表示成功
 * @param {u32} chan_id, 通道ID
 * @param {u8} *dst, 搬移目的地址
 * @param {u8} *src, 搬移源地址
 * @param {fsize_t} bytes, 搬移总数据量
 * @param {fsize_t} pre_buf_len, 每个子buf的大小
 */
int FGdmaOpsMemCopy2D(u32 chan_id, u8 *dst, const u8 *src, fsize_t bytes, fsize_t pre_buf_len)
{
	FASSERT_MSG(NULL != dst, "invalid dst addr !!!");
	FASSERT_MSG(NULL != src, "invalid src addr !!!");
	FASSERT_MSG(pre_buf_len < bytes, "invalid bytes !!!");
	FASSERT_MSG((0 == bytes % pre_buf_len), "invalid pre buf bytes !!!");

	if (FALSE == init_ok)
		return FGDMA_OPS_NOT_YET_INIT;

	if (chan_id >= FGDMA_NUM_OF_CHAN)
		return FGDMA_OPS_INVALID_PARAM;

    FCacheDCacheFlushRange((uintptr)src, bytes);

    /* 搬运前打印目的buff和源buff的内容 */
    printf("<GDMA transfer in BDL mode with buffer four bytes aligned>\r\n");
    printf("before dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src, bytes);
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst, bytes); 		

	FError err = FGDMA_SUCCESS;
	int ret = FGDMA_OPS_OK;
	fsize_t buf_num = bytes / pre_buf_len; /* 每个子buf的长度为pre_buf_len, 一共划分buf_num的子buf */

    /* 从内存池分配GDMA通道，通道配置和数据配置用的内存 */
	FGdmaChan *gdma_chan = FMempCalloc(&memp, 1, sizeof(FGdmaChan));
	FGdmaChanConfig *gdma_chan_config = FMempCalloc(&memp, 1, sizeof(FGdmaChanConfig));
	FGdmaBdlDesc *gdma_bdl = FMempMallocAlign(&memp, buf_num * sizeof(FGdmaBdlDesc), FGDMA_ADDR_ALIGMENT); /* 起始地址对齐 */
	FGdmaBdlConfig *gdma_bdl_cfg = FMempCalloc(&memp, 1, sizeof(FGdmaBdlConfig));
    if ((NULL == gdma_chan) || (NULL == gdma_chan_config) || 
        (NULL == gdma_bdl) || (NULL == gdma_bdl_cfg))
	{
        FGDMA_ERROR("allocate buffer failed !!!");
        return FGDMA_OPS_ALLOCATE_FAILED;
    }

    /* 启动GDMA控制器，然后才开始配置GDMA通道 */
	err = FGdmaStart(&gdma);
	if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CHAN_TRANS_FAILED;
		goto free_mem_exit;
	}

    /* 获取默认的通道配置，操作模式为BDL模式 */
    memset(gdma_chan_config, 0, sizeof(*gdma_chan_config));
    *gdma_chan_config = FGDMA_DEFAULT_CHAN_CONFIG(chan_id, FGDMA_OPER_BDL);

    /* 申请GDMA通道进行配置 */
    err = FGdmaAllocateChan(&gdma, gdma_chan, gdma_chan_config);
    if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CREATE_CHAN_FAILED;
		goto free_mem_exit;
	}

    if (wait_end_in_irq)
    {
        /* 注册中断回调函数 */
        dma_chan_trans_end[chan_id] = FALSE;
        FGdmaChanRegisterEvtHandler(gdma_chan,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaOpsDMATransferEnd,
                                    NULL);
    }

    memset(gdma_bdl, 0, sizeof(FGdmaBdlDesc) * buf_num);
    FGDMA_INFO("allocate %d BDL buffer", buf_num);
    /* 配置BDL描述符 */
    for (fsize_t loop = 0; loop < buf_num; loop++)
    {
        /* 每一个BDL条目传送一个子buf */
        gdma_bdl_cfg->src_addr = (uintptr)(src + pre_buf_len * loop);
        gdma_bdl_cfg->dst_addr = (uintptr)(dst + pre_buf_len * loop);

        gdma_bdl_cfg->data_len = (u32)pre_buf_len; /* 每个BDL传输的数据量 */
        gdma_bdl_cfg->rd_align = gdma_chan_config->rd_align; /* 指定读写对齐方式 */
        gdma_bdl_cfg->wr_align = gdma_chan_config->wr_align;
        gdma_bdl_cfg->is_last_entry = (loop == (buf_num - 1)); /* 是否最后一个BDL条目 */

        (void)FGdmaSetupBDLEntry(gdma_bdl + loop, gdma_bdl_cfg);
    }

    /* 启动BDL传输 */
    err = FGdmaBDLTransfer(gdma_chan, gdma_bdl, buf_num);
	if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CHAN_TRANS_FAILED;
		goto free_chan_exit;
	}

    /* 等待通道传输完成或者超时 */
	FGdmaWaitDMAChanEnd(gdma_chan);

    FCacheDCacheInvalidateRange((uintptr)dst, bytes);

    /* 打印传输完成后的内存 */
    printf("after dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src, bytes);
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst, bytes); 

    /* 比较判断传输是否成功 */
	if (0 == memcmp(src, dst, bytes))
	{
		printf("memcpy test success !!!\r\n");
	}
	else
	{
		FGDMA_ERROR("memcpy test failed !!!");
		ret = FGDMA_OPS_MEMCPY_TEST_FAILED;
		goto free_chan_exit;		
	}

free_chan_exit:
    /* 停止GDMA控制器工作并释放GDMA通道 */
    FGdmaStop(&gdma);
	(void)FGdmaDellocateChan(gdma_chan);

free_mem_exit:
    /* 释放之前申请的动态内存 */
	FMempFree(&memp, gdma_chan);
	FMempFree(&memp, gdma_chan_config);
    FMempFree(&memp, gdma_bdl);
    FMempFree(&memp, gdma_bdl_cfg);
    return ret;
}

/**
 * @name: FGdmaOpsMemCopyMulChan
 * @msg: 利用多条GDMA通道，将数据从src搬运到dst, 将buf划分成若干个大小为pre_buf_len的子buf, 
 *       每个buf用一条BDL进行传输，每个通道传递两条BDL
 * @return {int} FGDMA_OPS_OK 表示成功
 * @param {u32} start_chan, 用于搬移的第一个通道
 * @param {u32} chan_num, 用于搬移的通道数目
 * @param {u8} *dst, 搬移目的地址
 * @param {u8} *src, 搬移源地址
 * @param {fsize_t} bytes, 搬移总数据量
 */
int FGdmaOpsMemCopyMulChan(u32 start_chan, u32 chan_num, u8 *dst, const u8 *src, fsize_t bytes)
{
	FASSERT_MSG(NULL != dst, "invalid dst addr !!!");
	FASSERT_MSG(NULL != src, "invalid src addr !!!");

	if (FALSE == init_ok)
		return FGDMA_OPS_NOT_YET_INIT;

	if ((start_chan + chan_num) >= FGDMA_NUM_OF_CHAN)
		return FGDMA_OPS_INVALID_PARAM;

    u32 pre_buf_len = bytes / (chan_num * FGDMA_OPS_PRE_CHAN_BDL_NUM); /* 每个子buf传输pre_buf_len */
    FASSERT_MSG((0 == bytes % pre_buf_len), "invalid pre buf bytes !!!");

    FCacheDCacheFlushRange((uintptr)src, bytes);

    /* 搬运前打印目的buff和源buff的内容 */
    printf("<GDMA transfer with multiple channels>\r\n");
    printf("before dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src, bytes);
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst, bytes);
    
	FError err = FGDMA_SUCCESS;
	int ret = FGDMA_OPS_OK;
    u32 loop, buf;
    /* [FGDMA_NUM_OF_CHAN][FGDMA_OPS_PRE_CHAN_BDL_NUM] 保存BDL的起始地址 */
    static FGdmaBdlDesc **gdma_bdl_list;

    /* 从内存池分配GDMA通道，通道配置和数据配置用的内存 */
    FGdmaChan *gdma_chan = FMempCalloc(&memp, chan_num, sizeof(FGdmaChan));
	FGdmaChanConfig *gdma_chan_config = FMempCalloc(&memp, chan_num, sizeof(FGdmaChanConfig));
	FGdmaBdlConfig *gdma_bdl_cfg = FMempCalloc(&memp, chan_num, sizeof(FGdmaBdlConfig));
    if ((NULL == gdma_chan) || (NULL == gdma_chan_config) || (NULL == gdma_bdl_cfg))
	{
        FGDMA_ERROR("allocate buffer failed !!!");
        return FGDMA_OPS_ALLOCATE_FAILED;
    }

    memset(gdma_bdl_list, 0, sizeof(gdma_bdl_list));
    for (loop = 0; loop < chan_num; loop++)
    {
        /* 分配一系列BDL描述符，每个描述符首地址都需要按128字节对齐 */
        gdma_bdl_list[loop] = FMempMallocAlign(&memp, FGDMA_OPS_PRE_CHAN_BDL_NUM * sizeof(FGdmaBdlDesc), FGDMA_ADDR_ALIGMENT); /* 起始地址对齐 */
        if (NULL == gdma_bdl_list[loop])
        {
            FGDMA_ERROR("allocate buffer failed !!!");
            return FGDMA_OPS_ALLOCATE_FAILED;            
        }
    }

    /* 启动GDMA控制器，然后才开始配置GDMA通道 */
	err = FGdmaStart(&gdma);
	if (FGDMA_SUCCESS != err)
	{
		ret = FGDMA_OPS_CHAN_TRANS_FAILED;
		goto free_mem_exit;
	}

    /* 依次配置各个GDMA通道 */
    for (loop = 0 ; loop < chan_num; loop++)
    {
        /* 获取通道默认配置，BDL操作模式 */
        gdma_chan_config[loop] = FGDMA_DEFAULT_CHAN_CONFIG(start_chan + loop, FGDMA_OPER_BDL);

        /* 设置通道的读写优先级越来越高 */
        gdma_chan_config[loop].rd_qos = (FGdmaOperPriority)((s32)FGDMA_OPER_PRIORITY0 + (s32)loop);
        gdma_chan_config[loop].wr_qos = (FGdmaOperPriority)((s32)FGDMA_OPER_PRIORITY0 + (s32)loop);

        /* 申请分配通道 */
        err = FGdmaAllocateChan(&gdma, &gdma_chan[loop], &gdma_chan_config[loop]);
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CREATE_CHAN_FAILED;
            goto free_mem_exit;
        }
    }

    /* 每个通道分配两个BDL条目 */
    for (loop = 0 ; loop < chan_num; loop++)
    {
        FASSERT_MSG((2 == FGDMA_OPS_PRE_CHAN_BDL_NUM), "each chan have two BDL but %d here", FGDMA_OPS_PRE_CHAN_BDL_NUM);

        gdma_bdl_cfg->data_len = (u32)pre_buf_len;
        gdma_bdl_cfg->rd_align = gdma_chan_config->rd_align; /* 使用通道默认配置 */
        gdma_bdl_cfg->wr_align = gdma_chan_config->wr_align;

        /* 指定BDL传输的子buf */
        gdma_bdl_cfg->src_addr = (uintptr)(src + pre_buf_len * (2 * loop));
        gdma_bdl_cfg->dst_addr = (uintptr)(dst + pre_buf_len * (2 * loop));

        /* 指定读写对齐方式，要与src和dst的地址对齐方式匹配 */
        gdma_bdl_cfg->rd_align = FGDMA_BURST_SIZE_4_BYTE;
        gdma_bdl_cfg->wr_align = FGDMA_BURST_SIZE_4_BYTE;
        gdma_bdl_cfg->is_last_entry = FALSE; /* 不是最后一条BDL */
        err = FGdmaSetupBDLEntry(&gdma_bdl_list[loop][0], gdma_bdl_cfg); /* 配置通道的第一条BDL */
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }

        /* 指定BDL传输的子buf */
        gdma_bdl_cfg->src_addr = (uintptr)(src + pre_buf_len * (2 * loop + 1));
        gdma_bdl_cfg->dst_addr = (uintptr)(dst + pre_buf_len * (2 * loop + 1));

        /* 指定读写对齐方式，要与src和dst的地址对齐方式匹配 */
        gdma_bdl_cfg->rd_align = FGDMA_BURST_SIZE_2_BYTE;
        gdma_bdl_cfg->wr_align = FGDMA_BURST_SIZE_2_BYTE;
        gdma_bdl_cfg->is_last_entry = TRUE; /* 是此通道的最后一条BDL */
        err = FGdmaSetupBDLEntry(&gdma_bdl_list[loop][1], gdma_bdl_cfg); /* 配置通道的第二条BDL */
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }    
    }

    if (wait_end_in_irq)
    {
        /* 为所有参与搬移的通道注册中断回调函数 */
        for (loop = 0 ; loop < chan_num; loop++)
        {
            dma_chan_trans_end[start_chan + loop] = FALSE;
            FGdmaChanRegisterEvtHandler(&gdma_chan[loop],
                                        FGDMA_CHAN_EVT_TRANS_END,
                                        FGdmaOpsDMATransferEnd,
                                        NULL);
        }
    }

    /* 依次启动所有GDMA通道 */
    for (loop = 0 ; loop < chan_num; loop++)
    {
        err = FGdmaBDLTransfer(&gdma_chan[loop], gdma_bdl_list[loop], FGDMA_OPS_PRE_CHAN_BDL_NUM);
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }
    }

    /* 等待所有通道传输完成 */
    for (loop = 0 ; loop < chan_num; loop++)
    {
	    FGdmaWaitDMAChanEnd(&gdma_chan[loop]);
    }

    FCacheDCacheInvalidateRange((uintptr)dst, bytes);

    /* 打印传输完成后的内存 */
    printf("after dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src, bytes);
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst, bytes); 

    /* 比较判断传输是否成功 */
	if (0 == memcmp(src, dst, bytes))
	{
		printf("memcpy test success !!!\r\n");
	}
	else
	{
		FGDMA_ERROR("memcpy test failed !!!");
		ret = FGDMA_OPS_MEMCPY_TEST_FAILED;
		goto free_chan_exit;		
	}

free_chan_exit:
    /* 停止GDMA控制器工作并释放GDMA通道 */
    FGdmaStop(&gdma);
    for (loop = 0 ; loop < chan_num; loop++)
    {
	    (void)FGdmaDellocateChan(&gdma_chan[loop]);
    }

free_mem_exit:
    /* 释放之前申请的动态内存 */
	FMempFree(&memp, gdma_chan);
	FMempFree(&memp, gdma_chan_config);
    
    for (loop = 0 ; loop < chan_num; loop++)
    {
        FMempFree(&memp, gdma_bdl_list[loop]);
    }

    FMempFree(&memp, gdma_bdl_cfg);
    return ret;
}