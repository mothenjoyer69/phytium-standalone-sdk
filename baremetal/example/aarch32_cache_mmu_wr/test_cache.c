/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 10:36:06
 * @LastEditTime: 2021-07-16 17:08:00
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "cache.h"
#include "aarch32.h"
#include "sdkconfig.h"
#include "ft_debug.h"

#define DATA_LENGTH 128
#define MAGIC_NUM1 0xA0A00505
#define MAGIC_NUM2 0xB0B00606
#define MAGIC_NUM3 0xC0C00707

static u32 Data[DATA_LENGTH] __attribute__((aligned(64)));

void CacheTest()
{
    s32 i;
    u32 reg;

    printf("case 1: cache write\r\n");

    /* 1. enable cache, write to cache */
    reg = aarch32_sctrl_get();
    printf("sctrl : 0x%x \r\n", reg);
    reg |= AARCH32_SCTRL_CACHE_BIT;
    aarch32_sctrl_set(reg);

    for (i = 0; i < DATA_LENGTH; i++)
    {
        Data[i] = MAGIC_NUM1;
    }

    FtDumpHexWord(Data, DATA_LENGTH);

    /* 2. disable cahche, write to cache then discard */
    printf("case 2: cache invalidate\r\n");
    for (i = 0; i < DATA_LENGTH; i++)
    {
        Data[i] = MAGIC_NUM2;
    }

    reg = aarch32_sctrl_get();
    printf("sctrl : 0x%x \r\n", reg);
    reg &= ~AARCH32_SCTRL_CACHE_BIT;
    aarch32_sctrl_set(reg);

    DcacheOps(CACHE_INVALIDATE, (void *)Data, sizeof(Data));
    FtDumpHexWord(Data, DATA_LENGTH);

    reg = aarch32_sctrl_get();
    printf("sctrl : 0x%x \r\n", reg);
    reg |= AARCH32_SCTRL_CACHE_BIT;
    aarch32_sctrl_set(reg);
}