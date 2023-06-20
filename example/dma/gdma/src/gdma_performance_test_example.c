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
 * FilePath: gdma_performance_test_example.c
 * Date: 2023-03-27 14:54:41
 * LastEditTime: 2023-03-28 17:46:17
 * Description:  This file is for gdma performance test example function implmentation.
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
#include "fgeneric_timer.h"
#include "fmmu.h"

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
#include "gdma_performance_test_example.h"
/************************** Constant Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGDMA_CONTROLLER_ID FGDMA0_ID
#define FGDMA_TRANS_BYTE 1024 * 10 /* if not use cache, trans byte should be 4096-byte aligned */
#define FGDMA_BDL_NUM_PRE_CHANNEL 4
#define FGDMA_CHANNEL_ID 0
#define FGDMA_TRANS_TIMES 10 /* times of trans for one test */
#define FGDMA_USE_CACHE 1
/**************************** Type Definitions *******************************/
/* data structure used in example */
typedef struct
{
    u8 *src;
    u8 *dst;
    u32 byte;
} FGdmaBDLConfig;

typedef enum
{
    FGDMA_DIRECT_POLL_MODE = 0,
    FGDMA_DIRECT_INTR_MODE,
    FGDMA_BDL_POLL_MODE,
    FGDMA_BDL_INTR_MODE,
    FGDMA_CPU_MEMCPY,
    FGDMA_SELF_WRITE_MEMCPY
} FGdmaTransMode;
/************************** Variable Definitions *****************************/
/* variables used in example */
static FGdma gdma_instance;
static FGdmaConfig gdma_config;
static FGdmaChan gdma_chan;
static FGdmaChanConfig gdma_chan_config;
static FGdmaBdlDesc gdma_bdl_list[FGDMA_BDL_NUM_PRE_CHANNEL] __attribute__((aligned(FGDMA_ADDR_ALIGMENT))) = {0};
static FGdmaBDLConfig gdma_bdl_config[FGDMA_BDL_NUM_PRE_CHANNEL];
static u8 src_buf[FGDMA_TRANS_BYTE] __attribute__((aligned(4096))) = {0};
static u8 dst_buf[FGDMA_TRANS_BYTE] __attribute__((aligned(4096))) = {0};
static uintptr src_sram = 0x30C00000; /* SRAM start addr */
static uintptr dst_sram = (0x30C00000 + 1024 * 256); /* SRAM start addr + half of SRAM space */
static u32 trans_end_flag = 0U;
static u32 start_time;
static u32 time_cast;
static float trans_time = 0.0;
static float trans_speed = 0.0;
/************************** Function definitons ******************************/
static inline void FGdmaSetupSystick()
{
    GenericTimerStart(GENERIC_TIMER_ID0);
}

static inline u32 FGdmaGetTick()
{
    return GenericTimerRead(GENERIC_TIMER_ID0);
}

static void MyMemset(void *str, int c, fsize_t n)
{
    u32 *sstr = str;
    const fsize_t dword = n / sizeof(u32);
    for (fsize_t loop = 0; loop < dword; loop++)
    {
        *sstr++ = (u32)c;
    }
}

static void MyMemcpy(void *dst, const void *src, fsize_t byte)
{
    u32 *ddst = dst;
    const u32 *ssrc = src;
    const fsize_t dword = byte / sizeof(u32);
    for (fsize_t loop = 0; loop < dword; loop++)
    {
        *ddst++ = *ssrc++;
    }
}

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

static int FGdmaBDLChannelAlloc(FGdma *const instance, 
                                FGdmaChan *const chan, 
                                FGdmaChanConfig *const chan_config, 
                                FGdmaChanIndex chan_id,
                                FGdmaWaitEnd wait_mode,
                                FGdmaBdlDesc *const bdl_list,
                                FGdmaBDLConfig *const bdl_config,
                                u32 buf_num)
{
    FASSERT(instance);
    FASSERT(chan);
    FASSERT(chan_config);
    FASSERT(bdl_config);

    int ret = 0;

    *chan_config = FGDMA_DEFAULT_BDL_CHAN_CONFIG(chan_id, bdl_list, buf_num);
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
        if (gdma_instance.config.caps & FGDMA_IRQ2_MASK)
        {
            FGdmaSetupPrivateInterrupt(chan);
        }
        trans_end_flag &= ~BIT(chan_id);
        FGdmaChanRegisterEvtHandler(chan,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaChannelTransferEnd,
                                    NULL);
    }

    /* set BDL address one by one */                             
    for (fsize_t loop = 0; loop < buf_num; loop++)
    {
        ret = FGdmaAppendBDLEntry(chan,
                                  (uintptr)bdl_config[loop].src,
                                  (uintptr)bdl_config[loop].dst,
                                  bdl_config[loop].byte);
        if (FGDMA_SUCCESS != ret)
        {
            return FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
        }
    }
    return ret;
}

