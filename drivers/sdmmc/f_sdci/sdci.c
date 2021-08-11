/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-04 10:51:54
 * @LastEditTime: 2021-08-10 10:31:57
 * @Description:  This files is for sdci user function implementation
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu   2021/8/6    init
 */
#include <string.h>
#include "kernel.h"
#include "ft_assert.h"
#include "sdci_hw.h"
#include "sdci.h"
#include "sdci_cmd.h"

extern u32 SdciReset(SdciHostCtrl *pHost);
extern void SdciDisableIntr(SdciHostCtrl *pHost);
extern u32 SdciEnableIntr(SdciHostCtrl *pHost);

/**
 * @name: SdciSetClk
 * @msg: set sdci clock
 * @return {*}
 * @param {SdciHostCtrl} *pHost, sdci host ctrl
 * @param {u64} clk, clk freq in Hz
 */
u32 SdciSetClk(SdciHostCtrl *pHost, u64 clk)
{
    FT_ASSERTZERONUM(pHost);
    u32 div = SDCI_CLK_DIVIDER(clk);
    u32 ret = SDCI_SUCCESS;

    SDCI_SET_CLK_DIV(pHost, div & SDCI_CLK_DIV_MASK);
    SDCI_SET_SD_DRV(pHost, SDCI_DEFAULT_DRV);
    SDCI_SET_SD_SAMP(pHost, SDCI_DEFAULT_SAMP);

    ret = SdciReset(pHost);

    return ret;
}

/**
 * @name: SdciHostInit
 * @msg: init sdci host ctrl
 * @return {*}
 * @param {SdciHostCtrl} *pHost, sdci host ctrl
 * @param {const SdciHostConfig} *pConfig, input sdci host configs
 */
u32 SdciHostInit(SdciHostCtrl *pHost, const SdciHostConfig *pConfig)
{
    FT_ASSERTZERONUM(pHost && pConfig);
    u32 regVal;
    u32 ret = SDCI_SUCCESS;

    if (&pHost->config != pConfig)
        pHost->config = *pConfig;

    pHost->card.voltage = MMC_VDD_27_36;

    /* Disable card detection */
    SDCI_SET_SD_SEN(pHost, 0x0);

    /* Disable and clear all interrupts */
    //SdciDisableIntr(pHost);

    regVal = SDCI_SD_SEN_REG_DEBNCE(SDCI_CLK_DIVIDER(SDCI_SEN_DEBNCE));
    SDCI_SET_SD_SEN(pHost, regVal);

    /* Configure to default cmd data timeout for 1s */
    SDCI_SET_CMD_TIMEOUT(pHost, SDCI_CMD_TIMEOUT);
    SDCI_SET_DATA_TIMEOUT(pHost, SDCI_DATA_TIMEOUT);

    SDCI_SET_CTRL_SETTING(pHost, SDCI_PERMDW_STD_END | SDCI_PERMDR_STD_END);

    ret = SdciReset(pHost);
    ret |= SdciEnableIntr(pHost);

    if (SDCI_SUCCESS == ret)
        pHost->isReady = FT_COMPONENT_IS_READY;

    return ret;
}

/**
 * @name: SdciHostDeInit
 * @msg: de-init sdci host ctrl
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
void SdciHostDeInit(SdciHostCtrl *pHost)
{
    SdciDisableIntr(pHost);
    memset(pHost, 0, sizeof(SdciHostCtrl));
}

/**
 * @name: SdciCardExists
 * @msg: check if sd card in place
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
boolean SdciCardExists(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    u32 status;

    /* 检查卡检测管脚信号 */
    return (SDCI_STATUS_REG_CDSL & SDCI_GET_STATUS(pHost)) ? TRUE : FALSE;
}

