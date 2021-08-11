/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-04 10:57:28
 * @LastEditTime: 2021-08-09 16:32:50
 * @Description:  This files is for sdci register related impl
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu   2021/8/6    init
 */
#include <string.h>
#include "parameters.h"
#include "ft_assert.h"
#include "sdci_hw.h"
#include "sdci_cmd.h"
#include "sdci.h"
#include "fsleep.h"

static u8 SdciSdBuf[512 * 8] __attribute__ ((aligned (4096)));

/**
 * @name: SdciReset
 * @msg: reset sdci ctrl
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciReset(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    u32 ret = SDCI_SUCCESS;
    u32 timeout = 0;
    u32 regVal;

    SDCI_SET_SWR(pHost, SDCI_SOFTWARE_RESET_SRST);
    fsleep_microsec(1);
    SDCI_CLR_SWR(pHost, SDCI_SOFTWARE_RESET_SRST);

    do
    {
        regVal = SDCI_GET_STATUS(pHost);
        fsleep_microsec(1);
    } while ((!(regVal & SDCI_STATUS_IDIE)) && (SDCI_TIMEOUT > ++timeout));

    if (SDCI_TIMEOUT <= timeout)
    {
        SDCI_ERROR("timeout when reset sdci %d", pHost->config.instanceId);
        ret = SDCI_TIMEOUT;
    }

    return ret;
}

/**
 * @name: SdciWaitCmdEnd
 * @msg: wait sd/mmc cmd finish
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {SdciCmd} *pCmd
 */
static u32 SdciWaitCmdEnd(SdciHostCtrl *pHost, SdciCmd *pCmd)
{
    FT_ASSERTZERONUM(pHost && pCmd);
    u32 statusMask = SDCI_NORMAL_INT_STATUS_CC | SDCI_NORMAL_INT_STATUS_EI; /* 等待命令完成或者发生错误 */
    u32 status;

    do
    {
        status = SDCI_GET_NORMAL_INT_STATUS(pHost) & statusMask;
    } while (!status);
    
    if (status & SDCI_NORMAL_INT_STATUS_EI)
    {
        SDCI_ERROR("wait cmd failed !!!");
        return SDCI_ERR_CMD_FAILED;
    }

    if (pCmd->respType & MMC_RSP_PRESENT)
    {
        pCmd->resp[0] = SDCI_GET_RESP_1(pHost);
        pCmd->resp[1] = SDCI_GET_RESP_2(pHost);
        pCmd->resp[2] = SDCI_GET_RESP_3(pHost);
        pCmd->resp[3] = SDCI_GET_RESP_4(pHost);
    }

    return SDCI_SUCCESS;
}

/**
 * @name: SdciPackRawCmd
 * @msg: pack cmd for CMD_SETTING_REG
 * @return {*}, cmd register val to set
 * @param {SdciCmd} *pCmd, cmd configs
 */
static u32 SdciPackRawCmd(SdciCmd *pCmd)
{
    FT_ASSERTZERONUM(pCmd);
    u32 rawcmd = 0;

    /**
     *  rawcmd :
     *      trty << 14 | cmdi << 8 | cmdw << 6 | cice << 4 | crce << 3 | rts << 0
     * */
    switch (pCmd->respType)
    {
        case MMC_RSP_R1:
            rawcmd |= SDCI_CMD_RESP_48_BIT;
            break;
        case MMC_RSP_R1B:
            rawcmd |= SDCI_CMD_RESP_48_BIT;
            break;
        case MMC_RSP_R2:
            rawcmd |= SDCI_CMD_RESP_136_BIT;
            break;
        case MMC_RSP_R3:
            rawcmd |= SDCI_CMD_RESP_48_BIT;
            break;
        case MMC_RSP_R7:
            rawcmd |= SDCI_CMD_RESP_48_BIT;
            break;
        case MMC_RSP_NONE:
            rawcmd |= SDCI_CMD_NO_RESP;
            break;
        default:
            rawcmd |= SDCI_CMD_RESP_48_BIT;
            break;
    }

    /* no crc check for cmd resp */
    /* no adtc cmd */
    /* cmd index */
    rawcmd |= SDCI_CMD_SETTING_CMDI(pCmd->cmdIdx);

    return rawcmd;
}

/**
 * @name: SdciReadBlks
 * @msg: handle DMA transfer for block read
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {SdciCmd} *pCmd
 * @param {SdciCmdData} *pData
 */
