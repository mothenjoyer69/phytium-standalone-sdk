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
 * Description:  This file is for gdma memcpy implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2021/11/5    init commit
 * 1.1   zhugengyu  2022/5/16    modify according to tech manual.
 */

/***************************** Include Files *********************************/
#include <string.h>

#include "fio.h"
#include "fparameters.h"
#include "fdebug.h"
#include "fkernel.h"

#include "finterrupt.h"
#include "fsleep.h"
#include "fcache.h"
#include "fmemory_pool.h"
#include "fcpu_info.h"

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
 * @name: FGdmaOpsSetupShareInterrupt
 * @msg: 设置GDMA的中断
 * @return {*}
 * @param {FGdma} *instance
 */
static void FGdmaOpsSetupShareInterrupt(FGdma *const instance)
{
    FASSERT(instance);
    FGdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;
    u32 cpu_id = 0;


    
    if(instance->config.caps & FGDMA_IRQ1_MASK)
    {
        GetCpuId(&cpu_id);
        FGDMA_INFO("cpu id is %d",cpu_id) ;
        InterruptSetTargetCpus(config->irq_num[0], cpu_id);
        InterruptSetPriority(config->irq_num[0], config->irq_prority);

        /* register intr callback */
        InterruptInstall(config->irq_num[0],
                            FGdmaIrqHandler,
                            instance,
                            NULL);
        /* enable gdma irq */
        InterruptUmask(config->irq_num[0]);
        FGDMA_INFO("The Gdma interrupt configuration is complete !!!");
    }


    return ;
}

/**
 * @name: FGdmaOpsSetupShareInterrupt
 * @msg: config.caps 具有FGDMA_IRQ2_MASK能力时，dma通道将会独立分享中断号，此接口实现设置GDMA的中断的功能
 * @return {*}
 * @param {FGdma} *instance
 * @param {u32} chan_id 通道id号
 */
