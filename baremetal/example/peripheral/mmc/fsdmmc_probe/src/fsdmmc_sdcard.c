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
 * FilePath: fsdmmc_sdcard.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:42:46
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "ft_assert.h"
#include "fsleep.h"

#include "fsdmmc_sdcard.h"

#define VOLTAGE MMC_VDD_27_36

#define UNSTUFF_BITS(resp, start, size)                              \
    ({                                                               \
        const int __size = size;                                     \
        const uint32_t __mask = (__size < 32 ? 1 << __size : 0) - 1; \
        const int __off = 3 - ((start) / 32);                        \
        const int __shft = (start)&31;                               \
        uint32_t __res;                                              \
                                                                     \
        __res = resp[__off] >> __shft;                               \
        if (__size + __shft > 32)                                    \
            __res |= resp[__off - 1] << ((32 - __shft) % 32);        \
        __res &__mask;                                               \
    })

static const unsigned tran_speed_unit[] = {
    [0] = 10000,
    [1] = 100000,
    [2] = 1000000,
    [3] = 10000000,
};

static const unsigned char tran_speed_time[] = {
    0,
    10,
    12,
    13,
    15,
    20,
    25,
    30,
    35,
    40,
    45,
    50,
    55,
    60,
    70,
    80,
};

static void FSdmmcSetCmdFlag(FSdmmcCmd *cmd)
{
    FASSERT(cmd);

    switch (cmd->resptype)
    {
    case MMC_RSP_R1:
        cmd->flag |= FSDMMC_CMD_FLAG_EXP_RESP;
        break;
    case MMC_RSP_R1B:
        cmd->flag |= FSDMMC_CMD_FLAG_EXP_RESP;
        break;
    case MMC_RSP_R2:
        cmd->flag |= (FSDMMC_CMD_FLAG_EXP_RESP | FSDMMC_CMD_FLAG_EXP_LONG_RESP);
        break;
    case MMC_RSP_R3:
        cmd->flag |= FSDMMC_CMD_FLAG_EXP_RESP;
        break;
    case MMC_RSP_R7:
        cmd->flag |= FSDMMC_CMD_FLAG_EXP_RESP;
        break;
    case MMC_RSP_NONE:
        cmd->flag &= (~FSDMMC_CMD_FLAG_EXP_RESP);
        break;
    default:
        cmd->flag |= FSDMMC_CMD_FLAG_EXP_RESP;
        break;
    }

    return;
}

FError FSdmmcHostTransfer(FSdmmc *instance_p, FSdmmcCmd *cmd_data_p)
{
    FSdmmcSetCmdFlag(cmd_data_p);
    return FSdmmcPollTransfer(instance_p, cmd_data_p);
}

static int FSdmmcGoIdleState(FSdmmc *instance_p)
{
    FSdmmcCmd cmd = {0};
    FError ret = FSDMMC_SUCCESS;
    int retries = 10;

    cmd.cmdidx = MMC_GO_IDLE_STATE;
    cmd.cmdarg = 0;
    cmd.resptype = MMC_RSP_NONE;
    cmd.flag = FSDMMC_CMD_FLAG_NEED_INIT;

    do
    {
        ret = FSdmmcHostTransfer(instance_p, &cmd);
    } while ((FSDMMC_SUCCESS != ret) && (retries-- > 0));

    if (FSDMMC_SUCCESS != ret)
        return -1;

    return 0;
}

static int FSdmmcSendIfCond(FSdmmc *instance_p, FSdcard *card)
{
    FSdmmcCmd cmd = {0};
    FError ret = FSDMMC_SUCCESS;

    cmd.cmdidx = SD_CMD_SEND_IF_COND;

    if (VOLTAGE & MMC_VDD_27_36)
        cmd.cmdarg = (0x1 << 8);
    else if (VOLTAGE & MMC_VDD_165_195)
        cmd.cmdarg = (0x2 << 8);
    else
        cmd.cmdarg = (0x0 << 8);

    cmd.cmdarg |= 0xaa;

    cmd.resptype = MMC_RSP_R7;

    ret = FSdmmcHostTransfer(instance_p, &cmd);
    if (FSDMMC_SUCCESS != ret)
        return -1;

    if ((cmd.response[0] & 0xff) != 0xaa)
        return -2;

    card->version = SD_VERSION_2;

    return 0;
}