u32 SdciReadBlks(SdciHostCtrl *pHost, SdciCmd *pCmd, SdciCmdData *pData)
{
    FT_ASSERTZERONUM(pHost && pCmd);
    u32 ret = SDCI_SUCCESS;
    u32 status;
    u32 blkCnt = pData->blkCnt;/* 需要读取的块数目和32位起始地址 */
    u32 blkAddr = pCmd->cmdArg;
    u32 statusMask = SDCI_BD_ISR_REG_RESPE | SDCI_BD_ISR_REG_DAIS; /* 等待DMA传输完成或者发生错误 */
    u8 *buf = SdciSdBuf;
    u32 regVal;

    u32 dsth = UPPER_32_BITS((size_t)buf); /* DMA传输目的地址--> sd read buf */
    u32 dstl = LOWER_32_BITS((size_t)buf);
    u32 srch = UPPER_32_BITS((size_t)blkAddr); /* DMA传输源地址 --> sd card */
    u32 srcl = LOWER_32_BITS((size_t)blkAddr);
    SDCI_INFO("sd card: 0x%x:0x%x ==> mem space: 0x%x:0x%x", 
               srch, srcl, dsth, dstl);

    SDCI_INFO("read %d blks from 0x%x", blkCnt, blkAddr);

    /* DMA 复位 */
    SDCI_SET_SWR(pHost, SDCI_SOFTWARE_RESET_BDRST);
    SDCI_CLR_SWR(pHost, SDCI_SOFTWARE_RESET_BDRST);

    /* 设置传输块大小 */
    SDCI_SET_BLK_CNT(pHost, blkCnt);

    /* 清除状态寄存器 */
    SDCI_CLR_BD_ISR_STATUS(pHost);
    SDCI_CLR_NORMAL_INT_STATUS(pHost);

    SDCI_INFO("DMA READ START!");

    /* DMA 读卡地址配置：4 个 cycle
    系统低 4B-系统高 4B-SD 低 4B- SD 高 4B */
    SDCI_SET_RX_BD(pHost, dstl);
    SDCI_SET_RX_BD(pHost, dsth);
    SDCI_SET_RX_BD(pHost, srcl);
    SDCI_SET_RX_BD(pHost, srch);

    ret = SdciWaitCmdEnd(pHost, pCmd);
    if (SDCI_SUCCESS != ret)
        return ret;

    /* 等待DMA传输完成 */
    do
    {
        status = SDCI_GET_BD_ISR_STATUS(pHost) & statusMask;
        SDCI_INFO("BD_ISR_REG : 0x%08x\n", SDCI_GET_BD_ISR_STATUS(pHost));
        SDCI_INFO("STATUS_REG : 0x%08x\n", SDCI_GET_STATUS(pHost));        
    } while (!status);
    
    if (status & SDCI_BD_ISR_REG_DAIS)
    {
        SDCI_ERROR("BD Data error when read blks!");
        ret = SDCI_ERR_DMA_READ_FAILED;
        return ret;
    }

    memcpy(pData->buf, SdciSdBuf, blkCnt * SDCI_DEF_BLK_SIZE);
    return ret;
}

/**
 * @name: SdciWriteBlks
 * @msg: handle DMA transfer for block write
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {SdciCmd} *pCmd
 * @param {SdciCmdData} *pData
 */
