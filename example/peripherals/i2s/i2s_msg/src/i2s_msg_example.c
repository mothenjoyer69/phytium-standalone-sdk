/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: i2s_msg_example.c
 * Created Date: 2025-05-19 17:56:07
 * Last Modified: 2025-06-11 17:40:29
 * Description:  This file is for
 *
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "fparameters.h"
#include "fassert.h"
#include "finterrupt.h"
#include "fcache.h"
#include "fmemory_pool.h"
#include "fcpu_info.h"
#include "fio_mux.h"
#include "fdrivers_port.h"

#include "fddma.h"
#include "fddma_hw.h"
#include "fddma_bdl.h"
#include "fi2s_msg.h"
#include "fi2s_msg_hw.h"
#include "fcodec_msg.h"

#include "i2s_msg_example.h"

#define FI2S_MSG_DEBUG_TAG "I2S-MSG_EXAMPLE"
#define FI2S_MSG_ERROR(format, ...) FT_DEBUG_PRINT_E(FI2S_MSG_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2S_MSG_INFO(format, ...) FT_DEBUG_PRINT_I(FI2S_MSG_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2S_MSG_DEBUG(format, ...) FT_DEBUG_PRINT_D(FI2S_MSG_DEBUG_TAG, format, ##__VA_ARGS__)

static FI2sMsgCtrl i2s_ctrl;
static FI2sMsgConfig i2s_config;
static const u32 i2s_ctrl_id = FI2S0_MSG_ID;

static FDdma ddmac;
static FDdmaConfig ddmac_config;
static FDdmaBdlDesc *bdl_desc_list_g;
static FMemp memp;
static u8 memp_buf[SZ_4M] = {0};

static FCodecMsgCtrl codec_ctrl;
static FCodecMsgConfig codec_config;

static u32 ddma_ctrl_id = FDDMA0_ID;
static FDdmaChanConfig rx_config = {0};
static FDdmaChanConfig tx_config = {0};
/* 音频文件存放地址 */
static u32 rx_channel = 0;    /* 接收通道为DDMA通道0 */
static u32 tx_channel = 1;    /* 播放通道为DDMA通道1 */
#define PER_BUFFER_SIZE 16384 /*录制时每个buffer的大小，单位字节*/
#define TX_RX_BUF_LEN 16384   /*录制时总buffer的大,单位字节*/

static u32 rx_buf[2][TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};

volatile static uint8_t buff_using_num = 0;

FError FI2sMsgDdmaDeviceTX(u32 chan_id, u32 work_mode, uintptr src, fsize_t total_bytes, fsize_t per_buff_len);
FError FI2sMsgDdmaDeviceRX(u32 chan_id, u32 work_mode, uintptr src, fsize_t total_bytes, fsize_t per_buff_len);

static void FDdmaRxDMADone()
{
    FI2sMsgDdmaDeviceRX(rx_channel, AUDIO_PCM_STREAM_CAPTURE, (uintptr)rx_buf[!buff_using_num], TX_RX_BUF_LEN, PER_BUFFER_SIZE);
    FI2sMsgDdmaDeviceTX(tx_channel, AUDIO_PCM_STREAM_PLAYBACK, (uintptr)rx_buf[buff_using_num], TX_RX_BUF_LEN, PER_BUFFER_SIZE);
    buff_using_num = (buff_using_num == 0) ? 1 : 0;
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

static FError FI2sMsgInit(u32 id)
{
    FError ret = FI2S_MSG_SUCCESS;

    i2s_config = *FI2sMsgLookupConfig(id);
    ret = FI2sMsgCfgInitialize(&i2s_ctrl, &i2s_config);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("Init the i2s failed.\r\n");
        return ret;
    }
    i2s_ctrl.data_width = AUDIO_PCM_STREAM_WORD_LENGTH_16;
    ret = FI2sMsgHwSetParams(&i2s_ctrl, FI2S_DIRECTION_CAPTURE, FI2S_SAMPLE_RATE_CD, 2, TRUE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("set the i2s params failed.\r\n");
        return ret;
    }
    ret = FI2sMsgStart(&i2s_ctrl, FI2S_DIRECTION_CAPTURE, TRUE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("enable capture failed.\r\n");
        return ret;
    }
    i2s_ctrl.data_width = AUDIO_PCM_STREAM_WORD_LENGTH_16;
    ret = FI2sMsgHwSetParams(&i2s_ctrl, FI2S_DIRECTION_PLAYBACK, FI2S_SAMPLE_RATE_CD, 2, TRUE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("set the i2s params failed.\r\n");
        return ret;
    }
    ret = FI2sMsgStart(&i2s_ctrl, FI2S_DIRECTION_PLAYBACK, TRUE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("enable capture failed.\r\n");
        return ret;
    }

    return ret;
}