static int FSdmmcSendOpCond(FSdmmc *instance_p, FSdcard *card)
{
    FSdmmcCmd cmd = {0};
    FError ret = FSDMMC_SUCCESS;
    int retries = 100;

    do
    {
        cmd.cmdidx = MMC_APP_CMD;
        cmd.cmdarg = 0;
        cmd.resptype = MMC_RSP_R1;

        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            continue;

        cmd.cmdidx = SD_CMD_APP_SEND_OP_COND;

        if (VOLTAGE & MMC_VDD_27_36)
            cmd.cmdarg = 0x00ff8000;
        else if (VOLTAGE & MMC_VDD_165_195)
            cmd.cmdarg = 0x00000080;
        else
            cmd.cmdarg = 0;

        if (card->version == SD_VERSION_2)
            cmd.cmdarg |= OCR_HCS;

        cmd.resptype = MMC_RSP_R3;

        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            break;

        if (cmd.response[0] & OCR_BUSY)
            break;
        fsleep_millisec(1);
    } while (retries--);

    if (retries <= 0)
        return -1;

    if (card->version != SD_VERSION_2)
        card->version = SD_VERSION_1_10;

    card->ocr = cmd.response[0];
    card->high_capacity = ((card->ocr & OCR_HCS) == OCR_HCS);
    card->rca = 0;

    return 0;
}

static int FSdmmcSendStatus(FSdmmc *instance_p, FSdcard *card)
{
    FSdmmcCmd cmd = {0};
    int retries = 100;

    cmd.cmdidx = MMC_SEND_STATUS;
    cmd.resptype = MMC_RSP_R1;
    cmd.cmdarg = card->rca << 16;

    do
    {

        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            continue;

        if (cmd.response[0] & (1 << 8))
            break;

        fsleep_microsec(1);

    } while (retries-- > 0);

    if (retries > 0)
        return ((cmd.response[0] >> 9) & 0xf);

    return -1;
}

