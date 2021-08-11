/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-04 10:50:45
 * @LastEditTime: 2021-08-10 19:12:15
 * @Description:  This files is for sd/mmc 2.0 cmd implementation
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu   2021/8/6    init
 */
#include <string.h>
#include "ft_assert.h"
#include "sdci_hw.h"
#include "sdci_cmd.h"
#include "fsleep.h"

#define UNSTUFF_BITS(resp, start, size)								    \
    ({																    \
        const int __size = size;									    \
        const uint32_t __mask = (__size < 32 ? 1 << __size : 0) - 1;	\
        const int __off = 3 - ((start) / 32);						    \
        const int __shft = (start) & 31;							    \
        uint32_t __res;												    \
                                                                        \
        __res = resp[__off] >> __shft;								    \
        if(__size + __shft > 32)									    \
            __res |= resp[__off-1] << ((32 - __shft) % 32);			    \
        __res & __mask;												    \
    })

static const u32 SdciSpeedUnit[] = {
    [0] = 10000,
    [1] = 100000,
    [2] = 1000000,
    [3] = 10000000,
};
static const u32 SdciSpeedTime[] = {
    0, 10, 12, 13, 15, 20, 25, 30,
    35, 40, 45, 50, 55, 60, 70, 80,
};

extern u32 SdciTrans(SdciHostCtrl *pHost, SdciCmd *pCmd, SdciCmdData *pData);

/**
 * @name: SdciGoIdleState
 * @msg: Send CMD0 (Resets all cards to idle state)
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciGoIdleState(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};

    cmd.cmdIdx = MMC_GO_IDLE_STATE;
    cmd.cmdArg = 0;
    cmd.respType = MMC_RSP_NONE;

    return SdciTrans(pHost, &cmd, NULL);
}

/**
 * @name: SdciSendIfCond
 * @msg: send CMD8 (Send Interface Condition Command)
 * CMD8 (Send Interface Condition Command) is defined to 
 * initialize SD Memory Cards compliant to the 
 * Physical Specification Version 2.00. 
 * CMD8 is valid when the card is in Idle state
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSendIfCond(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = SD_CMD_SEND_IF_COND;

    if (pCard->voltage & MMC_VDD_27_36)
        cmd.cmdArg = (MMC_VDD_27_36 << 8);
    else if (pCard->voltage & MMC_VDD_165_195)
        cmd.cmdArg = (MMC_VDD_165_195 << 8);
    else
        cmd.cmdArg = (MMC_VDD_UNKONW << 8);

    cmd.cmdArg  |= MMC_CMD8_CHECK_PATTERN;
    cmd.respType = MMC_RSP_R7;

    ret = SdciTrans(pHost, &cmd, NULL);
    if (SDCI_SUCCESS != ret)
        return ret;

    if ((cmd.resp[0] & 0xff) != MMC_CMD8_CHECK_PATTERN)
    {
        SDCI_ERROR("send cmd 8 failed !!!");
        return SDCI_ERR_CMD_FAILED;
    }

    pCard->version = SD_VERSION_2;
    return ret;
}

/**
 * @name: SdciSendOpCond
 * @msg: Send CMD41 Sends host capacity support information 
 * (HCS) and asks the accessed card to send its operating condition register 
 * (OCR) content in the response on the CMD line.
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSendOpCond(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};    
    int retries = 100;
    SdciCardInfo *pCard = &pHost->card;

    do
    {
        cmd.cmdIdx = MMC_APP_CMD;
        cmd.cmdArg = 0;
        cmd.respType = MMC_RSP_R1;

        if (SDCI_SUCCESS != SdciTrans(pHost, &cmd, NULL))
            continue;

        cmd.cmdIdx = SD_CMD_APP_SEND_OP_COND;

        if (pCard->voltage & MMC_VDD_27_36)
            cmd.cmdArg = 0x00ff8000;
        else if (pCard->voltage & MMC_VDD_165_195)
            cmd.cmdArg = 0x00000080;
        else
            cmd.cmdArg = 0x0;

        if (SD_VERSION_2 == pCard->version)
            cmd.cmdArg |= OCR_HCS;

        cmd.respType = MMC_RSP_R3;
        if (SDCI_SUCCESS != SdciTrans(pHost, &cmd, NULL))
            break;

        if (cmd.resp[0] & OCR_BUSY)
            break;
    } while (retries--);
    
    if (retries <= 0)
        return SDCI_ERR_TIMEOUT;

    if (pCard->version != SD_VERSION_2)
        pCard->version = SD_VERSION_1_10;

    pCard->ocr = cmd.resp[0];
    pCard->highCapacity = ((pCard->ocr & OCR_HCS) == OCR_HCS);
    pCard->rca = 0;

    return SDCI_SUCCESS;
}

/**
 * @name: SdciSendCid
 * @msg: handle MMC_ALL_SEND_CID cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSendCid(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_ALL_SEND_CID;
    cmd.cmdArg = 0;
    cmd.respType = MMC_RSP_R2;

    ret = SdciTrans(pHost, &cmd, NULL);
    if (SDCI_SUCCESS == ret)
    {
        pCard->cid[0] = cmd.resp[0];
        pCard->cid[1] = cmd.resp[1];
        pCard->cid[2] = cmd.resp[2];
        pCard->cid[3] = cmd.resp[3];        
    }

    return ret;
}

/**
 * @name: SdciSendRelativeAddr
 * @msg: handle SD_CMD_SEND_RELATIVE_ADDR cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSendRelativeAddr(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = SD_CMD_SEND_RELATIVE_ADDR;
    cmd.cmdArg = pCard->rca << 16;
    cmd.respType = MMC_RSP_R6;
    
    ret = SdciTrans(pHost, &cmd, NULL);
    if (SDCI_SUCCESS == ret)
    {
        if (pCard->version & SD_VERSION_SD)
            pCard->rca = (cmd.resp[0] >> 16) & 0xffff;
    }

    return ret;
}

/**
 * @name: SdciSendCSD
 * @msg: handle MMC_SEND_CSD cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSendCSD(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_SEND_CSD;
    cmd.cmdArg = pCard->rca << 16;
    cmd.respType = MMC_RSP_R2;

    ret = SdciTrans(pHost, &cmd, NULL);
    if (SDCI_SUCCESS == ret)
    {
        pCard->csd[0] = cmd.resp[0];
        pCard->csd[1] = cmd.resp[1];
        pCard->csd[2] = cmd.resp[2];
        pCard->csd[3] = cmd.resp[3];        
    }

    return ret;
}

/**
 * @name: SdciSelectCard
 * @msg: handle MMC_SELECT_CARD cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSelectCard(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_SELECT_CARD;
    cmd.cmdArg = pCard->rca << 16;
    cmd.respType = MMC_RSP_R1;
    return SdciTrans(pHost, &cmd, NULL);
}

/**
 * @name: SdciCheckStatus
 * @msg: handle MMC_SEND_STATUS and check sd/mmc status
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} *pStatus
 */