static void FGdmaOpsSetupPrivateInterrupt(FGdma *const instance,u32 chan_id)
{
    FASSERT(instance);
    FASSERT(chan_id < FGDMA_NUM_OF_CHAN);
    
    FGdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;
    u32 cpu_id = 0;

    if (instance->config.caps &FGDMA_IRQ2_MASK)
    {
        FGDMA_INFO("FGdmaOpsSetupPrivateInterrupt start to create channel");
        FGDMA_INFO("config->irq_num[%d] is %d",chan_id,config->irq_num[chan_id]);
        InterruptSetTargetCpus(config->irq_num[chan_id], cpu_id);
        InterruptSetPriority(config->irq_num[chan_id], config->irq_prority);
        FASSERT(instance->chans[chan_id]);
        /* register intr callback */
        InterruptInstall(config->irq_num[chan_id],
                            FGdmaIrqHandlerPrivateChannel,
                            instance->chans[chan_id],
                            NULL);
        /* enable gdma irq */
        InterruptUmask(config->irq_num[chan_id]);
        FGDMA_INFO("The Gdma interrupt configuration is complete !!!");
    }   

    return ;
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
    int ret;
    if (TRUE == init_ok)
    {
        return FGDMA_OPS_ALREADY_INITED;
    }

    if (id >= FGDMA_INSTANCE_NUM)
    {
        return FGDMA_OPS_INVALID_PARAM;
    }

    FError err = FGDMA_SUCCESS;

    wait_end_in_irq = intr_wait;
    gdma_config = *FGdmaLookupConfig(id);
    err = FGdmaCfgInitialize(&gdma, &gdma_config);
    if (FGDMA_SUCCESS != err)
    {
        FGDMA_ERROR("Failed to initialize gdma-%d. 0x%x", id, err);
        return FGDMA_OPS_INIT_FAILED;
    }

    if (wait_end_in_irq)
    {
        FGdmaOpsSetupShareInterrupt(&gdma);
    }

    err = FMempInit(&memp, memp_buf, memp_buf + sizeof(memp_buf));
    if (FMEMP_SUCCESS != err)
    {
        FGDMA_ERROR("Failed to initialize memp, 0x%x", err);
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
    {
        return FGDMA_OPS_NOT_YET_INIT;
    }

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
    FGDMA_INFO("Transfer completed !!!");
    dma_chan_trans_end[chan->config.chan_id] = TRUE;
}

/**
 * @name: FGdmaWaitDMAChanEnd
 * @msg: 等待DMA通道传输完成标志位
 * @return {*}
 * @param {FGdmaChan} *chan, DMA通道
 */
static void FGdmaWaitDMAChanEnd(FGdmaChan *const chan, fsize_t bytes)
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
            {
                break;
            }

            if (--timeout <= 0)
            {
                break;
            }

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
            {
                break;
            }

            fsleep_microsec(10);
        }
    }

    if (timeout > 0)
    {
        FGDMA_INFO("DMA transfer finished !!!");
    }
    else
    {
        FGDMA_ERROR("Wait for a DMA transfer to time out !!! status: 0x%x chan status: 0x%x",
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
    FASSERT_MSG(NULL != dst, "Invalid dst addr !!!");
    FASSERT_MSG(NULL != src, "Invalid src addr !!!");
    FASSERT_MSG(0U < bytes, "Invalid bytes !!!");

    if (FALSE == init_ok)
    {
        return FGDMA_OPS_NOT_YET_INIT;
    }

    if (chan_id >= FGDMA_NUM_OF_CHAN)
    {
        return FGDMA_OPS_INVALID_PARAM;
    }

    FCacheDCacheFlushRange((uintptr)src, bytes);

    /* 搬运前打印目的buff和源buff的内容 */
    printf("<GDMA transfer in direct mode>\r\n");
    if (bytes <= 256)
    {
        printf("Buffer allocation failure \r\n");
        printf("src buf...\r\n");
        FtDumpHexByte((const u8 *)src, bytes);
        printf("dst buf...\r\n");
        FtDumpHexByte((const u8 *)dst, bytes);
    }

    FError err = FGDMA_SUCCESS;
    int ret = FGDMA_OPS_OK;

    /* 从内存池分配GDMA通道，通道配置和数据配置用的内存 */
    FGdmaChan *gdma_chan = FMempCalloc(&memp, 1, sizeof(FGdmaChan));
    FGdmaChanConfig *gdma_chan_config = FMempCalloc(&memp, 1, sizeof(FGdmaChanConfig));
    if ((NULL == gdma_chan) || (NULL == gdma_chan_config))
    {
        FGDMA_ERROR("Buffer allocation failure!!!");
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
    *gdma_chan_config = FGDMA_DEFAULT_DIRECT_CHAN_CONFIG(chan_id);

    /* 申请获取通道资源，完成配置 */
    err = FGdmaAllocateChan(&gdma, gdma_chan, gdma_chan_config);
    if (FGDMA_SUCCESS != err)
    {
        ret = FGDMA_OPS_CREATE_CHAN_FAILED;
        goto free_mem_exit;
    }

    if (wait_end_in_irq)
    {

        FGdmaOpsSetupPrivateInterrupt(&gdma,chan_id);

        /* 注册中断回调函数 */
        dma_chan_trans_end[chan_id] = FALSE;
        FGdmaChanRegisterEvtHandler(gdma_chan,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaOpsDMATransferEnd,
                                    NULL);
    }

    /* 配置数据传输的源和目的，传输的字节数，然后启动通道传输 */
    err = FGdmaDirectTransfer(gdma_chan, (uintptr)src, (uintptr)dst, bytes);
    if (FGDMA_SUCCESS != err)
    {
        ret = FGDMA_OPS_CHAN_TRANS_FAILED;
        goto free_chan_exit;
    }

    /* 等待通道传输完成或者超时 */
    FGdmaWaitDMAChanEnd(gdma_chan, bytes);

    FCacheDCacheInvalidateRange((uintptr)dst, bytes);

    /* 打印传输完成后的内存 */
    if (bytes <= 256)
    {
        printf("After dma transfer ...\r\n");
        printf("src buf...\r\n");
        FtDumpHexByte((const u8 *)src, bytes);
        printf("dst buf...\r\n");
        FtDumpHexByte((const u8 *)dst, bytes);
    }

    /* 比较判断传输是否成功 */
    if (0 == memcmp(src, dst, bytes))
    {
        printf("Memcpy successfully tested !!!\r\n");
    }
    else
    {
        FGDMA_ERROR("The The Memcpy test failed !!!");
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
    return ret;
}

/**
 * @name: FGdmaOpsMemCopyMulBuf
 * @msg: 利用GDMA通道，将数据从src搬运到dst, 将buf划分成若干个大小为pre_buf_len的子buf,
 *       每个buf用一条BDL进行传输
 * @return {int} FGDMA_OPS_OK 表示成功
 * @param {u32} chan_id, 通道ID
 * @param {u8} *dst, 搬移目的地址
 * @param {u8} *src, 搬移源地址
 * @param {fsize_t} bytes, 搬移总数据量
 * @param {fsize_t} pre_buf_len, 每个子buf的大小
 */
int FGdmaOpsMemCopyMulBuf(u32 chan_id, u8 *dst, const u8 *src, fsize_t bytes, fsize_t pre_buf_len)
{
    FASSERT_MSG(NULL != dst, "Invalid dst addr !!!");
    FASSERT_MSG(NULL != src, "Invalid src addr !!!");
    FASSERT_MSG(pre_buf_len < bytes, "Invalid bytes !!!");
    FASSERT_MSG((0 == bytes % pre_buf_len), "Invalid pre buf bytes !!!");

    if (FALSE == init_ok)
    {
        return FGDMA_OPS_NOT_YET_INIT;
    }

    if (chan_id >= FGDMA_NUM_OF_CHAN)
    {
        return FGDMA_OPS_INVALID_PARAM;
    }

    FCacheDCacheFlushRange((uintptr)src, bytes);

    /* 搬运前打印目的buff和源buff的内容 */
    printf("<GDMA transfer in BDL mode with buffer four bytes aligned>\r\n");
    if (bytes <= 256)
    {
        printf("before dma transfer ...\r\n");
        printf("src buf...\r\n");
        FtDumpHexByte((const u8 *)src, bytes);
        printf("dst buf...\r\n");
        FtDumpHexByte((const u8 *)dst, bytes);
    }

    FError err = FGDMA_SUCCESS;
    int ret = FGDMA_OPS_OK;
    fsize_t buf_num = bytes / pre_buf_len; /* 每个子buf的长度为pre_buf_len, 一共划分buf_num的子buf */

    /* 从内存池分配GDMA通道，通道配置和数据配置用的内存 */
    FGdmaChan *gdma_chan = FMempCalloc(&memp, 1, sizeof(FGdmaChan));
    FGdmaChanConfig *gdma_chan_config = FMempCalloc(&memp, 1, sizeof(FGdmaChanConfig));
    FGdmaBdlDesc *gdma_bdl = FMempMallocAlign(&memp, buf_num * sizeof(FGdmaBdlDesc), FGDMA_ADDR_ALIGMENT); /* 起始地址对齐 */
    if ((NULL == gdma_chan) || (NULL == gdma_chan_config) || (NULL == gdma_bdl))
    {
        FGDMA_ERROR("Buffer allocation failure !!!");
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
    *gdma_chan_config = FGDMA_DEFAULT_BDL_CHAN_CONFIG(chan_id, gdma_bdl, buf_num);
    
    /* 申请GDMA通道进行配置 */
    FGDMA_INFO("start to allocate");
    err = FGdmaAllocateChan(&gdma, gdma_chan, gdma_chan_config);
    if (FGDMA_SUCCESS != err)
    {
        ret = FGDMA_OPS_CREATE_CHAN_FAILED;
        goto free_mem_exit;
    }

    if (wait_end_in_irq)
    {

        FGdmaOpsSetupPrivateInterrupt(&gdma,chan_id);

        /* 注册中断回调函数 */
        dma_chan_trans_end[chan_id] = FALSE;
        FGdmaChanRegisterEvtHandler(gdma_chan,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaOpsDMATransferEnd,
                                    NULL);
    }

    memset(gdma_bdl, 0, sizeof(FGdmaBdlDesc) * buf_num);
    FGDMA_INFO("Allocate the %d BDL buffer", buf_num);

    /* 配置BDL描述符 */
    for (fsize_t loop = 0; loop < buf_num; loop++)
    {
        /* 每一个BDL条目传送一个子buf */
        err = FGdmaAppendBDLEntry(gdma_chan, (uintptr)(src + pre_buf_len * loop),
                                  (uintptr)(dst + pre_buf_len * loop),
                                  pre_buf_len);
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }
    }

    /* 启动BDL传输 */
    err = FGdmaBDLTransfer(gdma_chan);
    if (FGDMA_SUCCESS != err)
    {
        ret = FGDMA_OPS_CHAN_TRANS_FAILED;
        goto free_chan_exit;
    }

    /* 等待通道传输完成或者超时 */
    FGdmaWaitDMAChanEnd(gdma_chan, bytes);

    FCacheDCacheInvalidateRange((uintptr)dst, bytes);

    /* 打印传输完成后的内存 */
    if (bytes <= 256)
    {
        printf("After dma transfer ...\r\n");
        printf("src buf...\r\n");
        FtDumpHexByte((const u8 *)src, bytes);
        printf("dst buf...\r\n");
        FtDumpHexByte((const u8 *)dst, bytes);
    }

    /* 比较判断传输是否成功 */
    if (0 == memcmp(src, dst, bytes))
    {
        printf("Memcpy successfully tested !!!\r\n");
    }
    else
    {
        FGDMA_ERROR("The Memcpy test failed !!!");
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
    FASSERT_MSG(NULL != dst, "Invalid dst addr !!!");
    FASSERT_MSG(NULL != src, "Invalid src addr !!!");

    if (FALSE == init_ok)
    {
        return FGDMA_OPS_NOT_YET_INIT;
    }

    if ((start_chan + chan_num) > FGDMA_NUM_OF_CHAN)
    {
        return FGDMA_OPS_INVALID_PARAM;
    }

    u32 chan_idx;
    u32 pre_buf_len = bytes / (chan_num * FGDMA_OPS_PRE_CHAN_BDL_NUM); /* 每个子buf传输pre_buf_len */
    FASSERT_MSG((0 == bytes % pre_buf_len), "Invalid pre buf bytes !!!");

    FCacheDCacheFlushRange((uintptr)src, bytes);

    /* 搬运前打印目的buff和源buff的内容 */
    printf("<GDMA transfer with multiple channels>\r\n");
    if (bytes <= 256)
    {
        printf("before dma transfer ...\r\n");
        printf("src buf...\r\n");
        FtDumpHexByte((const u8 *)src, bytes);
        printf("dst buf...\r\n");
        FtDumpHexByte((const u8 *)dst, bytes);
    }

    FError err = FGDMA_SUCCESS;
    int ret = FGDMA_OPS_OK;
    /* [FGDMA_NUM_OF_CHAN][FGDMA_OPS_PRE_CHAN_BDL_NUM] 保存BDL的起始地址 */
    static FGdmaBdlDesc *gdma_bdl_list[FGDMA_NUM_OF_CHAN];

    /* 从内存池分配GDMA通道，通道配置和数据配置用的内存 */
    FGdmaChan *gdma_chan = FMempCalloc(&memp, chan_num, sizeof(FGdmaChan));
    FGdmaChanConfig *gdma_chan_config = FMempCalloc(&memp, chan_num, sizeof(FGdmaChanConfig));
    if ((NULL == gdma_chan) || (NULL == gdma_chan_config))
    {
        FGDMA_ERROR("Buffer allocation failure !!!");
        return FGDMA_OPS_ALLOCATE_FAILED;
    }

    /* 启动GDMA控制器，然后才开始配置GDMA通道 */
    err = FGdmaStart(&gdma);
    if (FGDMA_SUCCESS != err)
    {
        ret = FGDMA_OPS_CHAN_TRANS_FAILED;
        goto free_mem_exit;
    }

    /* 依次配置各个GDMA通道 */
    for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
    {
        /* 分配一系列BDL描述符，每个描述符首地址都需要按128字节对齐 */
        gdma_bdl_list[chan_idx] = FMempMallocAlign(&memp, sizeof(FGdmaBdlDesc) * FGDMA_OPS_PRE_CHAN_BDL_NUM, FGDMA_ADDR_ALIGMENT); /* 起始地址对齐 */
        if (NULL == gdma_bdl_list[chan_idx])
        {
            FGDMA_ERROR("Buffer allocation failure !!!");
            ret = FGDMA_OPS_ALLOCATE_FAILED;
            goto free_mem_exit;
        }
        
        /* 获取通道默认配置，BDL操作模式 */
        gdma_chan_config[chan_idx] = FGDMA_DEFAULT_BDL_CHAN_CONFIG(start_chan + chan_idx,
                                     gdma_bdl_list[chan_idx],
                                     FGDMA_OPS_PRE_CHAN_BDL_NUM);

        /* 设置通道的读写优先级越来越高 */
        gdma_chan_config[chan_idx].rd_qos = (FGdmaOperPriority)((s32)FGDMA_OPER_PRIORITY0 + (s32)chan_idx);
        gdma_chan_config[chan_idx].wr_qos = (FGdmaOperPriority)((s32)FGDMA_OPER_PRIORITY0 + (s32)chan_idx);

        /* 申请分配通道 */
        err = FGdmaAllocateChan(&gdma, &gdma_chan[chan_idx], &gdma_chan_config[chan_idx]);
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CREATE_CHAN_FAILED;
            goto free_mem_exit;
        }
    }

    /* 每个通道分配两个BDL条目 */
    for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
    {
        FASSERT_MSG((2 == FGDMA_OPS_PRE_CHAN_BDL_NUM), "Each chan has two BDLS, but there is %d here", FGDMA_OPS_PRE_CHAN_BDL_NUM);

        err = FGdmaAppendBDLEntry(&gdma_chan[chan_idx],
                                  (uintptr)(src + pre_buf_len * (FGDMA_OPS_PRE_CHAN_BDL_NUM * chan_idx)),
                                  (uintptr)(dst + pre_buf_len * (FGDMA_OPS_PRE_CHAN_BDL_NUM * chan_idx)),
                                  pre_buf_len); /* 配置通道的第一条BDL */
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }

        err = FGdmaAppendBDLEntry(&gdma_chan[chan_idx],
                                  (uintptr)(src + pre_buf_len * (FGDMA_OPS_PRE_CHAN_BDL_NUM * chan_idx + 1)),
                                  (uintptr)(dst + pre_buf_len * (FGDMA_OPS_PRE_CHAN_BDL_NUM * chan_idx + 1)),
                                  pre_buf_len); /* 配置通道的第二条BDL */
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }
    }

    if (wait_end_in_irq)
    {
        int ret;
        /* 为所有参与搬移的通道注册中断回调函数 */
        for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
        {

            FGdmaOpsSetupPrivateInterrupt(&gdma,chan_idx);
            
            dma_chan_trans_end[start_chan + chan_idx] = FALSE;
            FGdmaChanRegisterEvtHandler(&gdma_chan[chan_idx],
                                        FGDMA_CHAN_EVT_TRANS_END,
                                        FGdmaOpsDMATransferEnd,
                                        NULL);
        }
    }

    /* 依次启动所有GDMA通道 */
    for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
    {
        err = FGdmaBDLTransfer(&gdma_chan[chan_idx]);
        if (FGDMA_SUCCESS != err)
        {
            ret = FGDMA_OPS_CHAN_TRANS_FAILED;
            goto free_chan_exit;
        }
    }

    /* 等待所有通道传输完成 */
    for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
    {
        FGdmaWaitDMAChanEnd(&gdma_chan[chan_idx], bytes);
    }

    FCacheDCacheInvalidateRange((uintptr)dst, bytes);

    /* 打印传输完成后的内存 */
    if (bytes <= 256)
    {
        printf("after dma transfer ...\r\n");
        printf("src buf...\r\n");
        FtDumpHexByte((const u8 *)src, bytes);
        printf("dst buf...\r\n");
        FtDumpHexByte((const u8 *)dst, bytes);
    }

    /* 比较判断传输是否成功 */
    if (0 == memcmp(src, dst, bytes))
    {
        printf("Memcpy successfully tested !!!\r\n");
    }
    else
    {
        FGDMA_ERROR("The Memcpy test failed !!!");
        ret = FGDMA_OPS_MEMCPY_TEST_FAILED;
        goto free_chan_exit;
    }

free_chan_exit:
    /* 停止GDMA控制器工作并释放GDMA通道 */
    FGdmaStop(&gdma);
    for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
    {
        (void)FGdmaDellocateChan(&gdma_chan[chan_idx]);
    }

free_mem_exit:
    /* 释放之前申请的动态内存 */
    FMempFree(&memp, gdma_chan);
    FMempFree(&memp, gdma_chan_config);

    for (chan_idx = 0; chan_idx < chan_num; chan_idx++)
    {
        FMempFree(&memp, gdma_bdl_list[chan_idx]);
    }
    return ret;
}


int FGdmaOpsAutoTest(u32 id, boolean intr_en, u8 *src_addr, u8 *dst_addr, uintptr buf_len)
{
    int ret;

    ret = FGdmaOpsInit(id, intr_en);
    if (FGDMA_OPS_OK != ret)
    {
        return ret;
    }

    printf("memset src 0x%x = 0xaa ...\r\n", src_addr);
    memset(src_addr, 0xaa, buf_len);
    printf("memset dst 0x%x = 0xff ...\r\n", src_addr);
    memset(dst_addr, 0xff, buf_len);

    printf("Copy %ld bytes from 0x%x to 0x%x ...\r\n", buf_len, src_addr, dst_addr);
    /* copy data with all channels */
    ret = FGdmaOpsMemCopy(0, (u8 *)dst_addr, (u8 *)src_addr, buf_len);
    if (FGDMA_OPS_OK != ret)
    {
        return ret;
    }

    ret = FGdmaOpsDeInit();
    return ret;
}