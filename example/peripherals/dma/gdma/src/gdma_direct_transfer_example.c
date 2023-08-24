/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: gdma_direct_transfer_example.c
 * Date: 2023-03-27 14:54:41
 * LastEditTime: 2023-03-28 17:46:17
 * Description:  This file is for gdma direct mode transfer example function implmentation.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2023/3/28    first commit
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "fio.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fcpu_info.h"

#ifdef __aarch64__
#include "faarch64.h"
#else
#include "faarch32.h"
#endif

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fgdma.h"
#include "fgdma_hw.h"
#include "common_gdma.h"
#include "gdma_direct_transfer_example.h"
/************************** Constant Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define MIN(a, b) (((a) > (b)) ? (b) : (a))
#define FGDMA_CONTROLLER_ID FGDMA0_ID
#define FGDMA_TRANS_BYTE 256
#define FGDMA_CHANNEL_ID 0
#define FGDMA_WAIT_MODE 1 /* 0 for poll mode, 1 for interrput mode */
#define FGDMA_TEST_BURST_SIZE FGDMA_BURST_SIZE_4_BYTE 
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* variables used in example */
static FGdma gdma_instance;
static FGdmaConfig gdma_config;
static FGdmaChan gdma_chan;
static FGdmaChanConfig gdma_chan_config;
static u8 src_buf[FGDMA_TRANS_BYTE] __attribute__((aligned(FGDMA_GET_BURST_BYTE(FGDMA_TEST_BURST_SIZE)))) = {0};
static u8 dst_buf[FGDMA_TRANS_BYTE] __attribute__((aligned(FGDMA_GET_BURST_BYTE(FGDMA_TEST_BURST_SIZE)))) = {0};
static u8 ref_buf[FGDMA_TRANS_BYTE] __attribute__((aligned(FGDMA_GET_BURST_BYTE(FGDMA_TEST_BURST_SIZE)))) = {0};
static u32 trans_end_flag = 0U;
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FGdmaChannelTransferEnd(FGdmaChan *const chan, void *args)
{
    FGDMA_INFO("Channel: %d Transfer completed.\n", chan->config.chan_id);
    trans_end_flag |= BIT(chan->config.chan_id);
}

/* if GDMA chennels share the same intr num of the controller */
static void FGdmaSetupShareInterrupt(FGdma *const instance)
{
    FASSERT(instance);
    const FGdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    FGDMA_INFO("cpu id is %d", cpu_id) ;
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

    return;
}
/* if GDMA chennels have their own intr nums */
static void FGdmaSetupPrivateInterrupt(FGdmaChan *const chan)
{
    FASSERT(chan);
    
    FGdmaChanIndex chan_id = chan->config.chan_id;
    FGdma *instance = chan->gdma;
    const FGdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;
    u32 cpu_id = 0;

    FGDMA_INFO("FGdmaOpsSetupPrivateInterrupt start to create channel");
    FGDMA_INFO("config->irq_num[%d] is %d",chan_id, config->irq_num[chan_id]);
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

    return;
}

static int FGdmaDirectChannelAlloc(FGdma *const instance, 
                                   FGdmaChan *const chan, 
                                   FGdmaChanConfig *const chan_config, 
                                   FGdmaChanIndex chan_id,
                                   FGdmaWaitEnd wait_mode)
{
    FASSERT(instance);
    FASSERT(chan);
    FASSERT(chan_config);

    int ret = 0;

    *chan_config = FGDMA_DEFAULT_DIRECT_CHAN_CONFIG(chan_id);
    chan_config->wait_mode = wait_mode;
    chan_config->rd_qos = (FGdmaOperPriority)((s32)FGDMA_OPER_PRIORITY0); /* set the read/write priority */
    chan_config->wr_qos = (FGdmaOperPriority)((s32)FGDMA_OPER_PRIORITY0);

    ret = FGdmaAllocateChan(instance, chan, chan_config); /* request channel alloc */
    if (FGDMA_SUCCESS != ret)
    {
        return FGDMA_EXAMPLE_CREATE_CHAN_FAILED;
    }

    if (chan_config->wait_mode == FGDMA_WAIT_INTR)
    {
        if (gdma_instance.config.caps & FGDMA_IRQ2_MASK )
        {
            FGdmaSetupPrivateInterrupt(chan);
        }
        trans_end_flag &= ~BIT(chan_id);
        FGdmaChanRegisterEvtHandler(chan,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaChannelTransferEnd,
                                    NULL);
    }
    
    return ret;
}

