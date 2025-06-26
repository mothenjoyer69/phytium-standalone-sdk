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
 * FilePath: gdma_abort_example.c
 * Date: 2023-03-27 14:54:41
 * Last Modified: 2024-06-07 10:24:29
 * Description:  This file is for gdma abort example function implmentation.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  2.0  liqiaozhong   2023/10/20   adapt to modified driver
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "fio.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fdebug.h"
#include "fkernel.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "faarch.h"
#include "fmmu.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fgdma.h"
#include "fgdma_hw.h"
#include "gdma_abort_example.h"
/************************** Constant Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef MIN
#define MIN(a, b) (((a) > (b)) ? (b) : (a))
#endif

#define FGDMA_DEBUG_TAG "GDMA-EXAMPLE"
#define FGDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)

/* user-define */
#define FGDMA_CONTROLLER_ID  FGDMA0_ID
#define FGDMA_WAIT_MODE      FGDMA_WAIT_INTR
#define FGDMA_CHAN_ID        0
#define FGDMA_CHAN_SRC_ADDR  0Xa0100000  /* should be aligned with both read and write burst size, defalut: 16-byte */
#define FGDMA_CHAN_DST_ADDR  0Xb0100000  /* should be aligned with both read and write burst size */
#define FGDMA_CHAN_TRANS_LEN 1024 * 1024 /* should be aligned with both read and write burst size */
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* system-define */
static FGdma gdma_instance;
static FGdmaConfig gdma_config;
static FGdmaChanConfig chan_config;
static u32 trans_end_flag = 0U;
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FGdmaChannelTransferEnd(FGdmaChanIrq *const chan_irq_info_p, void *args)
{   
    FGdmaChanIndex channel_id = chan_irq_info_p->chan_id;
    FGDMA_INFO("Channel: %d Transfer completed.\n", channel_id);
    trans_end_flag |= BIT(channel_id);
}

/* for GIC register */
/* if GDMA chennels share the same intr num of the controller */
static void FGdmaSetupShareInterrupt(FGdma *const gdma_instance_p)
{
    FASSERT(gdma_instance_p);
    FASSERT(gdma_instance_p->gdma_ready);

    u32 cpu_id = 0;
    GetCpuId(&cpu_id);
    FGDMA_INFO("cpu id is %d", cpu_id);

    FGdmaConfig gdma_config_p = gdma_instance_p->config;

    InterruptSetTargetCpus(gdma_config_p.irq_num[0], cpu_id);
    InterruptSetPriority(gdma_config_p.irq_num[0], gdma_config_p.irq_prority);

    /* register intr callback */
    InterruptInstall(gdma_config_p.irq_num[0],
                     FGdmaIrqHandler,
                     gdma_instance_p,
                     NULL);

    /* enable gdma irq */
    InterruptUmask(gdma_config_p.irq_num[0]);
    FGDMA_INFO("GDMA GIC interrupt register FINISH.");

    return;
}

/* if GDMA chennels have their own intr nums */
static void FGdmaSetupPrivateInterrupt(FGdma *const gdma_instance_p, FGdmaChanIndex channel_id)
{
    FASSERT(gdma_instance_p);
    FASSERT(gdma_instance_p->gdma_ready);
    FASSERT(channel_id < FGDMA_NUM_OF_CHAN);

    u32 cpu_id = 0;
    FGdmaConfig gdma_config_p = gdma_instance_p->config;

    InterruptSetTargetCpus(gdma_config_p.irq_num[channel_id], cpu_id);
    InterruptSetPriority(gdma_config_p.irq_num[channel_id], gdma_config_p.irq_prority);

    /* register intr callback */
    InterruptInstall(gdma_config_p.irq_num[channel_id],
                     FGdmaIrqHandlerPrivateChannel,
                     &gdma_instance_p->chan_irq_info[channel_id],
                     NULL);

    /* enable gdma irq */
    InterruptUmask(gdma_config_p.irq_num[channel_id]);
    FGDMA_INFO("GDMA GIC interrupt register FINISH.");

    return;
}