/**
 * @name: SdciCardDetect
 * @msg: reset sd card and get card information
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciCardDetect(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    u32 ret = SDCI_SUCCESS;
    u32 status;
    SdciCardInfo *pCard = &pHost->card;

    SDCI_INFO("MMC_GO_IDLE_STATE");
    ret = SdciGoIdleState(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("SD_CMD_SEND_IF_COND");
    ret = SdciSendIfCond(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("SD_CMD_APP_SEND_OP_COND");
    ret = SdciSendOpCond(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("MMC_ALL_SEND_CID");
    ret = SdciSendCid(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("SD_CMD_SEND_RELATIVE_ADDR");
    ret = SdciSendRelativeAddr(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("MMC_SEND_CSD");
    ret = SdciSendCSD(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("MMC_SELECT_CARD");
    ret = SdciSelectCard(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("CHECK STATUS");
    do
    {
        status = 0;
        ret = SdciCheckStatus(pHost, &status);
        if (SDCI_SUCCESS != ret)
            break;

    } while (MMC_STATUS_TRAN != status);

    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("UPDATE CARD INFO");
    ret = SdciUpdateCardInfo(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    if (pCard->version & SD_VERSION_SD)
    {
        SDCI_INFO("SD_VERSION_SD");
        ret = SdciSendSwitchFunc(pHost, 2);   
    }
    else if (pCard->version & MMC_VERSION_MMC)
    {
        SDCI_INFO("MMC_VERSION_MMC 2");
        ret = SdciSendSwitchFunc(pHost, 1);
    }
    
    if (SDCI_SUCCESS != ret)
        return ret;

    SDCI_INFO("SET CLK AFTER DETECTED");
    ret = SdciSetClk(pHost, min((u32)SDCI_SDCARD_CLK_HZ, pCard->tranSpeed));
    if (SDCI_SUCCESS != ret)
        return ret;

    ret = SdciSetBlkLen(pHost);
    if (SDCI_SUCCESS != ret)
        return ret;

    SdciDumpCardInfo(pCard);
    return ret;
}

/**
 * @name: SdciReadBlk
 * @msg: read blocks of data from sd card
 * @return {*}
 * @param {SdciHostCtrl} *pHost, sdci host ctrl
 * @param {u8} *pBuf, dst buf addr for read
 * @param {u64} blkIdx, the start block index in sd card to read 
 * @param {u64} blkCnt, the num of blocks to read
 */
u32 SdciReadBlk(SdciHostCtrl *pHost, u8 *pBuf, u64 blkIdx, u64 blkCnt)
{
    FT_ASSERTZERONUM(pHost && pBuf);
    u64 cnt, blks = blkCnt;
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    if (FT_COMPONENT_IS_READY != pHost->isReady)
    {
        SDCI_ERROR("sdci host is not ready");
        return SDCI_ERR_NOT_READY;
    }

    SDCI_INFO("read %d + %d [sd] to 0x%x [mem] ", 
               blkIdx, blkCnt, pBuf);

    while (blks > 0)
    {
        cnt = (blks > 8) ? 8 : blks;
        ret = SdciSendDataRead(pHost, pBuf, blkIdx, cnt);
        if (SDCI_SUCCESS != ret)
            break;

        blks    -= cnt;
        blkIdx  += cnt;
        pBuf    += cnt * pCard->readBlkLen;
    }

    return ret;
}

/**
 * @name: SdciWriteBlk
 * @msg: write blocks of data to sd card
 * @return {*}
 * @param {SdciHostCtrl} *pHost, sdci host ctrl
 * @param {u8} *pBuf, src buf addr for write
 * @param {u64} blkIdx, the start block index in sd card to write
 * @param {u64} blkCnt, the num of blocks to write
 */
u32 SdciWriteBlk(SdciHostCtrl *pHost, u8 *pBuf, u64 blkIdx, u64 blkCnt)
{
    FT_ASSERTZERONUM(pHost && pBuf);
    u64 cnt, blks = blkCnt;
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    if (FT_COMPONENT_IS_READY != pHost->isReady)
    {
        SDCI_ERROR("sdci host is not ready");
        return SDCI_ERR_NOT_READY;
    }

    SDCI_INFO("write 0x%x [mem] to %d + %d [sd] ", 
               pBuf, blkIdx, blkCnt);

    while (blks > 0)
    {
        cnt = (blks > 8) ? 8 : blks;
        ret = SdciSendWriteData(pHost, pBuf, blkIdx, cnt);
        if (SDCI_SUCCESS != ret)
            break;

        blks    -= cnt;
        blkIdx  += cnt;
        pBuf    += cnt * pCard->writeBlkLen;
    }

    return ret;       
}

void SdciDumpHostInfo(SdciHostCtrl *pHost)
{
    FT_ASSERTVOID(pHost);
    u32 loop;

    printf("id: %d \r\n", pHost->config.instanceId);
    printf("normal evt callback: \r\n");
    for (loop = 0; loop < SDCI_NORMAL_EVT_NUM; loop++)
    {
        printf("%d -- 0x%x", loop, pHost->normalEvt[loop]);
    }
}