u32 SdciWriteBlks(SdciHostCtrl *pHost, SdciCmd *pCmd, SdciCmdData *pData)
{
    FT_ASSERTZERONUM(pHost && pCmd);
    u32 ret = SDCI_SUCCESS;
    u32 status;
    u32 blkCnt = pData->blkCnt;/* 需要读取的块数目和32位起始地址 */
    u32 blkAddr = pCmd->cmdArg;
    u32 statusMask = SDCI_BD_ISR_REG_TRS | SDCI_BD_ISR_REG_DAIS; /* 等待DMA传输完成或者发生错误 */    
    u8 *buf = SdciSdBuf;
    u32 regVal;

    u32 srch = UPPER_32_BITS((size_t)buf);     /* DMA传输源地址--> sd read buf */
    u32 srcl = LOWER_32_BITS((size_t)buf);
    u32 dsth = UPPER_32_BITS((size_t)blkAddr); /* DMA传输目的地址 --> sd card */
    u32 dstl = LOWER_32_BITS((size_t)blkAddr);
    SDCI_INFO("mem space: 0x%x:0x%x ==> sd card: 0x%x:0x%x", 
               srch, srcl, dsth, dstl);

    memcpy(SdciSdBuf, pData->buf, blkCnt * SDCI_DEF_BLK_SIZE);

    /* DMA 复位 */
    SDCI_SET_SWR(pHost, SDCI_SOFTWARE_RESET_BDRST);
    SDCI_CLR_SWR(pHost, SDCI_SOFTWARE_RESET_BDRST);

    /* 清除状态寄存器 */
    SDCI_CLR_BD_ISR_STATUS(pHost);
    SDCI_CLR_NORMAL_INT_STATUS(pHost);

    SDCI_INFO("DMA WRITE START!");
    
    /* DMA 写卡地址配置：4 个 cycle
    系统低 4B-系统高 4B-SD 低 4B- SD 高 4B */
    SDCI_SET_RX_BD(pHost, srcl);
    SDCI_SET_RX_BD(pHost, srch);
    SDCI_SET_RX_BD(pHost, dstl);
    SDCI_SET_RX_BD(pHost, dsth);

    ret = SdciWaitCmdEnd(pHost, pCmd);
    if (SDCI_SUCCESS != ret)
        return ret;

    /* 等待DMA传输完成 */
    do
    {
        status = SDCI_GET_BD_ISR_STATUS(pHost) & statusMask;
        SDCI_INFO("BD_ISR_REG : 0x%08x\n", SDCI_GET_BD_ISR_STATUS(pHost));
        SDCI_INFO("STATUS_REG : 0x%08x\n", SDCI_GET_STATUS(pHost));        
    } while (!status);
    
    if (status & SDCI_BD_ISR_REG_DAIS)
    {
        SDCI_ERROR("BD Data error when write blk!");
        ret = SDCI_ERR_DMA_READ_FAILED;
        return ret;
    }

    return ret;
}

/**
 * @name: SdciTransData
 * @msg: handle sdci data transfer
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {SdciCmd} *pCmd
 * @param {SdciCmdData} *pData
 */
static u32 SdciTransData(SdciHostCtrl *pHost, SdciCmd *pCmd, SdciCmdData *pData)
{
    if (pData->flag & MMC_DATA_READ)
    {
        /* read data */
        return SdciReadBlks(pHost, pCmd, pData);
    }
    else if (pData->flag & MMC_DATA_WRITE)
    {
        /* write data */
        return SdciWriteBlks(pHost, pCmd, pData);
    }
}

/**
 * @name: SdciTransCmd
 * @msg: handle sdci cmd transfer
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {SdciCmd} *pCmd
 */
static u32 SdciTransCmd(SdciHostCtrl *pHost, SdciCmd *pCmd)
{
    FT_ASSERTZERONUM(pHost && pCmd);
    u32 rawCmd;
    u32 ret = SDCI_SUCCESS;

    /* 清除状态寄存器 */
    SDCI_CLR_NORMAL_INT_STATUS(pHost);
    SDCI_CLR_ERROR_INT_STATUS(pHost);
    SDCI_CLR_BD_ISR_STATUS(pHost);

    /* 设置命令 */
    rawCmd = SdciPackRawCmd(pCmd);
    SDCI_SET_CMD(pHost, rawCmd);

    /* 设置参数，同时触发发送命令 */
    SDCI_SET_CMD_ARG(pHost, SDCI_CMD_ARG_MASK & pCmd->cmdArg);

    SDCI_INFO("=====CMD [%d] START=====", pCmd->cmdIdx);
    SDCI_INFO("CMD: 0x%08x", SDCI_GET_CMD(pHost));
    SDCI_INFO("ARG: 0x%08x", SDCI_GET_CMD_ARG(pHost));

    ret = SdciWaitCmdEnd(pHost, pCmd);

    SDCI_INFO("=====CMD [%d] END: 0x%x=====", pCmd->cmdIdx, ret);
    return ret;
}

/**
 * @name: SdciTrans
 * @msg: entry for sdci cmd or data transfer
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {SdciCmd} *pCmd
 * @param {SdciCmdData} *pData
 */
u32 SdciTrans(SdciHostCtrl *pHost, SdciCmd *pCmd, SdciCmdData *pData)
{
    FT_ASSERTZERONUM(pHost && pCmd);
    if (NULL == pData)
    {
        return SdciTransCmd(pHost, pCmd);
    }
    else
    {
        return SdciTransData(pHost, pCmd, pData);
    }
}