static int FGdmaBDLChannelTransfer(FGdmaChan *const chan)
{
    FASSERT(chan);
    
    int ret = 0;
    int timeout = 10000;
    u32 status; 
    u32 chan_status;
    FGdma *const instance_p = chan->gdma;
    uintptr base_addr = instance_p->config.base_addr;
    FGdmaChanIndex chan_id = chan->config.chan_id;


    FGdmaDumpRegisterVals(base_addr, 0);
    ret = FGdmaBDLTransfer(chan);
    if (FGDMA_SUCCESS != ret)
    {
        FGDMA_ERROR("BDL transfer failed in channel: %d", chan_id);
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
                /* wait transfer end status */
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

static int FGdmaPerformaceTest(FGdmaTransMode trans_mode, void * ssrc_buf, void * ddst_buf, fsize_t trans_len)
{
    int ret = 0;
    int err = 0;
    
    printf("Transfer ::: src->0x%x ::: dst->0x%x\n", ssrc_buf, ddst_buf);
    if (trans_mode == FGDMA_CPU_MEMCPY || trans_mode == FGDMA_SELF_WRITE_MEMCPY)
    {
        printf("No wait mode\n");
    }
    else if (trans_mode == FGDMA_DIRECT_POLL_MODE || trans_mode == FGDMA_BDL_POLL_MODE)
    {
        printf("Poll mode\n");
    }
    else if (trans_mode == FGDMA_DIRECT_INTR_MODE || trans_mode == FGDMA_BDL_INTR_MODE)
    {
        printf("Interrupt mode\n");
    }
    else
    {
        FGDMA_ERROR("Invaild wait_mode.");
        return FGDMA_EXAMPLE_INVALID_PARAM;
    }

    /* GDMA set */
    gdma_config = *FGdmaLookupConfig(FGDMA_CONTROLLER_ID);
    ret = FGdmaCfgInitialize(&gdma_instance, &gdma_config); /* init GDMA controller */
    if (FGDMA_SUCCESS != ret)
    {
        FGDMA_ERROR("Failed to initialize gdma-%d. 0x%x", FGDMA_CONTROLLER_ID, ret);
        err = FGDMA_EXAMPLE_INIT_FAILED;
    }

    if((gdma_config.caps & FGDMA_IRQ1_MASK) && (trans_mode == FGDMA_DIRECT_INTR_MODE || trans_mode == FGDMA_BDL_INTR_MODE))
    {
        FGdmaSetupShareInterrupt(&gdma_instance); /* setup interrupt when all GDMA channels share a single interrupt num */
    }

    if (trans_mode == FGDMA_DIRECT_POLL_MODE || trans_mode == FGDMA_DIRECT_INTR_MODE)
    {
        for (fsize_t loop = 0; loop < FGDMA_TRANS_TIMES; loop++)
        {
            ret = FGdmaStart(&gdma_instance);
            if (FGDMA_SUCCESS != ret)
            {         
                FGDMA_ERROR("Failed to start gdma-%d. 0x%x", FGDMA_CONTROLLER_ID, ret);
                err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
                continue;
            }

            if (trans_mode == FGDMA_DIRECT_INTR_MODE)
            {
                ret = FGdmaDirectChannelAlloc(&gdma_instance, 
                                              &gdma_chan, 
                                              &gdma_chan_config, 
                                              FGDMA_CHANNEL_ID,
                                              FGDMA_WAIT_INTR); 
            }
            else
            {
                ret = FGdmaDirectChannelAlloc(&gdma_instance, 
                                              &gdma_chan, 
                                              &gdma_chan_config, 
                                              FGDMA_CHANNEL_ID,
                                              FGDMA_WAIT_POLL); 
            }
            
            if (FGDMA_SUCCESS != ret)
            {
                FGDMA_ERROR("Number %d direct channel alloc error!!!", loop);
                err = FGDMA_EXAMPLE_ALLOCATE_FAILED;
                FGdmaStop(&gdma_instance);
                continue;
            }

            MyMemset(ssrc_buf, 'a' + loop, trans_len);
            MyMemset(ddst_buf, '0' + loop, trans_len);

            /* trans begin */
            start_time = GenericTimerRead(GENERIC_TIMER_ID0);
            ret = FGdmaDirectChannelTransfer(&gdma_chan, (u8 *)ssrc_buf, (u8 *)ddst_buf, trans_len);
            if (FGDMA_SUCCESS != ret)
            {
                err = FGDMA_EXAMPLE_ALLOCATE_FAILED;
                FGDMA_ERROR("Number %d direct transfer failed!!!", loop);
                FGdmaStop(&gdma_instance);
                (void)FGdmaDellocateChan(&gdma_chan);
                continue;
            }
            time_cast = time_cast + GenericTimerRead(GENERIC_TIMER_ID0) - start_time;

            /* trans end */
            if (0 == memcmp((void *)ssrc_buf, (void *)ddst_buf, trans_len))
            {
                printf("Transfer %d result is right.\r\n", loop);
            }
            else
            {
                FGDMA_ERROR("Transfer %d result is wrong!!!", loop);
                err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
            }

            FGdmaStop(&gdma_instance);
            (void)FGdmaDellocateChan(&gdma_chan);
        }

        /* data handle */
        trans_time = (float)time_cast / GenericTimerFrequecy();
        trans_speed = (float)trans_len * FGDMA_TRANS_TIMES / 1024 / 1024 / trans_time;
        printf("Direct mode ::: %ld B ::: %.2f MB/s\n\n", trans_len, trans_speed);

        /* deinit */
        FGdmaDeInitialize(&gdma_instance);
        time_cast = 0;
    }
    else if (trans_mode == FGDMA_BDL_POLL_MODE || trans_mode == FGDMA_BDL_INTR_MODE)
    {
        fsize_t trans_len_pre_bdl = trans_len / FGDMA_BDL_NUM_PRE_CHANNEL;

        /* set BDL config */
        for (fsize_t loop = 0; loop < FGDMA_BDL_NUM_PRE_CHANNEL; loop++) 
        {
            gdma_bdl_config[loop].src = (ssrc_buf + trans_len_pre_bdl * loop);
            gdma_bdl_config[loop].dst = (ddst_buf + trans_len_pre_bdl * loop);
            gdma_bdl_config[loop].byte = trans_len_pre_bdl;
        }

        for (fsize_t loop = 0; loop < FGDMA_TRANS_TIMES; loop++)
        {
            ret = FGdmaStart(&gdma_instance);
            if (FGDMA_SUCCESS != ret)
            {         
                FGDMA_ERROR("Failed to start gdma-%d. 0x%x", FGDMA_CONTROLLER_ID, ret);
                err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
                continue;
            }
            if (trans_mode == FGDMA_BDL_INTR_MODE)
            {
                ret = FGdmaBDLChannelAlloc(&gdma_instance, 
                                          &gdma_chan, 
                                          &gdma_chan_config, 
                                          FGDMA_CHANNEL_ID,
                                          FGDMA_WAIT_INTR,
                                          gdma_bdl_list,
                                          gdma_bdl_config,
                                          FGDMA_BDL_NUM_PRE_CHANNEL);
            }
            else
            {
                ret = FGdmaBDLChannelAlloc(&gdma_instance, 
                                          &gdma_chan, 
                                          &gdma_chan_config, 
                                          FGDMA_CHANNEL_ID,
                                          FGDMA_WAIT_POLL,
                                          gdma_bdl_list,
                                          gdma_bdl_config,
                                          FGDMA_BDL_NUM_PRE_CHANNEL);
            }
            
            if (FGDMA_SUCCESS != ret)
            {
                err = FGDMA_EXAMPLE_ALLOCATE_FAILED;
                FGDMA_ERROR("BDL mode channel alloc error!!!");
                FGdmaStop(&gdma_instance);
                continue;
            }

            MyMemset(ssrc_buf, 'a' + loop, trans_len);
            MyMemset(ddst_buf, '0' + loop, trans_len);

            /* trans begin */
            start_time = GenericTimerRead(GENERIC_TIMER_ID0); 
            ret = FGdmaBDLChannelTransfer(&gdma_chan);
            if (FGDMA_SUCCESS != ret)
            {
                err = FGDMA_EXAMPLE_ALLOCATE_FAILED;
                FGDMA_ERROR("Number %d BDL transfer failed!!!", loop);
                FGdmaStop(&gdma_instance);
                (void)FGdmaDellocateChan(&gdma_chan);
                continue;
            }
            time_cast = time_cast + GenericTimerRead(GENERIC_TIMER_ID0) - start_time;

            /* trans end */
            if (0 == memcmp((void *)ssrc_buf, (void *)ddst_buf, trans_len))
            {
                printf("Transfer %d result is right.\r\n", loop);
            }
            else
            {
                FGDMA_ERROR("Transfer %d result is wrong!!!", loop);
                err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
            }

            FGdmaStop(&gdma_instance);
            (void)FGdmaDellocateChan(&gdma_chan);
        }

        /* data handle */
        trans_time = (float)time_cast / GenericTimerFrequecy();
        trans_speed = (float)trans_len * FGDMA_TRANS_TIMES / 1024 / 1024 / trans_time;
        printf("BDL mode ::: transfer %ld B ::: %.2f MB/s\n\n", trans_len, trans_speed);

        /* deinit */
        FGdmaDeInitialize(&gdma_instance);
        time_cast = 0;
    }
    else if (trans_mode == FGDMA_CPU_MEMCPY)
    {
        
        for (fsize_t loop = 0; loop < FGDMA_TRANS_TIMES; loop++)
        {
            memset(ssrc_buf, 'a' + loop, trans_len);
            memset(ddst_buf, '0' + loop, trans_len);

            start_time = GenericTimerRead(GENERIC_TIMER_ID0);
            memcpy(ddst_buf, ssrc_buf, trans_len);
            DSB();
            time_cast = time_cast + GenericTimerRead(GENERIC_TIMER_ID0) - start_time;

        }
        trans_time = (float)time_cast / GenericTimerFrequecy();
        trans_speed = (float)trans_len * FGDMA_TRANS_TIMES / 1024 / 1024 / trans_time;
        printf("time_cast: %.6f", trans_time);
        printf("CPU memcpy ::: transfer %ld B ::: %.2f MB/s\n\n", trans_len, trans_speed);
        time_cast = 0;
    }
    else if (trans_mode == FGDMA_SELF_WRITE_MEMCPY)
    {
        for (fsize_t loop = 0; loop < FGDMA_TRANS_TIMES; loop++) 
        {
            MyMemset(ssrc_buf, 'a' + loop, trans_len);
            MyMemset(ddst_buf, '0' + loop, trans_len);
            
            start_time = GenericTimerRead(GENERIC_TIMER_ID0);
            MyMemcpy(dst_buf, src_buf, trans_len);
            DSB();
            time_cast = time_cast + GenericTimerRead(GENERIC_TIMER_ID0) - start_time;
        }
        trans_time = (float)time_cast / GenericTimerFrequecy();
        trans_speed = (float)trans_len * FGDMA_TRANS_TIMES / 1024 / 1024 / trans_time;
        printf("Self write memcpy ::: transfer %ld B ::: %.2f MB/s\n\n", trans_len, trans_speed);
        time_cast = 0;
    }
    else
    {
        FGDMA_ERROR("Invaild trans_mode.");
        return FGDMA_EXAMPLE_INVALID_PARAM;
    }

    return err;
}
/************************** Mian Function *****************************************/
int FGdmaPerformanceTestExample(void)
{
    int ret = FGDMA_EXAMPLE_OK;
    int err = 0;
    FASSERT(FGDMA_TRANS_BYTE <= 1024 * 256); /* SRAM sapce is 512 KB which means transfer length should be less than 256 KB*/

#ifdef CONFIG_TARGET_ARMV8_AARCH64
    if (FGDMA_USE_CACHE)
    {
        FSetTlbAttributes((uintptr)src_sram, FGDMA_TRANS_BYTE, MT_NORMAL | MT_RW | MT_NS); /* change XRAM trans sapce into normal mode */
        FSetTlbAttributes((uintptr)dst_sram, FGDMA_TRANS_BYTE, MT_NORMAL | MT_RW | MT_NS);
    }
    else
    {
        FSetTlbAttributes((uintptr)src_sram, FGDMA_TRANS_BYTE, MT_DEVICE_NGNRE | MT_RW | MT_NS); /* change all trans sapce into device mode */
        FSetTlbAttributes((uintptr)dst_sram, FGDMA_TRANS_BYTE, MT_DEVICE_NGNRE | MT_RW | MT_NS); /* cache will not work in device mode */
        FSetTlbAttributes((uintptr)src_buf, FGDMA_TRANS_BYTE, MT_DEVICE_NGNRE | MT_RW | MT_NS);
        FSetTlbAttributes((uintptr)src_buf, FGDMA_TRANS_BYTE, MT_DEVICE_NGNRE | MT_RW | MT_NS);
    }
#else
    if (FGDMA_USE_CACHE)
    {
        FSetTlbAttributes((uintptr)src_sram, FGDMA_TRANS_BYTE, NORMAL_MEM); /* change XRAM trans sapce into normal mode */
        FSetTlbAttributes((uintptr)dst_sram, FGDMA_TRANS_BYTE, NORMAL_MEM);
    }
    else
    {
        FSetTlbAttributes((uintptr)src_sram, FGDMA_TRANS_BYTE, DEVICE_MEM); /* change all trans sapce into device mode */
        FSetTlbAttributes((uintptr)dst_sram, FGDMA_TRANS_BYTE, DEVICE_MEM); /* cache will not work in device mode */
        FSetTlbAttributes((uintptr)src_buf, FGDMA_TRANS_BYTE, DEVICE_MEM);
        FSetTlbAttributes((uintptr)src_buf, FGDMA_TRANS_BYTE, DEVICE_MEM);
    }
#endif

    FGdmaSetupSystick(); /* enable system tick function */

    /* case: compare transfer speed between direct mode transfer, BDL mode transfer and self write memcpy function */
    /* direct mode */
    ret = FGdmaPerformaceTest(FGDMA_DIRECT_POLL_MODE, (void *)src_buf, (void *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }
    ret = FGdmaPerformaceTest(FGDMA_DIRECT_POLL_MODE, (void *)src_sram, (void *)dst_sram, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    ret = FGdmaPerformaceTest(FGDMA_DIRECT_INTR_MODE, (void *)src_buf, (void *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    ret = FGdmaPerformaceTest(FGDMA_DIRECT_INTR_MODE, (void *)src_sram, (void *)dst_sram, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    /* BDL mode */
    ret = FGdmaPerformaceTest(FGDMA_BDL_POLL_MODE, (void *)src_buf, (void *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    ret = FGdmaPerformaceTest(FGDMA_BDL_POLL_MODE, (void *)src_sram, (void *)dst_sram, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    ret = FGdmaPerformaceTest(FGDMA_BDL_INTR_MODE, (void *)src_buf, (void *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    ret = FGdmaPerformaceTest(FGDMA_BDL_INTR_MODE, (void *)src_sram, (void *)dst_sram, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }
    
    /* self memcpy */
    ret = FGdmaPerformaceTest(FGDMA_SELF_WRITE_MEMCPY, (void *)src_buf, (void *)dst_buf, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    ret = FGdmaPerformaceTest(FGDMA_SELF_WRITE_MEMCPY, (void *)src_sram, (void *)dst_sram, FGDMA_TRANS_BYTE);
    if (FGDMA_SUCCESS != ret)
    {
        err = FGDMA_EXAMPLE_CHAN_TRANS_FAILED;
    }

    if (0 == err)
    {
        printf("%s@%d: GDMA direct transfer example success!!!\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: GDMA direct transfer example failed!!!, ret = %d\r\n", __func__, __LINE__, ret);
    }

    return err;
}