u32 SdciCheckStatus(SdciHostCtrl *pHost, u32 *pStatus)
{
    FT_ASSERTZERONUM(pHost && pStatus);
    SdciCmd cmd = {0};
    int retries = 100;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_SEND_STATUS;
    cmd.cmdArg = pCard->rca << 16;
    cmd.respType = MMC_RSP_R1;

    do
    {
        if (SDCI_SUCCESS != SdciTrans(pHost, &cmd, NULL))
            continue;

        if (cmd.resp[0] & MMC_R1_READY_FOR_DATA)
            break;

        fsleep_microsec(1);

    } while (0 < --retries);
    
    if (retries <= 0)
    {
        SDCI_ERROR("wait status timeout");
        return SDCI_ERR_TIMEOUT;
    }

    *pStatus = (cmd.resp[0] >> 9) & 0xf;
    SDCI_INFO("status: 0x%x", *pStatus);
    return SDCI_SUCCESS;
}

/**
 * @name: SdciSendExtCSD
 * @msg: handle MMC_SEND_EXT_CSD cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSendExtCSD(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    SdciCmdData dat = {0};
    u32 status;
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_SEND_EXT_CSD;
    cmd.cmdArg = 0;
    cmd.respType = MMC_RSP_R1;

    dat.buf = pCard->extCsd;
    dat.blkSize = SDCI_DEF_BLK_SIZE;
    dat.blkCnt = 1;
    dat.flag = MMC_DATA_READ;

    if (SDCI_SUCCESS != SdciTrans(pHost, &cmd, &dat))
    {
        SDCI_ERROR("send ext csd cmd failed");
        return SDCI_ERR_CMD_FAILED;
    }

    do
    {
        status = 0;
        ret = SdciCheckStatus(pHost, &status);
        if (SDCI_SUCCESS != ret)
            break;

    } while (status != MMC_STATUS_TRAN);

    if (SDCI_SUCCESS != ret)
        return ret;

    switch(pCard->extCsd[192])
    {
        case 1:
            pCard->version = MMC_VERSION_4_1;
            break;
        case 2:
            pCard->version = MMC_VERSION_4_2;
            break;
        case 3:
            pCard->version = MMC_VERSION_4_3;
            break;
        case 5:
            pCard->version = MMC_VERSION_4_41;
            break;
        case 6:
            pCard->version = MMC_VERSION_4_5;
            break;
        case 7:
            pCard->version = MMC_VERSION_5_0;
            break;
        case 8:
            pCard->version = MMC_VERSION_5_1;
            break;
        default:
            break;
    }    

    return ret;
}

/**
 * @name: SdciSendSwitchFunc
 * @msg: handle SD_CMD_SWITCH_FUNC cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} width
 */
