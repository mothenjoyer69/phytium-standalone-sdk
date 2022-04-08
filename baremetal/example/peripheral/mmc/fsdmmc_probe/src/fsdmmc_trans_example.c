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
 * FilePath: fsdmmc_trans_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:42:54
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "kernel.h"

#include "ft_assert.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "interrupt.h"
#include "fmemory_pool.h"

#include "fsdmmc.h"
#include "fsdmmc_hw.h"

#include "fsdmmc_sdcard.h"
#include "fsdmmc_trans_example.h"

static FSdmmc fsdmmc_host;
static FSdcard fsdmmc_card;
static const u32 instance_id = FSDMMC_HOST_INSTANCE_0;
static FMemp sdmmc_mem_pool = {0};
static u8 *sdmmc_mem_buf = NULL;

/* 64位需要预留给内存池更大的空间 */
#if defined(__aarch64__)
#define SDMMC_MEM_BUF_SIZE      4096 * 2
#else
#define SDMMC_MEM_BUF_SIZE      4096
#endif

#define FSDMMC_DEBUG_TAG "FSDMMC-TRANS"
#define FSDMMC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)

int FSdmmcHostInit(void)
{
    FSdmmc *instance_p = &fsdmmc_host;
    FSdcard *card_p = &fsdmmc_card;
    const FSdmmcConfig *input_config_p = FSdmmcLookupConfig(instance_id);
    uintptr base_addr = input_config_p->base_addr;
    FError ret = FSDMMC_SUCCESS;

    memset(instance_p, 0, sizeof(*instance_p));
    memset(card_p, 0, sizeof(*card_p));

    sdmmc_mem_buf = malloc(SDMMC_MEM_BUF_SIZE);
    if (NULL == sdmmc_mem_buf)
    {
        FSDMMC_ERROR("allocate memory pool buffer failed");
        return -5;
    }

    ret = FMempInit(&sdmmc_mem_pool, sdmmc_mem_buf, sdmmc_mem_buf + SDMMC_MEM_BUF_SIZE);
    if (FT_SUCCESS != ret)
    {
        FSDMMC_ERROR("create memeory pool failed 0x%x", ret);
        return -4;
    }

    ret = FSdmmcCfgInitialize(instance_p, input_config_p);
    if (FSDMMC_SUCCESS != ret)
    {
        FSDMMC_ERROR("initialize sdmmc ctrl failed 0x%x", ret);
        return -1;
    }

    ret = FSdmmcSetCardClk(base_addr, 25*1000*1000); /* 25MHz */
    if (FSDMMC_SUCCESS != ret)
    {
        FSDMMC_ERROR("setup card clock failed 0x%x", ret);
        return -3;
    }

    return 0;
}

int FSdmmcHostDetectCard(void)
{
    FSdmmc *instance_p = &fsdmmc_host;
    FSdcard *card_p = &fsdmmc_card;

    return FSdmmcDetectCard(instance_p, card_p);
}

int FSdmmcHostRead(u32 blk_no, u32 blk_num)
{
    FSdmmc *instance_p = &fsdmmc_host;
    FSdcard *card_p = &fsdmmc_card;
    FMemp *memp = &sdmmc_mem_pool;
    u64 read_blks = 0;
    const fsize_t buf_len = blk_num * card_p->read_bl_len;
    u8 *buf = FMempMallocAlign(memp, buf_len, 32);
    int ret = -1;

    read_blks = FSdmmcRead(instance_p, card_p, buf, (uintptr)blk_no, (uintptr)blk_num);
    if (read_blks == blk_num)
    {
        FtDumpHexByte(buf, buf_len);
        ret = 0;
    }

    FMempFree(memp, buf);
    return ret;
}

int FSdmmcHostWrite(u32 blk_no, u32 blk_num, char *strs[], u32 str_num)
{
    FSdmmc *instance_p = &fsdmmc_host;
    FSdcard *card_p = &fsdmmc_card;
    FMemp *memp = &sdmmc_mem_pool;
    u64 write_blks = 0;
    const fsize_t buf_len = blk_num * card_p->write_bl_len;
    u8 *buf = FMempMallocAlign(memp, buf_len, 32);
    u32 i;
    int ret = -1;

    if (blk_num != str_num)
    {
        return -2;
    }

    memset(buf, 0, buf_len);
    for (i = 0; i < str_num; i++)
    {
        memcpy(buf + i * card_p->write_bl_len, strs[i], strlen(strs[i]) + 1);
    }

    FtDumpHexByte(buf, buf_len);

    write_blks = FSdmmcWrite(instance_p, card_p, buf, (uintptr)blk_no, (uintptr)blk_num);
    if (write_blks == blk_num)
    {
        ret = 0;
    }

    FMempFree(memp, buf);
    return ret;
}