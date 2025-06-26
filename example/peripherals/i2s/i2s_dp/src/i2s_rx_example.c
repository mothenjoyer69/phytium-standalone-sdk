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
 * FilePath: i2s_dp_example.c
 * Created Date: 2023-07-10 10:25:00
 * Last Modified: 2024-04-19 18:17:20
 * Description:  This file is for the I2S DP RX example function implmentation.
 *
 * Modify History:
 *  Ver       Who             Date         Changes
 * -----   ----------       --------     ---------------------------------
 *  1.0   wangzongqiang    2023/07/23    init
 *  1.1   liqiaozhong      2023/12/19    solve bdl miss intr issue
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "fparameters.h"
#include "fparameters_comm.h"

#include "fassert.h"
#include "finterrupt.h"
#include "fcache.h"
#include "fmemory_pool.h"
#include "fcpu_info.h"
#include "fio_mux.h"

#include "fddma.h"
#include "fddma_hw.h"
#include "fddma_bdl.h"
#include "fes8336.h"
#include "fi2s.h"
#include "fi2s_hw.h"

#include "fdcdp.h"
#include "fdc.h"
#include "fdp_hw.h"
#include "fdc_hw.h"

#include "i2s_rx_example.h"
/***************** Macros (Inline Functions) Definitions *********************/
static FI2s i2s_ctrl;
static FI2sConfig i2s_config;
static FDdma ddmac;
static FDdmaConfig ddmac_config;
static FDdmaBdlDesc *bdl_desc_list_g;
static FMemp memp;
static u8 memp_buf[SZ_4M] = {0};

/*音频文件存放地址*/
static  u32 rx_channel = 1; /* 接收通道为DDMA通道1 */
static  u32 tx_channel = 0; /* 接收通道为DDMA通道0 */
#define PER_BUFFER_SIZE      16384/*录制时每个buffer的大小，单位字节*/
#define TX_RX_BUF_LEN         100* 16384/*录制时总buffer的大小，一共10个buff,单位字节*/
static FEs8336Controller fes8336 =
{
    .fes8336_device.name = "es8336",
    .dev_type = DEV_TYPE_MIO,
    .controller_id = FMIO14_ID,
};
static volatile boolean rx_dma_done = FALSE;
static volatile boolean tx_dma_done = FALSE;
static FDdmaChanConfig rx_config = {0};
static FDdmaChanConfig tx_config = {0};

static const u32 ddma_ctrl_id = FDDMA2_I2S_ID;
static const u32 i2s_ctrl_id = FI2S0_ID;

static u32 rx_buf[TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};

/***************** functions*************************************************/
static void FI2sReceiveFlowCallback(void *param)
{
    _UNUSED FI2s *instance_p = (FI2s *)param;
    return;
}

static void FI2sReceiveIdleCallback(void *param)
{
    _UNUSED FI2s *instance_p = (FI2s *)param;
    return;
}

static void FI2sIrqSet(FI2s *instance_p)
{
    FASSERT(instance_p != NULL);

    u32 cpu_id;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);

    FI2sRegisterInterruptHandler(instance_p, FI2S_INTR_RECEIVE_FO, FI2sReceiveFlowCallback, (void *)instance_p);
    FI2sRegisterInterruptHandler(instance_p, FI2S_INTR_RECEIVE_FE, FI2sReceiveIdleCallback, (void *)instance_p);

    InterruptSetPriority(instance_p->config.irq_num, 0);
    InterruptInstall(instance_p->config.irq_num, FI2sIntrHandler, instance_p, "I2S");
    InterruptUmask(instance_p->config.irq_num);

    return;
}

static void FI2sIrqAllEnable(FI2s *instance_p)
{
    FI2SIntrEventType event_type = FI2S_INTR_TRANS_FO;

    for (event_type = FI2S_INTR_RECEIVE_FO; event_type <= FI2S_INTR_RECEIVE_FE; event_type++)
    {
        FI2sEnableIrq(instance_p, event_type);
    }

    return;
}

static void FDdmaRxDMADone()
{
    /* RX done */
    printf("RX done.\r\n");
    rx_dma_done = TRUE;
    return;
}

static void FDdmaTxDMADone()
{
    printf("TX done.\r\n");
    tx_dma_done = TRUE;
    return;
}