u32 SdciSendSwitchFunc(SdciHostCtrl *pHost, u32 width)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_APP_CMD;
    cmd.cmdArg = pCard->rca << 16;
    cmd.respType = MMC_RSP_R5;
    ret = SdciTrans(pHost, &cmd, NULL);
    if (SDCI_SUCCESS != ret)
        return ret;

    cmd.cmdIdx = SD_CMD_SWITCH_FUNC;
    cmd.cmdArg = width; /* width */
    cmd.respType = MMC_RSP_R1;
    ret = SdciTrans(pHost, &cmd, NULL);
    return ret;
}

/**
 * @name: SdciSetBlkLen
 * @msg: handle MMC_SET_BLOCKLEN cmd
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciSetBlkLen(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    SdciCardInfo *pCard = &pHost->card;

    cmd.cmdIdx = MMC_SET_BLOCKLEN;
    cmd.cmdArg = pCard->readBlkLen;
    cmd.respType = MMC_RSP_R1;
    return SdciTrans(pHost, &cmd, NULL);        
}

/**
 * @name: SdciUpdateCardInfo
 * @msg: decode csd and update sd/mmc card info
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciUpdateCardInfo(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    u32 unit, time;
    u64 csize, cmult;
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    if(pCard->version == MMC_VERSION_UNKNOWN)
    {
        switch((pCard->csd[0] >> 26) & 0xf)
        {
            case 0:
                pCard->version = MMC_VERSION_1_2;
                break;
            case 1:
                pCard->version = MMC_VERSION_1_4;
                break;
            case 2:
                pCard->version = MMC_VERSION_2_2;
                break;
            case 3:
                pCard->version = MMC_VERSION_3;
                break;
            case 4:
                pCard->version = MMC_VERSION_4;
                break;
            default:
                pCard->version = MMC_VERSION_1_2;
                break;
        };
    }
    SDCI_INFO("version: 0x%x", pCard->version);

    unit = SdciSpeedUnit[(pCard->csd[0] & 0x7)];
    time = SdciSpeedTime[((pCard->csd[0] >> 3) & 0xf)];
    pCard->tranSpeed = time * unit;
    pCard->dsrImp = UNSTUFF_BITS(pCard->csd, 76, 1);

    pCard->readBlkLen = 1 << UNSTUFF_BITS(pCard->csd, 80, 4);
    if(pCard->version & SD_VERSION_SD)
        pCard->writeBlkLen = pCard->readBlkLen;
    else
        pCard->writeBlkLen = 1 << ((pCard->csd[3] >> 22) & 0xf);
    if(pCard->readBlkLen > 512)
        pCard->readBlkLen = 512;
    if(pCard->writeBlkLen > 512)
        pCard->writeBlkLen = 512;  

    if((pCard->version & MMC_VERSION_MMC) && (pCard->version >= MMC_VERSION_4))
    {
        ret = SdciSendExtCSD(pHost);
        if (SDCI_SUCCESS != ret)
            return ret;
    }

    if(pCard->highCapacity)
    {
        if(pCard->version & SD_VERSION_SD)
        {
            csize = UNSTUFF_BITS(pCard->csd, 48, 22);
            pCard->capacity = (1 + csize) << 10;
        }
        else
        {
            pCard->capacity = pCard->extCsd[212] << 0 | pCard->extCsd[212 + 1] << 8 | pCard->extCsd[212 + 2] << 16 | pCard->extCsd[212 + 3] << 24;
        }
    }
    else
    {
        cmult = UNSTUFF_BITS(pCard->csd, 47, 3);
        csize = UNSTUFF_BITS(pCard->csd, 62, 12);
        pCard->capacity = (csize + 1) << (cmult + 2);
    }
    pCard->capacity *= 1 << UNSTUFF_BITS(pCard->csd, 80, 4);

    return ret;
}

static const char *SdciGetVersionStr(SdciCardInfo *pCard)
{
    static char version[sizeof("xx.xxx")];
    unsigned int major, minor, micro;
    int n;

    major = (pCard->version >> 8) & 0xf;
    minor = (pCard->version >> 4) & 0xf;
    micro = pCard->version & 0xf;
    n = sprintf(version, "%u.%u", major, minor);
    if(micro)
        sprintf(version + n, "%u", micro);
        
    return version;
}

static char * SdciShowSize(char *buf,  u64 size)
{
    const char * unit[] = {"B", "KB", "MB", "GB", "TB", "PB", "EB", "ZB", "YB"};
    int count = 0;

    SDCI_INFO("buf: 0x%x, size: %ld", buf, size);

    while((size > 1024) && (count < 8))
    {
        size /= 1024;
        count++;
    }

    sprintf(buf, "%.3f%s", size, unit[count]);
    return buf;
}

static u32 SdciExtractMid(SdciCardInfo *pCard)
{
    if((pCard->version & MMC_VERSION_MMC) && (pCard->version <= MMC_VERSION_1_4))
        return UNSTUFF_BITS(pCard->cid, 104, 24);
    else
        return UNSTUFF_BITS(pCard->cid, 120, 8);
}

static u32 SdciExtractOid(SdciCardInfo *pCard)
{
    return (pCard->cid[0] >> 8) & 0xffff;
}

static u32 SdciExtractPrv(SdciCardInfo *pCard)
{
    return (pCard->cid[2] >> 24);
}

static u32 SdciExtractPsn(SdciCardInfo *pCard)
{
    if(pCard->version & SD_VERSION_SD)
    {
        return UNSTUFF_BITS(pCard->csd, 24, 32);
    }
    else
    {
        if(pCard->version > MMC_VERSION_1_4)
            return UNSTUFF_BITS(pCard->cid, 16, 32);
        else
            return UNSTUFF_BITS(pCard->cid, 16, 24);
    }
}

static u32 SdciExtractMonth(SdciCardInfo *pCard)
{
    if(pCard->version & SD_VERSION_SD)
        return UNSTUFF_BITS(pCard->cid, 8, 4);
    else
        return UNSTUFF_BITS(pCard->cid, 12, 4);
}

static u32 SdciExtractYear(SdciCardInfo *pCard)
{
    u32 year;

    if(pCard->version & SD_VERSION_SD)
        year = UNSTUFF_BITS(pCard->cid, 12, 8) + 2000;
    else if(pCard->version < MMC_VERSION_4_41)
        return UNSTUFF_BITS(pCard->cid, 8, 4) + 1997;
    else
    {
        year = UNSTUFF_BITS(pCard->cid, 8, 4) + 1997;
        if(year < 2010)
            year += 16;
    }
    return year;
}

void SdciDumpCardInfo(SdciCardInfo *pCard)
{
    FT_ASSERTVOID(pCard);

    char scap[32];
    SDCI_INFO("R BLK LEN : %d",pCard->readBlkLen);
    SDCI_INFO("W BLK LEN : %d",pCard->writeBlkLen);
    SDCI_INFO("Attached is a %s card", pCard->version & SD_VERSION_SD ? "SD" : "MMC");
    SDCI_INFO("Version: %s", SdciGetVersionStr(pCard));
    //SDCI_INFO("Capacity: %s", SdciShowSize(scap, pCard->capacity));
    if(pCard->highCapacity)
    {
        SDCI_INFO("High capacity card");
    }
    
    SDCI_INFO("CID: %08X-%08X-%08X-%08X", pCard->cid[0], pCard->cid[1], pCard->cid[2], pCard->cid[3]);
    SDCI_INFO("CSD: %08X-%08X-%08X-%08X", pCard->csd[0], pCard->csd[1], pCard->csd[2], pCard->csd[3]);
    SDCI_INFO("Max transfer speed: %u HZ", pCard->tranSpeed);
    SDCI_INFO("Manufacturer ID: %02X", SdciExtractMid(pCard));
    SDCI_INFO("OEM/Application ID: %04X", SdciExtractOid(pCard));
    SDCI_INFO("Product name: '%c%c%c%c%c'", pCard->cid[0] & 0xff, (pCard->cid[1] >> 24), (pCard->cid[1] >> 16) & 0xff, (pCard->cid[1] >> 8) & 0xff, pCard->cid[1] & 0xff);
    SDCI_INFO("Product revision: %u.%u", SdciExtractPrv(pCard) >> 4, SdciExtractPrv(pCard) & 0xf);
    SDCI_INFO("Serial no: %0u", SdciExtractPsn(pCard));
    SDCI_INFO("Manufacturing date: %u.%u", SdciExtractYear(pCard), SdciExtractMonth(pCard));    
}

/**
 * @name: SdciSendDataRead
 * @msg: handle MMC_DATA_READ
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u8} *pBuf
 * @param {u64} blkIdx
 * @param {u64} blkCnt
 */