static FError FI2sMsgDdmaInit(u32 id)
{
    FError ret = FI2S_MSG_SUCCESS;

    ddmac_config = *FDdmaLookupConfig(id);
    ret = FDdmaCfgInitialize(&ddmac, &ddmac_config);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("DDMA config initialization failed.\r\n");
        return ret;
    }

    ret = FMempInit(&memp, memp_buf, memp_buf + sizeof(memp_buf)); /* 申请内存 */
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("I2S memp failed.\r\n");
        return ret;
    }

    return ret;
}

static FError FI2sMsgCodecInit(u32 id)
{
    FError ret = FI2S_MSG_SUCCESS;

    codec_config = *FCodecMsgLookupConfig(id);
    ret = FCodecMsgCfgInitialize(&codec_ctrl, &codec_config);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("codec config initialization failed.\r\n");
        return ret;
    }

    ret = FCodecMsgProbe(&codec_ctrl);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("codec probe initialization failed.\r\n");
        return ret;
    }
    FCodecSelect(&codec_ctrl);
    ret = FCodecMsgSetBias(&codec_ctrl, FCODEC_MSG_BIAS_ON);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("codec probe initialization failed.\r\n");
        return ret;
    }

    FCodecSetPara(&codec_ctrl);
    ret = FCodecMsgSetFmt(&codec_ctrl);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("codec fmt initialization failed.\r\n");
        return ret;
    }
    ret = FCodecMsgStartup(&codec_ctrl, AUDIO_PCM_STREAM_PLAYBACK);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("codec start initialization failed.\r\n");
        return ret;
    }

    ret = FCodecMsgStartup(&codec_ctrl, AUDIO_PCM_STREAM_CAPTURE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("codec start initialization failed.\r\n");
        return ret;
    }
}