static void FDdmaSetupInterrupt(FDdma *const instance)
{
    FASSERT(instance);

    FDdmaConfig *config = &instance->config;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(config->irq_num, cpu_id);

    InterruptSetPriority(config->irq_num, config->irq_prority);
    /* register intr callback */
    InterruptInstall(config->irq_num,
                     FDdmaIrqHandler,
                     instance,
                     NULL);

    /* enable ddma0 irq */
    InterruptUmask(config->irq_num);

    return;
}

FError FI2sRxEs8336Init(u32 word_length)
{
    FError ret = FES8336_SUCCESS;

    FIOMuxInit();
    FIOPadSetI2sMux();
    u32 volumel = 0x1;

    ret = FEs8336DevRegister(&fes8336.fes8336_device); 
    if (FT_SUCCESS != ret)
    {
        printf("ES8336 dev register failed.\r\n");
        return ret;
    }

    ret = FDeviceInit(&fes8336.fes8336_device);
    if (FT_SUCCESS != ret)
    {
        printf("ES8336 dev init failed.\r\n");
        return ret;
    }

    ret = FDeviceOpen(&fes8336.fes8336_device, FDEVICE_FLAG_RDWR);
    if (FT_SUCCESS != ret)
    {
        printf("ES8336 dev open failed.\r\n");
        return ret;
    }

    ret = FDeviceControl(&fes8336.fes8336_device, FES8336_SET_FORMAT, &word_length); /* 设置ES8336工作模式 */
    if (FT_SUCCESS != ret)
    {
        printf("Set the ES8336 word length failed.\r\n");
        return ret;
    }

    ret = FDeviceControl(&fes8336.fes8336_device, FES8336_SET_VOLUMEL, &volumel); /* 设置ES8336工作模式 */
    if (FT_SUCCESS != ret)
    {
        printf("Set the ES8336 volumel failed.\r\n");
        return ret;
    }
    
    return ret;
}

FError FI2sRxInit(u32 word_length)
{
    FError ret = FI2S_SUCCESS;
    FI2s *instance = &i2s_ctrl;
    u32 i2s_id = i2s_ctrl_id; 

    memset(instance, 0, sizeof(*instance));
    memset(instance, 0, sizeof(i2s_config));
    instance->data_config.word_length = word_length;

    i2s_config = *FI2sLookupConfig(i2s_id);
    ret = FI2sCfgInitialize(instance, &i2s_config);
    if (FI2S_SUCCESS != ret)
    {
        printf("Init the i2s failed.\r\n");
        return ret;
    }

    FI2sClkOutDiv(instance, FI2S_SAMPLE_RATE_CD); 
    FI2sIrqSet(instance);
    FI2sIrqAllEnable(instance);
    FI2sTxRxEnable(instance, TRUE); /* 模块使能 */

    return ret;
}

FError FI2sRxDdmaInit(u32 id)
{
    FError ret = FI2S_SUCCESS;

    ddmac_config = *FDdmaLookupConfig(id);
    ret = FDdmaCfgInitialize(&ddmac, &ddmac_config);
    if (FI2S_SUCCESS != ret)
    {
        printf("DDMA config initialize failed.\r\n");
        return ret;
    }
    ret = FMempInit(&memp, memp_buf, memp_buf + sizeof(memp_buf)); /* 申请内存 */

    if (FI2S_SUCCESS != ret)
    {
        printf("I2S memp failed.\r\n");
    }

    return ret;
}