u32 SdciSendDataRead(SdciHostCtrl *pHost, u8 *pBuf, u64 blkIdx, u64 blkCnt)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    SdciCmdData dat = {0};
    u32 status;
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    do
    {
        status = 0;
        ret = SdciCheckStatus(pHost, &status);
        if (SDCI_SUCCESS != ret)
            break;

    } while ((status != MMC_STATUS_TRAN) && (status != MMC_STATUS_DATA)); 

    if (SDCI_SUCCESS != ret)
        return ret;

    /* 通过cmdArg传递读起始block号 */
    if(pCard->highCapacity)
        cmd.cmdArg = blkIdx;
    else
        cmd.cmdArg = blkIdx * pCard->readBlkLen;

    dat.buf = pBuf;
    dat.flag = MMC_DATA_READ;
    dat.blkSize = pCard->readBlkLen;
    dat.blkCnt = blkCnt;

    ret = SdciTrans(pHost, &cmd, &dat);
    if (SDCI_SUCCESS != ret)
        return ret;

    do
    {
        status = 0;
        ret = SdciCheckStatus(pHost, &status);
        if (SDCI_SUCCESS != ret)
            break;

    } while ((status != MMC_STATUS_TRAN) && (status != MMC_STATUS_DATA)); 

    if (SDCI_SUCCESS != ret)
        return ret;

    if (blkCnt > 1)
    {
        cmd.cmdIdx = MMC_STOP_TRANSMISSION;
        cmd.cmdArg = 0;
        cmd.respType = MMC_RSP_R1B;
        ret = SdciTrans(pHost, &cmd, NULL);
    }

    SDCI_INFO("READ %d blk from idx %d", blkCnt, blkIdx);
    return ret;
}