static int FGdmaDirectChannelTransfer(FGdmaChan *const chan, const u8 *src, u8 *dst, fsize_t trans_len)
{
    FASSERT(chan);
    FASSERT(src);
    FASSERT(dst);
    
    int ret = 0;
    u32 status;
    u32 chan_status;
    int timeout = 10000;
    FGdma *const instance_p = chan->gdma;
    uintptr base_addr = instance_p->config.base_addr;
    FGdmaChanIndex chan_id = chan->config.chan_id;

    FGdmaDumpRegisterVals(base_addr, 0);
    ret = FGdmaDirectTransfer(chan, (uintptr)src, (uintptr)dst, trans_len);
    if (FGDMA_SUCCESS != ret)
    {
        FGDMA_ERROR("Transfer failed in channel: %d", chan_id);
        return FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    if (chan->config.wait_mode == FGDMA_WAIT_INTR)
    {
        /* wait trans_end_intr until timeout */
        while (TRUE)
        {
            if ((trans_end_flag & BIT(chan_id)) == BIT(chan_id))
            {
                trans_end_flag &= ~BIT(chan_id);
                break;
            }

            if (--timeout <= 0)
            {
                break;
            }
            fsleep_microsec(10);
        }
    } 
    else if (chan->config.wait_mode == FGDMA_WAIT_POLL)
    {
        /* wait DMA end by poll */
        while (TRUE)
        {
            status = FGdmaReadStatus(base_addr);
            chan_status = FGdmaReadChanStatus(base_addr, chan_id);
            if (chan_status & FGDMA_CHX_INT_STATE_TRANS_END) /* wait transfer end status */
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

    if (timeout > 0)
    {
        FGDMA_INFO("DMA transfer finished !!!");
    }
    else
    {
        ret = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
        FGDMA_ERROR("Wait for a DMA transfer to time out !!! status: 0x%x chan status: 0x%x",
                    FGdmaReadStatus(base_addr),
                    FGdmaReadChanStatus(base_addr, chan_id));
    }

    DSB(); /* memory barrier operation */

    return ret;
}
/* function of GDMA direct transfer example, 
   Note: make sure all resource allocated in FGdmaDirectTransferExample() has been de-allocated before exit */
int FGdmaDirectTransferExample(void)
{
    int ret = FGDMA_EXAMPLE_OK;

    /* setup GDMA controller */
    gdma_config = *FGdmaLookupConfig(FGDMA_CONTROLLER_ID);
    ret = FGdmaCfgInitialize(&gdma_instance, &gdma_config); /* init GDMA controller */
    if (FGDMA_SUCCESS != ret)
    {
        FGDMA_ERROR("Failed to initialize gdma-%d. 0x%x", FGDMA_CONTROLLER_ID, ret);
        return FGDMA_EXAMPLE_INIT_FAILED;
    }

    if(gdma_config.caps & FGDMA_IRQ1_MASK)
    {
        FGdmaSetupShareInterrupt(&gdma_instance); /* setup interrupt when all GDMA channels share a single interrupt num */
    }

    ret = FGdmaStart(&gdma_instance); /* enable GDMA controller */
    if (FGDMA_SUCCESS != ret)
    {
        ret = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
        FGdmaStop(&gdma_instance);
        goto exit;
    }

    /* channel alloc */
    if (FGDMA_WAIT_MODE == 1)
    {
        ret = FGdmaDirectChannelAlloc(&gdma_instance, &gdma_chan, &gdma_chan_config, FGDMA_CHANNEL_ID, FGDMA_WAIT_INTR);
    }
    else
    {
        ret = FGdmaDirectChannelAlloc(&gdma_instance, &gdma_chan, &gdma_chan_config, FGDMA_CHANNEL_ID, FGDMA_WAIT_POLL);
    }

    if (FGDMA_SUCCESS != ret)
    {
        ret = FGDMA_EXAMPLE_ALLOCATE_FAILED;
        FGDMA_ERROR("Direct mode channel alloc error!!!");
        goto deinit;
    }

    /* first transfer operation */
    memset((void *)src_buf, 0xaa, FGDMA_TRANS_BYTE);
    memset((void *)ref_buf, 0xaa, FGDMA_TRANS_BYTE);
    memset((void *)dst_buf, 0xff, FGDMA_TRANS_BYTE);
    
    printf("<GDMA transfer with one channel>\r\n");
    printf("before dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src_buf, MIN(256, FGDMA_TRANS_BYTE));
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst_buf, MIN(256, FGDMA_TRANS_BYTE));

    ret = FGdmaDirectChannelTransfer(&gdma_chan, (u8 *)src_buf, (u8 *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        ret = FGDMA_EXAMPLE_ALLOCATE_FAILED;
        FGDMA_ERROR("The first direct transfer failed!!!");
    }

    printf("after dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src_buf, MIN(256, FGDMA_TRANS_BYTE));
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst_buf, MIN(256, FGDMA_TRANS_BYTE));

    if ((0 == memcmp((void *)src_buf, (void *)ref_buf, FGDMA_TRANS_BYTE)) && (0 == memcmp((void *)dst_buf, (void *)ref_buf, FGDMA_TRANS_BYTE)))
    {
        printf("The first direct transfer finish!!!\r\n");
    }
    else
    {
        FGDMA_ERROR("The first direct transfer result is wrong!!!");
        ret = FGDMA_EXAMPLE_MEMCPY_TEST_FAILED;
    }

    /* second  transfer */
    memset((void *)src_buf, 0xbb, FGDMA_TRANS_BYTE);
    memset((void *)ref_buf, 0xbb, FGDMA_TRANS_BYTE);
    memset((void *)dst_buf, 0xcc, FGDMA_TRANS_BYTE);

    printf("<GDMA transfer with one channel>\r\n");
    printf("before dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src_buf, MIN(256, FGDMA_TRANS_BYTE));
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst_buf, MIN(256, FGDMA_TRANS_BYTE));

    ret = FGdmaDirectChannelTransfer(&gdma_chan, (u8 *)src_buf, (u8 *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        ret = FGDMA_EXAMPLE_ALLOCATE_FAILED;
        FGDMA_ERROR("The second direct transfer failed!!!");
    }

    printf("after dma transfer ...\r\n");
    printf("src buf...\r\n");
    FtDumpHexByte((const u8 *)src_buf, MIN(256, FGDMA_TRANS_BYTE));
    printf("dst buf...\r\n");
    FtDumpHexByte((const u8 *)dst_buf, MIN(256, FGDMA_TRANS_BYTE));

    if ((0 == memcmp((void *)src_buf, (void *)ref_buf, FGDMA_TRANS_BYTE)) && (0 == memcmp((void *)dst_buf, (void *)ref_buf, FGDMA_TRANS_BYTE)))
    {
        printf("The second direct transfer finish!!!\r\n");
    }
    else
    {
        FGDMA_ERROR("The second direct transfer result is wrong!!!");
        ret = FGDMA_EXAMPLE_MEMCPY_TEST_FAILED;
    }

deinit:
    /* deinit */
    FGdmaStop(&gdma_instance);
    (void)FGdmaDellocateChan(&gdma_chan);
exit:
    FGdmaDeInitialize(&gdma_instance);
    InterruptMask(gdma_config.irq_num[0]);
    
    /* print message on example run result */
    if (0 == ret)
    {
        printf("%s@%d: GDMA direct transfer example success!!!\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: GDMA direct transfer example failed!!!, ret = %d\r\n", __func__, __LINE__, ret);
    }

    return 0;
}