FError FI2sDdmaDeviceToMemoryCopy(u32 chan_id, u32 work_mode, uintptr src, fsize_t total_bytes, fsize_t per_buff_len)
{
    FError ret = FI2S_SUCCESS;
    fsize_t bdl_num = total_bytes / per_buff_len;

    FCacheDCacheFlushRange((uintptr)src, total_bytes);

    for (u32 chan = FDDMA_CHAN_0; chan < FDDMA_NUM_OF_CHAN; chan++) /* 清除中断 */
    {
        FDdmaClearChanIrq(ddmac_config.base_addr, chan, ddmac_config.caps);
    }

    FDdmaBdlDesc *bdl_desc_list = FMempMallocAlign(&memp, bdl_num * sizeof(FDdmaBdlDesc), FDDMA_BDL_ADDR_ALIGMENT); /* DDMA描述符首地址需128字节对齐 */
    if ((NULL == bdl_desc_list))
    {
        printf("FDdmaBdlDesc allocate failed.\r\n");
        return FDDMA_ERR_IS_USED;
    }
    memset(bdl_desc_list, 0, bdl_num * sizeof(FDdmaBdlDesc));

    FDdmaBdlDescConfig *bdl_desc_config = FMempCalloc(&memp, 1, bdl_num * sizeof(FDdmaBdlDescConfig));
    if ((NULL == bdl_desc_config))
    {
        printf("FDdmaBdlDescConfig allocate failed.\r\n");
        return FDDMA_ERR_IS_USED;
    }

    /* set BDL descriptors */
    for (fsize_t loop = 0; loop < bdl_num; loop++)
    {
        bdl_desc_config[loop].current_desc_num = loop;
        bdl_desc_config[loop].src_addr = (uintptr)(src + per_buff_len * loop);
        bdl_desc_config[loop].trans_length = per_buff_len;
    }
    bdl_desc_config[bdl_num - 1].ioc = TRUE;
    /* set BDL descriptor list with descriptor configs */
    for (fsize_t loop = 0; loop <  bdl_num; loop++)
    {
        FDdmaBDLSetDesc(bdl_desc_list, &bdl_desc_config[loop]);
    }

    rx_config.slave_id = 0U,
    rx_config.req_mode = work_mode;
    rx_config.ddr_addr = (uintptr)src;
    rx_config.dev_addr = i2s_config.base_addr + FI2S_RXDMA ;
    rx_config.trans_len = total_bytes;
    rx_config.timeout = 0xffff,
    rx_config.first_desc_addr = (uintptr)bdl_desc_list;
    rx_config.valid_desc_num = bdl_num;

    ret = FDdmaChanBdlConfigure(&ddmac, chan_id, &rx_config);
    if (ret !=  FI2S_SUCCESS)
    {
        printf("DDMA BDL configure failed.\r\n");
        return ret;
    }
    FMempFree(&memp, bdl_desc_config);
    return ret;
}

FError FI2sDdmaMemoryToDeviceCopy(u32 chan_id, u32 work_mode, uintptr src, fsize_t total_bytes, fsize_t per_buff_len)
{
    FError ret = FI2S_SUCCESS;
    fsize_t bdl_num = total_bytes / per_buff_len;

    FCacheDCacheFlushRange((uintptr)src, total_bytes);

    for (u32 chan = FDDMA_CHAN_0; chan < FDDMA_NUM_OF_CHAN; chan++) /* 清除中断 */
    {
        FDdmaClearChanIrq(ddmac_config.base_addr, chan, ddmac_config.caps);
    }
    FDdmaBdlDesc *bdl_desc_list = FMempMallocAlign(&memp, bdl_num * sizeof(FDdmaBdlDesc), FDDMA_BDL_ADDR_ALIGMENT); /* DDMA描述符首地址需128字节对齐 */
    if ((NULL == bdl_desc_list))
    {
        printf("FDdmaBdlDesc allocate failed.\r\n");
        return FDDMA_ERR_IS_USED;
    }
    memset(bdl_desc_list, 0, bdl_num * sizeof(FDdmaBdlDesc));
    bdl_desc_list_g = bdl_desc_list;

    FDdmaBdlDescConfig *bdl_desc_config = FMempCalloc(&memp, 1, bdl_num * sizeof(FDdmaBdlDescConfig));
    if ((NULL == bdl_desc_config))
    {
        printf("FDdmaBdlDescConfig allocate failed.\r\n");
        return FDDMA_ERR_IS_USED;
    }
    /* set BDL descriptors */
    for (fsize_t loop = 0; loop < bdl_num; loop++)
    {
        bdl_desc_config[loop].current_desc_num = loop;
        bdl_desc_config[loop].src_addr = (uintptr)(src + per_buff_len * loop);
        bdl_desc_config[loop].trans_length = per_buff_len;
    }
        bdl_desc_config[bdl_num - 1].ioc = TRUE;
    /* set BDL descriptor list with descriptor configs */
    for (fsize_t loop = 0; loop <  bdl_num; loop++)
    {
        FDdmaBDLSetDesc(bdl_desc_list, &bdl_desc_config[loop]);
    }

    tx_config.slave_id = 0U,
    tx_config.req_mode = AUDIO_PCM_STREAM_PLAYBACK;
    tx_config.ddr_addr = (uintptr)src;
    tx_config.dev_addr = i2s_config.base_addr + FI2S_TXDMA ;
    tx_config.trans_len = total_bytes;
    tx_config.timeout = 0xffff,
    tx_config.first_desc_addr = (uintptr)bdl_desc_list;
    tx_config.valid_desc_num = bdl_num;

    ret = FDdmaChanBdlConfigure(&ddmac, tx_channel, &tx_config);
    if (ret !=  FI2S_SUCCESS)
    {
        printf("DDMA BDL configure failer.\r\n");
        return ret;
    }

    FMempFree(&memp, bdl_desc_config);
    return ret;
}