/**
 * @name: SdciSendWriteData
 * @msg: handle MMC_DATA_WRITE
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u8} *pBuf
 * @param {u64} blkIdx
 * @param {u64} blkCnt
 */
u32 SdciSendWriteData(SdciHostCtrl *pHost, u8 *pBuf, u64 blkIdx, u64 blkCnt)
{
    FT_ASSERTZERONUM(pHost);
    SdciCmd cmd = {0};
    SdciCmdData dat = {0};
    u32 status;
    u32 ret = SDCI_SUCCESS;
    SdciCardInfo *pCard = &pHost->card;

    do
    {
        status = 0;
        ret = SdciCheckStatus(pHost, &status);
        if (SDCI_SUCCESS != ret)
            break;

    } while ((status != MMC_STATUS_TRAN) && (status != MMC_STATUS_DATA)); 

    if (SDCI_SUCCESS != ret)
        return ret;

    if(pCard->highCapacity)
        cmd.cmdArg = blkIdx;
    else
        cmd.cmdArg = blkIdx * pCard->writeBlkLen;

    cmd.respType = MMC_RSP_R1;

    dat.buf = pBuf;
    dat.flag = MMC_DATA_WRITE;
    dat.blkSize = pCard->writeBlkLen;
    dat.blkCnt = blkCnt;

    ret = SdciTrans(pHost, &cmd, &dat);
    if (SDCI_SUCCESS != ret)
        return ret;

    if (blkCnt > 1)
    {
        cmd.cmdIdx = MMC_STOP_TRANSMISSION;
        cmd.cmdArg = 0;
        cmd.respType = MMC_RSP_R1B;
        ret = SdciTrans(pHost, &cmd, NULL);
    }

    SDCI_INFO("WRITE %d blk from idx %d", blkCnt, blkIdx);
    return ret;        
}