static FError FGdmaChanPollWaitTransEnd(FGdma *const gdma_instance_p, FGdmaChanIndex channel_id)
{
    int timeout = 1000000000;
    u32 chan_status;

    while (TRUE) /* wait in poll */
    {
        chan_status = FGdmaReadChanStatus(gdma_instance.config.base_addr, channel_id);
        if (chan_status & FGDMA_CHX_INT_STATE_TRANS_END) /* wait transfer end status */
        {
            break;
        }
        if (--timeout <= 0)
        {
            FGDMA_ERROR("Wait for a GDMA transfer TIMEOUT, DMA_Cx_STATE(0x2C): 0x%x.", chan_status);
            return FGDMA_ERR_COMMON;
        }
        __asm__ __volatile__("NOP");
    }
    FGDMA_INFO("Transfer FINISH.");

    return FGDMA_SUCCESS;
}

static FError FGdmaChanIntrWaitTransEnd(FGdma *const gdma_instance_p, FGdmaChanIndex channel_id)
{
    int timeout = 1000000000;
    u32 chan_status = 0;

    while (TRUE) /* wait trans_end_intr until timeout */
    {
        if (trans_end_flag & BIT(channel_id))
        {
            trans_end_flag &= ~BIT(channel_id);
            break;
        }
        if (--timeout <= 0)
        {
            chan_status = FGdmaReadChanStatus(gdma_instance.config.base_addr, channel_id);
            FGDMA_ERROR("Wait for a GDMA transfer TIMEOUT, DMA_Cx_STATE(0x2C): 0x%x.", chan_status);
            return FGDMA_ERR_COMMON;
        }
        __asm__ __volatile__("NOP");
    }
    FGDMA_INFO("Transfer FINISH.");

    return FGDMA_SUCCESS;
}