FError FI2sDdmaDpTest(void)
{
    FError ret = FES8336_SUCCESS;
    u32 timeout = 10000;
    const u32 ddma_id = ddma_ctrl_id; /* I2S所绑定的DDMA默认是DDMA-2 */
    u32 word_length = AUDIO_PCM_STREAM_WORD_LENGTH_16; /* 16-bits word length */

    ret = FI2sRxEs8336Init(word_length);
    if (FES8336_SUCCESS != ret)
    {
        printf("Init the es8336 failed.\r\n");
        return ret;
    }

    ret = FI2sRxDdmaInit(ddma_id);
    if (FES8336_SUCCESS != ret)
    {
        printf("Init DDMA-2 failed.\r\n");
        return ret;
    }

    ret = FI2sRxInit(word_length);
    if (FI2S_SUCCESS != ret)
    {
        printf("Init the I2S failed.\r\n");
        return ret;
    }

    ret = FI2sDdmaDeviceToMemoryCopy(rx_channel, AUDIO_PCM_STREAM_CAPTURE, (uintptr)rx_buf, TX_RX_BUF_LEN, PER_BUFFER_SIZE);
    if (FI2S_SUCCESS != ret)
    {
        printf("I2S trans failed.\r\n");
        return ret;
    }

    ret = FI2sDdmaMemoryToDeviceCopy(tx_channel, AUDIO_PCM_STREAM_PLAYBACK, (uintptr)rx_buf, TX_RX_BUF_LEN, PER_BUFFER_SIZE);
    if (FI2S_SUCCESS != ret)
    {
        printf("I2S trans failed.\r\n");
        return ret;
    }
    tx_dma_done = FALSE;
    rx_dma_done = FALSE;

    FDdmaSetupInterrupt(&ddmac);
    FDdmaRegisterChanEvtHandler(&ddmac, rx_channel, FDDMA_CHAN_EVT_REQ_DONE, FDdmaRxDMADone, NULL);
    FDdmaRegisterChanEvtHandler(&ddmac, tx_channel, FDDMA_CHAN_EVT_REQ_DONE, FDdmaTxDMADone, NULL);
    FDdmaChanActive(&ddmac, rx_channel);
    FDdmaStart(&ddmac);

    while (FALSE == rx_dma_done)
    {
        if ((TRUE == rx_dma_done) || (0 >= timeout))
        {
            break;
        }   
    }
    FDdmaChanActive(&ddmac, tx_channel);
    while (FALSE == tx_dma_done)
    {
        if ((TRUE == tx_dma_done) || (0 >= timeout))
        {
            break;
        }
    }
    FI2sDdmaDpStopWork();
    return ret;
}

FError FI2sDdmaDpExample(void)
{
    FError ret = FT_SUCCESS;
    ret = FI2sDdmaDpTest();
    if (FT_SUCCESS != ret)
    {
        printf("DDMA test failed.\r\n");    
        goto exit;
    }

exit:
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: I2S ddma example [success].\r\n", __func__, __LINE__);
    }
    else 
    {
        printf("%s@%d: I2S ddma example [failure].\r\n", __func__, __LINE__);
    }
    return ret;
}

FError FI2sDdmaDpStopWork(void)
{
    FError ret = FES8336_SUCCESS;

    FDdmaStop(&ddmac);
    FDdmaDeInitialize(&ddmac);

    FI2sStopWork(&i2s_ctrl);
    FDeviceClose(&fes8336.fes8336_device);
    
    FMempFree(&memp, bdl_desc_list_g);

    printf("DDMA and I2S RX stop.\r\n");

    return ret;
}