FError FI2sMsgDdmaDeviceTX(u32 chan_id, u32 work_mode, uintptr src, fsize_t total_bytes, fsize_t per_buff_len)
{
    FError ret = FI2S_MSG_SUCCESS;
    fsize_t bdl_num = total_bytes / per_buff_len;

    FCacheDCacheFlushRange((uintptr)src, total_bytes);

    for (u32 chan = FDDMA_CHAN_0; chan < FDDMA_NUM_OF_CHAN; chan++) /* 清除中断 */
    {
        FDdmaClearChanIrq(ddmac_config.base_addr, chan, ddmac_config.caps);
    }
    FDdmaBdlDesc *bdl_desc_list = FMempMallocAlign(&memp, bdl_num * sizeof(FDdmaBdlDesc), FDDMA_BDL_ADDR_ALIGMENT); /* DDMA描述符首地址需128字节对齐 */
    if ((NULL == bdl_desc_list))
    {
        FI2S_MSG_ERROR("FDdmaBdlDesc allocate failed.\r\n");
        return FDDMA_ERR_IS_USED;
    }
    memset(bdl_desc_list, 0, bdl_num * sizeof(FDdmaBdlDesc));
    bdl_desc_list_g = bdl_desc_list;

    FDdmaBdlDescConfig *bdl_desc_config = FMempCalloc(&memp, 1, bdl_num * sizeof(FDdmaBdlDescConfig));
    if ((NULL == bdl_desc_config))
    {
        FI2S_MSG_ERROR("FDdmaBdlDescConfig allocate failed.\r\n");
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
    for (fsize_t loop = 0; loop < bdl_num; loop++)
    {
        FDdmaBDLSetDesc(bdl_desc_list, &bdl_desc_config[loop]);
    }

    tx_config.slave_id = 0U,
    tx_config.req_mode = AUDIO_PCM_STREAM_PLAYBACK;
    tx_config.ddr_addr = (uintptr)src;
    tx_config.dev_addr = FI2S_LSD_BASE + PLAYBACK_ADDRESS_OFFSET;
    tx_config.trans_len = total_bytes;
    tx_config.timeout = 0xffff,
    tx_config.first_desc_addr = (uintptr)bdl_desc_list;
    tx_config.valid_desc_num = bdl_num;

    ret = FDdmaChanBdlConfigure(&ddmac, tx_channel, &tx_config);
    if (ret != FI2S_MSG_SUCCESS)
    {
        FI2S_MSG_ERROR("DDMA BDL configure failer.\r\n");
        return ret;
    }

    FMempFree(&memp, bdl_desc_config);
    return ret;
}

FError FI2sMsgDdmaDeviceRX(u32 chan_id, u32 work_mode, uintptr src, fsize_t total_bytes, fsize_t per_buff_len)
{
    FError ret = FI2S_MSG_SUCCESS;
    fsize_t bdl_num = total_bytes / per_buff_len;

    FCacheDCacheFlushRange((uintptr)src, total_bytes);

    for (u32 chan = FDDMA_CHAN_0; chan < FDDMA_NUM_OF_CHAN; chan++) /* 清除中断 */
    {
        FDdmaClearChanIrq(ddmac_config.base_addr, chan, ddmac_config.caps);
    }

    FDdmaBdlDesc *bdl_desc_list = FMempMallocAlign(&memp, bdl_num * sizeof(FDdmaBdlDesc), FDDMA_BDL_ADDR_ALIGMENT); /* DDMA描述符首地址需128字节对齐 */
    if ((NULL == bdl_desc_list))
    {
        FI2S_MSG_ERROR("FDdmaBdlDesc allocate failed.\r\n");
        return FDDMA_ERR_IS_USED;
    }
    memset(bdl_desc_list, 0, bdl_num * sizeof(FDdmaBdlDesc));
    bdl_desc_list_g = bdl_desc_list;

    FDdmaBdlDescConfig *bdl_desc_config = FMempCalloc(&memp, 1, bdl_num * sizeof(FDdmaBdlDescConfig));
    if ((NULL == bdl_desc_config))
    {
        FI2S_MSG_ERROR("FDdmaBdlDescConfig allocate failed.\r\n");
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
    for (fsize_t loop = 0; loop < bdl_num; loop++)
    {
        FDdmaBDLSetDesc(bdl_desc_list, &bdl_desc_config[loop]);
    }

    rx_config.slave_id = 0U,
    rx_config.req_mode = AUDIO_PCM_STREAM_CAPTURE;
    rx_config.ddr_addr = (uintptr)src;
    rx_config.dev_addr = FI2S_LSD_BASE + CAPTRUE_ADDRESS_OFFSET;
    rx_config.trans_len = total_bytes;
    rx_config.timeout = 0xffff,
    rx_config.first_desc_addr = (uintptr)bdl_desc_list;
    rx_config.valid_desc_num = bdl_num;

    ret = FDdmaChanBdlConfigure(&ddmac, rx_channel, &rx_config);

    if (ret != FI2S_MSG_SUCCESS)
    {
        FI2S_MSG_ERROR("DDMA BDL configure failer.\r\n");
        return ret;
    }
    FMempFree(&memp, bdl_desc_config);
    return ret;
}

FError FI2sMsgPlayExample(void)
{
    FError ret = FI2S_MSG_SUCCESS;
    const u32 ddma_id = ddma_ctrl_id; /* I2S所绑定的DDMA */
    u32 codec_id = 0;
    u32 total_byte = TX_RX_BUF_LEN;       /* 接收音频的最大长度，超过此长度将覆盖原有音频，此值为自定义 */
    u32 per_buffer_len = PER_BUFFER_SIZE; /* 每一个BDL描述符所负责的数据长度，请保持total_byte是per_buffer_len的倍数 */
    FI2sMsgCodecInit(codec_id);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("Init the escodec failed.\r\n");
        return ret;
    }
    FI2sMsgDdmaInit(ddma_id);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("Init the ddma failed.\r\n");
        return ret;
    }
    FI2sMsgInit(i2s_ctrl_id);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR("Init the i2s failed.\r\n");
        return ret;
    }

    ret = FI2sMsgDdmaDeviceRX(rx_channel, AUDIO_PCM_STREAM_CAPTURE, (uintptr)rx_buf[0], total_byte, per_buffer_len);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR(" i2s rx failed.\r\n");
        return ret;
    }
    ret = FI2sMsgDdmaDeviceTX(tx_channel, AUDIO_PCM_STREAM_PLAYBACK, (uintptr)rx_buf[1], total_byte, per_buffer_len);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR(" i2s tx failed.\r\n");
        return ret;
    }

    FDdmaSetupInterrupt(&ddmac);
    FDdmaRegisterChanEvtHandler(&ddmac, rx_channel, FDDMA_CHAN_EVT_REQ_DONE, FDdmaRxDMADone, NULL);
    FDdmaChanActive(&ddmac, rx_channel);
    FDdmaChanActive(&ddmac, tx_channel);
    FDdmaStart(&ddmac);
    return ret;
}

FError FI2sMsgStop()
{
    FError ret = FI2S_MSG_SUCCESS;

    FDdmaStop(&ddmac);
    FDdmaDeInitialize(&ddmac);
    FCodecStop(&codec_ctrl);
    ret = FI2sMsgStart(&i2s_ctrl, FI2S_DIRECTION_PLAYBACK, FALSE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR(" i2s playback stop failed.\r\n");
        return ret;
    }
    ret = FI2sMsgStart(&i2s_ctrl, FI2S_DIRECTION_CAPTURE, FALSE);
    if (FI2S_MSG_SUCCESS != ret)
    {
        FI2S_MSG_ERROR(" i2s capture stop failed.\r\n");
        return ret;
    }
    FI2sMsgDeInitialize(&i2s_ctrl);
    return ret;
}
