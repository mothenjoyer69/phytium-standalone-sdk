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
 * FilePath: port_sdmmc.c
 * Date: 2022-02-10 14:53:44
 * LastEditTime: 2022-02-25 11:47:44
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdlib.h>

#include "ft_assert.h"
#include "ft_types.h"
#include "kernel.h"

#include "fmemory_pool.h"

#include "sdmmc_types.h"
#include "port_sdmmc.h"

#define SDMMC_DMA_BUF_SIZE      512
/* 64位需要预留给内存池更大的空间 */
#if defined(__aarch64__)
#define SDMMC_MEM_BUF_SIZE      8192 * 2
#else
#define SDMMC_MEM_BUF_SIZE      8192
#endif
#define SDMMC_ALIGNMENT         32

static FMemp sdmmc_mem_pool;
static u8 *mem_buf = NULL;

int sdmmc_init_memory_pool(void)
{
    memset(&sdmmc_mem_pool, 0, sizeof(sdmmc_mem_pool));
    mem_buf = malloc(SDMMC_MEM_BUF_SIZE); /* 从HEAP分配一大块内存，也可以通过静态变量拿内存 */
    if (NULL == mem_buf)
        return 2;

    FError result = FMempInit(&sdmmc_mem_pool, mem_buf, mem_buf + SDMMC_MEM_BUF_SIZE); /* 初始化内存池 */
    return (result == FMEMP_SUCCESS) ? 0 : 1;
}

void *sdmmc_align_malloc(size_t want_size, boolean dma_capable)
{
    void *pv = NULL;
    FASSERT(FT_COMPONENT_IS_READY == sdmmc_mem_pool.is_ready);
    if (dma_capable)
    {
        if (want_size < SDMMC_DMA_BUF_SIZE) /* 如果分配出的空间需要支持DMA, 至少分配512 */
            want_size = SDMMC_DMA_BUF_SIZE;
        else if (want_size % SDMMC_DMA_BUF_SIZE) /* 如果分配的want_size不是512的倍数, 向上取整为512的倍数 */
            want_size = roundup(want_size, (size_t)SDMMC_DMA_BUF_SIZE);
    }
    pv = FMempMallocAlign(&sdmmc_mem_pool, want_size, SDMMC_ALIGNMENT); /* 分配一块按32位对齐的空间 */
    return pv;
}

void sdmmc_deinit_memory_pool(void)
{
    FMempRemove(&sdmmc_mem_pool); /* 删除内存池，释放内存池分配的空间 */
    if (NULL != mem_buf)
    {
        free(mem_buf); /* 释放内存池缓冲区 */
    }
}

void sdmmc_align_free(void *pv)
{
    FASSERT(FT_COMPONENT_IS_READY == sdmmc_mem_pool.is_ready);
    FMempFree(&sdmmc_mem_pool, pv); /* 释放内存池分配的空间 */
}

boolean sdmmmc_host_is_aligned_memory(const void *buf_p)
{
    return ((uintptr)buf_p % SDMMC_ALIGNMENT == 0);
}