/* example function used in cmd */
int FGdmaAbortExample(void)
{
    FError ret = FGDMA_SUCCESS;
    FMmuMap(FGDMA_CHAN_SRC_ADDR,FGDMA_CHAN_SRC_ADDR,FGDMA_CHAN_TRANS_LEN,MT_NORMAL|MT_P_RW_U_NA|MT_NS) ;
    FMmuMap(FGDMA_CHAN_DST_ADDR,FGDMA_CHAN_DST_ADDR,FGDMA_CHAN_TRANS_LEN,MT_NORMAL|MT_P_RW_U_NA|MT_NS) ;
    
    /* setup GDMA controller */
    gdma_config = *FGdmaLookupConfig(FGDMA_CONTROLLER_ID);
    gdma_config.wait_mode = FGDMA_WAIT_MODE;
    ret = FGdmaCfgInitialize(&gdma_instance, &gdma_config);
    if (ret != FGDMA_SUCCESS)
    {
        FGDMA_ERROR("Failed to initialize gdma-%d. ret = 0x%x", FGDMA_CONTROLLER_ID, ret);
        goto exit;
    }

    /* setup GDMA chan */
    chan_config = FGDMA_DEFAULT_CHAN_CONFIG(); /* chan_config here cannot be pointer format */
    chan_config.trans_mode = FGDMA_OPER_DIRECT;
    chan_config.wait_mode = FGDMA_WAIT_MODE;
    chan_config.src_addr = FGDMA_CHAN_SRC_ADDR;
    chan_config.dst_addr = FGDMA_CHAN_DST_ADDR;
    chan_config.trans_length = FGDMA_CHAN_TRANS_LEN;

    memset((void *)FGDMA_CHAN_SRC_ADDR, 0xaa, chan_config.trans_length); /* transfer data set */
    memset((void *)FGDMA_CHAN_DST_ADDR, 0xff, chan_config.trans_length);
    
    ret = FGdmaChanConfigure(&gdma_instance, FGDMA_CHAN_ID, &chan_config);
    if (ret != FGDMA_SUCCESS)
    {
        FGDMA_ERROR("FAILURE to configure chan-%d. ret = 0x%x", FGDMA_CHAN_ID, ret);
        goto exit;
    }

    /* register GIC interrupt */
    if (chan_config.wait_mode == FGDMA_WAIT_INTR)
    {
        if (gdma_instance.config.caps & FGDMA_IRQ2_MASK)
        {
            FGdmaSetupPrivateInterrupt(&gdma_instance, FGDMA_CHAN_ID);
        }
        else if (gdma_config.caps & FGDMA_IRQ1_MASK)
        {
            FGdmaSetupShareInterrupt(&gdma_instance);
        }
        FGdmaChanRegisterEvtHandler(&gdma_instance,
                                    FGDMA_CHAN_ID,
                                    FGDMA_CHAN_EVT_TRANS_END,
                                    FGdmaChannelTransferEnd,
                                    NULL);
    }

    /* start GDMA chan transfer */
    printf("Start transfer.\r\n");
    FGdmaChanStartTrans(&gdma_instance, FGDMA_CHAN_ID);

    /* try to abort transfer before end */
    ret = FGdmaChanAbort(&gdma_instance, FGDMA_CHAN_ID);
    if (ret != FGDMA_SUCCESS)
    {
        FGDMA_ERROR("FGdmaChanAbort() ERROR.");
        goto exit;
    }
    printf("Issue abort instruction.\r\n");

    /* check if transmission was suspended, locate not-transferred data */
    u8 *ssrc = (u8 *)chan_config.src_addr;
    u8 *ddst = (u8 *)chan_config.dst_addr;
    fsize_t trans_loop;
    for (trans_loop = 0; trans_loop < chan_config.trans_length; trans_loop ++)
    {
        if (ssrc[trans_loop] != ddst[trans_loop])
            break;
        if (trans_loop == chan_config.trans_length - 1)
        {
            FGDMA_ERROR("Failure to abort OR transfer has finished before abort.");
            ret = FGDMA_ERR_COMMON;
            goto exit;
        }
    }
    printf("Wait seconds to check if transmission was really aborted.\r\n");

    /* delay 2s and then confirm if transmission was really aborted */
    fsleep_seconds(2);
    if (0 == memcmp((void *)chan_config.src_addr, (void *)chan_config.dst_addr, trans_loop)) /* check if transferred data is still right */
    {
        for (fsize_t loop = trans_loop; loop < chan_config.trans_length; loop ++) /* check if not-transferred data is still not-transferred */
        {
            if (ssrc[trans_loop] == ddst[trans_loop])
            {
                FGDMA_ERROR("Failure to Abort.");
                ret = FGDMA_ERR_COMMON;
                goto exit;
            }
        }
    }
    printf("Transfer is aborted successfully.\r\n");

    /* start GDMA chan transfer again, and channel continues to transfer the rest data */
    FGdmaChanStartTrans(&gdma_instance, FGDMA_CHAN_ID);
    printf("Continue to transfer the rest data.\r\n");

    /* wait transfer end */
    if (chan_config.wait_mode == FGDMA_WAIT_INTR)
        ret = FGdmaChanIntrWaitTransEnd(&gdma_instance, FGDMA_CHAN_ID);
    else if (chan_config.wait_mode == FGDMA_WAIT_POLL)
        ret = FGdmaChanPollWaitTransEnd(&gdma_instance, FGDMA_CHAN_ID);
    if (ret != FGDMA_SUCCESS)
    {
        FGDMA_ERROR("chan-%d wait transfer end TIMEOUT.", FGDMA_CHAN_ID);
        goto exit;
    }

    /* check if the transfer result is right */
    DSB(); /* memory barrier operation */
    if (0 == memcmp((void *)chan_config.src_addr, (void *)chan_config.dst_addr, chan_config.trans_length))
    {
        FGDMA_INFO("Transfer SUCCESS.");
    }
    else
    {
        FGDMA_ERROR("Transfer result WRONG.");
        ret = FGDMA_ERR_COMMON;
        goto exit;
    }
    printf("Transfer finish, and result is correct.\r\n");

exit:
    FGdmaGlobalStop(&gdma_instance);
    FGdmaDeInitialize(&gdma_instance);
    FMmuUnMap(FGDMA_CHAN_SRC_ADDR,FGDMA_CHAN_TRANS_LEN) ;
    FMmuUnMap(FGDMA_CHAN_DST_ADDR,FGDMA_CHAN_TRANS_LEN) ;
    

    /* print message on example run result */
    if (ret == FGDMA_SUCCESS)
    {
        printf("%s@%d: GDMA abort example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: GDMA abort example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}