static u64 FSdmmcReadBlocks(FSdmmc *instance_p, FSdcard *card, u8 *buf, uintptr start, uintptr blkcnt)
{
    FSdmmcCmd cmd = {0};
    FSdmmcData dat = {0};
    
    int status;

    do {
        status = FSdmmcSendStatus(instance_p, card);
        if(status < 0)
            return 0;
    }while((status != MMC_STATUS_TRAN) && (status != MMC_STATUS_DATA));

    if(card->high_capacity)
        cmd.cmdarg = start;
    else
        cmd.cmdarg = start * card->read_bl_len;

    if(blkcnt > 1)
        cmd.cmdidx = MMC_READ_MULTIPLE_BLOCK;
    else
        cmd.cmdidx = MMC_READ_SINGLE_BLOCK;

    cmd.resptype = MMC_RSP_R1;
    cmd.flag = FSDMMC_CMD_FLAG_READ_DATA | FSDMMC_CMD_FLAG_ADTC;

    dat.buf = buf;
    dat.blksz = card->read_bl_len;
    dat.blkcnt = blkcnt;
    dat.datalen = blkcnt * card->read_bl_len;

    cmd.data_p = &dat;

    if(FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
        return 0;

    do {
        status = FSdmmcSendStatus(instance_p, card);
        if(status < 0)
            return 0;
    }while((status != MMC_STATUS_TRAN) && (status != MMC_STATUS_DATA));

    if(blkcnt > 1)
    {
        cmd.cmdidx = MMC_STOP_TRANSMISSION;
        cmd.cmdarg = 0;
        cmd.resptype = MMC_RSP_R1B;

        cmd.data_p = NULL;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return 0;
    }

    return blkcnt;
}

static u64 FSdmmcWriteBlocks(FSdmmc *instance_p, FSdcard *card, u8 *buf, uintptr start, uintptr blkcnt)
{
    FSdmmcCmd cmd = {0};
    FSdmmcData dat = {0};
    int status;
    
    do {
        status = FSdmmcSendStatus(instance_p, card);
        if(status < 0)
            return 0;
    }while((status != MMC_STATUS_TRAN) && (status != MMC_STATUS_DATA));

    if(card->high_capacity)
        cmd.cmdarg = start;
    else
        cmd.cmdarg = start * card->write_bl_len;
    
    if(blkcnt > 1)
        cmd.cmdidx = MMC_WRITE_MULTIPLE_BLOCK;
    else
        cmd.cmdidx = MMC_WRITE_SINGLE_BLOCK;

    cmd.resptype = MMC_RSP_R1;
    cmd.flag = FSDMMC_CMD_FLAG_WRITE_DATA | FSDMMC_CMD_FLAG_ADTC;

    dat.buf = buf;
    dat.blksz = card->write_bl_len;
    dat.blkcnt = blkcnt;
    dat.datalen = blkcnt * card->write_bl_len;

    cmd.data_p = &dat;

    if(FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
        return 0;

    if(blkcnt > 1)
    {
        cmd.cmdidx = MMC_STOP_TRANSMISSION;
        cmd.cmdarg = 0;
        cmd.resptype = MMC_RSP_R1B;

        cmd.data_p = NULL;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return 0;
    }

    return blkcnt;
}

static char *FSdmmcVersionString(FSdcard *card)
{
    static char version[sizeof("xx.xxx")];
    unsigned int major, minor, micro;
    int n;

    major = (card->version >> 8) & 0xf;
    minor = (card->version >> 4) & 0xf;
    micro = card->version & 0xf;
    n = sprintf(version, "%u.%u", major, minor);
    if (micro)
        sprintf(version + n, "%u", micro);
    return version;
}

static char *FSdmmcSsize(char *buf, double size)
{
    const char *unit[] = {"B", "KB", "MB", "GB", "TB", "PB", "EB", "ZB", "YB"};
    int count = 0;

    while ((size > 1024) && (count < 8))
    {
        size /= 1024;
        count++;
    }
    sprintf(buf, "%.3f%s", size, unit[count]);
    return buf;
}

static unsigned int FSdmmcExtractMid(FSdcard *card)
{
    if ((card->version & MMC_VERSION_MMC) && (card->version <= MMC_VERSION_1_4))
        return UNSTUFF_BITS(card->cid, 104, 24);
    else
        return UNSTUFF_BITS(card->cid, 120, 8);
}

static unsigned int FSdmmcExtractOid(FSdcard *card)
{
    return (card->cid[0] >> 8) & 0xffff;
}

static unsigned int FSdmmcExtractPrv(FSdcard *card)
{
    return (card->cid[2] >> 24);
}

static unsigned int FSdmmcExtractPsn(FSdcard *card)
{
    if (card->version & SD_VERSION_SD)
    {
        return UNSTUFF_BITS(card->csd, 24, 32);
    }
    else
    {
        if (card->version > MMC_VERSION_1_4)
            return UNSTUFF_BITS(card->cid, 16, 32);
        else
            return UNSTUFF_BITS(card->cid, 16, 24);
    }
}

static unsigned int FSdmmcExtractMonth(FSdcard *card)
{
    if (card->version & SD_VERSION_SD)
        return UNSTUFF_BITS(card->cid, 8, 4);
    else
        return UNSTUFF_BITS(card->cid, 12, 4);
}

static unsigned int FSdmmcExtractYear(FSdcard *card)
{
    unsigned int year;

    if (card->version & SD_VERSION_SD)
        year = UNSTUFF_BITS(card->cid, 12, 8) + 2000;
    else if (card->version < MMC_VERSION_4_41)
        return UNSTUFF_BITS(card->cid, 8, 4) + 1997;
    else
    {
        year = UNSTUFF_BITS(card->cid, 8, 4) + 1997;
        if (year < 2010)
            year += 16;
    }
    return year;
}

int FSdmmcDetectCard(FSdmmc *instance_p, FSdcard *card)
{
    FSdmmcCmd cmd = {0};
    FSdmmcData dat = {0};
    FError ret = FSDMMC_SUCCESS;

    u64 csize, cmult;
    u32 unit, time;
    int width;
    int status;

    if (0 != FSdmmcGoIdleState(instance_p))
        return -1;

    if (0 != FSdmmcSendIfCond(instance_p, card))
        return -2;

    if (0 != (ret = FSdmmcSendOpCond(instance_p, card)))
    {
        return -3;
    }
        

    cmd.cmdidx = MMC_ALL_SEND_CID;
    cmd.cmdarg = 0;
    cmd.resptype = MMC_RSP_R2;

    if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
        return -4;

    card->cid[0] = cmd.response[0];
    card->cid[1] = cmd.response[1];
    card->cid[2] = cmd.response[2];
    card->cid[3] = cmd.response[3];

    cmd.cmdidx = SD_CMD_SEND_RELATIVE_ADDR;
    cmd.cmdarg = card->rca << 16;
    cmd.resptype = MMC_RSP_R6;

    if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
        return -5;

    if (card->version & SD_VERSION_SD)
        card->rca = (cmd.response[0] >> 16) & 0xffff;

    card->csd[0] = cmd.response[0];
    card->csd[1] = cmd.response[1];
    card->csd[2] = cmd.response[2];
    card->csd[3] = cmd.response[3];

    cmd.cmdidx = MMC_SELECT_CARD;
    cmd.cmdarg = card->rca << 16;
    cmd.resptype = MMC_RSP_R1;
    if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
        return -6;

    do
    {
        status = FSdmmcSendStatus(instance_p, card);
        if (status < 0)
            return -7;
    } while (status != MMC_STATUS_TRAN);

    if (card->version == MMC_VERSION_UNKNOWN)
    {
        switch ((card->csd[0] >> 26) & 0xf)
        {
        case 0:
            card->version = MMC_VERSION_1_2;
            break;
        case 1:
            card->version = MMC_VERSION_1_4;
            break;
        case 2:
            card->version = MMC_VERSION_2_2;
            break;
        case 3:
            card->version = MMC_VERSION_3;
            break;
        case 4:
            card->version = MMC_VERSION_4;
            break;
        default:
            card->version = MMC_VERSION_1_2;
            break;
        };
    }

    unit = tran_speed_unit[(card->csd[0] & 0x7)];
    time = tran_speed_time[((card->csd[0] >> 3) & 0xf)];
    card->tran_speed = time * unit;
    card->dsr_imp = UNSTUFF_BITS(card->csd, 76, 1);

    card->read_bl_len = 1 << UNSTUFF_BITS(card->csd, 80, 4);
    if (card->version & SD_VERSION_SD)
        card->write_bl_len = card->read_bl_len;
    else
        card->write_bl_len = 1 << ((card->csd[3] >> 22) & 0xf);
    if (card->read_bl_len > 512)
        card->read_bl_len = 512;
    if (card->write_bl_len > 512)
        card->write_bl_len = 512;

    if ((card->version & MMC_VERSION_MMC) && (card->version >= MMC_VERSION_4))
    {
        printf("MMC VERSION_MMC 1\r\n");
        cmd.cmdidx = MMC_SEND_EXT_CSD;
        cmd.cmdarg = 0;
        cmd.resptype = MMC_RSP_R1;
        dat.buf = card->extcsd;
        cmd.flag |= FSDMMC_CMD_FLAG_READ_DATA;
        dat.blksz = 512;
        dat.blkcnt = 1;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return -8;

        do
        {
            status = FSdmmcSendStatus(instance_p, card);
            if (status < 0)
                return -9;
        } while (status != MMC_STATUS_TRAN);

        switch (card->extcsd[192])
        {
        case 1:
            card->version = MMC_VERSION_4_1;
            break;
        case 2:
            card->version = MMC_VERSION_4_2;
            break;
        case 3:
            card->version = MMC_VERSION_4_3;
            break;
        case 5:
            card->version = MMC_VERSION_4_41;
            break;
        case 6:
            card->version = MMC_VERSION_4_5;
            break;
        case 7:
            card->version = MMC_VERSION_5_0;
            break;
        case 8:
            card->version = MMC_VERSION_5_1;
            break;
        default:
            break;
        }
    }

    if (card->high_capacity)
    {
        if (card->version & SD_VERSION_SD)
        {
            csize = UNSTUFF_BITS(card->csd, 48, 22);
            card->capacity = (1 + csize) << 10;
        }
        else
        {
            card->capacity = card->extcsd[212] << 0 | card->extcsd[212 + 1] << 8 | card->extcsd[212 + 2] << 16 | card->extcsd[212 + 3] << 24;
        }
    }
    else
    {
        cmult = UNSTUFF_BITS(card->csd, 47, 3);
        csize = UNSTUFF_BITS(card->csd, 62, 12);
        card->capacity = (csize + 1) << (cmult + 2);
    }
    card->capacity *= 1 << UNSTUFF_BITS(card->csd, 80, 4);

    if (card->version & SD_VERSION_SD)
    {
        printf("SD_VERSION_SD\n");

        width = 2;

        cmd.cmdidx = MMC_APP_CMD;
        cmd.cmdarg = card->rca << 16;
        cmd.resptype = MMC_RSP_R5;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return -10;

        cmd.cmdidx = SD_CMD_SWITCH_FUNC;
        cmd.cmdarg = width;
        cmd.resptype = MMC_RSP_R1;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return -11;

        FSdmmcSetCardClk(instance_p->config.base_addr, min(card->tran_speed, (u32)50000000));
    }
    else if (card->version & MMC_VERSION_MMC)
    {
        printf("MMC_VERSION_MMC 2\n");

        width = 1;

        cmd.cmdidx = MMC_APP_CMD;
        cmd.cmdarg = card->rca << 16;
        cmd.resptype = MMC_RSP_R5;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return -12;

        cmd.cmdidx = SD_CMD_SWITCH_FUNC;
        cmd.cmdarg = width;
        cmd.resptype = MMC_RSP_R1;
        if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
            return -13;

        FSdmmcSetCardClk(instance_p->config.base_addr, min(card->tran_speed, (u32)50000000));
    }

    cmd.cmdidx = MMC_SET_BLOCKLEN;
    cmd.cmdarg = card->read_bl_len;
    cmd.resptype = MMC_RSP_R1;
    if (FSDMMC_SUCCESS != FSdmmcHostTransfer(instance_p, &cmd))
        return -14;

    printf("Read Block Length : %d\n", card->read_bl_len);
    printf("Write Block Length : %d\n", card->write_bl_len);
    printf("Attached is a %s card\n", card->version & SD_VERSION_SD ? "SD" : "MMC");
    printf("Version: %s\n", FSdmmcVersionString(card));
    if (card->high_capacity)
    {
        printf("High capacity card\n");
    }
    printf("CID: %08X-%08X-%08X-%08X\n", card->cid[0], card->cid[1], card->cid[2], card->cid[3]);
    printf("CSD: %08X-%08X-%08X-%08X\n", card->csd[0], card->csd[1], card->csd[2], card->csd[3]);
    printf("Max transfer speed: %u HZ\n", card->tran_speed);
    printf("Manufacturer ID: %02X\n", FSdmmcExtractMid(card));
    printf("OEM/Application ID: %04X\n", FSdmmcExtractOid(card));
    printf("Product name: '%c%c%c%c%c'\n", card->cid[0] & 0xff, (card->cid[1] >> 24), (card->cid[1] >> 16) & 0xff, (card->cid[1] >> 8) & 0xff, card->cid[1] & 0xff);
    printf("Product revision: %u.%u\n", FSdmmcExtractPrv(card) >> 4, FSdmmcExtractPrv(card) & 0xf);
    printf("Serial no: %0u\n", FSdmmcExtractPsn(card));
    printf("Manufacturing date: %u.%u\n", FSdmmcExtractYear(card), FSdmmcExtractMonth(card));

    return 0;
}

u64 FSdmmcRead(FSdmmc *instance_p, FSdcard *card, u8 *buf, uintptr blkno, uintptr blkcnt)
{
    u64 cnt;
    uintptr blks = blkcnt;

    while (blks > 0)
    {
        cnt = (blks > 8) ? 8 : blks;
        if(FSdmmcReadBlocks(instance_p, card, buf, blkno, cnt) != cnt)
            return 0;

        blks -= cnt;
        blkno += cnt;
        buf += cnt * card->read_bl_len;        
    }

    return blkcnt;
}

u64 FSdmmcWrite(FSdmmc *instance_p, FSdcard *card, u8 *buf, uintptr blkno, uintptr blkcnt)
{
    u64 cnt;
    uintptr blks = blkcnt;

    while (blks > 0)
    {
        cnt = (blks > 8) ? 8 : blks;
        if(FSdmmcWriteBlocks(instance_p, card, buf, blkno, cnt) != cnt)
            return 0;

        blks -= cnt;
        blkno += cnt;
        buf += cnt * card->write_bl_len;        
    }

    return blkcnt;
}