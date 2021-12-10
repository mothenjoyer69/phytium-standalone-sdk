/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-15 19:47:31
 * @LastEditTime: 2021-12-06 11:58:23
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef THIRD_PARTY_SDMMC_F_PORT_H
#define THIRD_PARTY_SDMMC_F_PORT_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "fsleep.h"
#include "ft_assert.h"
#include "ft_debug.h"

void *sdmmc_align_malloc(size_t want_size, boolean dma_capable);
void sdmmc_align_free(void *pv);
boolean sdmmmc_host_is_aligned_memory(const void *buf_p);
void sdmmc_deinit_memory_pool(void);

#define SDMMC_DELAY(m) fsleep_microsec(m)
#define SDMMC_ASSERT(a)   FT_ASSERTNONERETURN(a)
#define WORD_ALIGNED_ATTR __attribute__((aligned(4)))
#define SDMMC_PTR_DMA_CAP(a) sdmmmc_host_is_aligned_memory(a)

typedef s32 sdmmc_err_t; 
typedef u32 TickType_t;
typedef boolean bool;
#define true TRUE 
#define false FALSE

#define SDMMC_LOGE( tag, format, ... ) LOG_EARLY_IMPL(tag, format, FT_LOG_ERROR, E, ##__VA_ARGS__)
#define SDMMC_LOGW( tag, format, ... ) LOG_EARLY_IMPL(tag, format, FT_LOG_WARN, W, ##__VA_ARGS__)
#define SDMMC_LOGI( tag, format, ... ) LOG_EARLY_IMPL(tag, format, FT_LOG_INFO, I, ##__VA_ARGS__)
#define SDMMC_LOGD( tag, format, ... ) LOG_EARLY_IMPL(tag, format, FT_LOG_DEBUG, D, ##__VA_ARGS__)
#define SDMMC_LOGV( tag, format, ... ) LOG_EARLY_IMPL(tag, format, FT_LOG_VERBOSE, W, ##__VA_ARGS__)

#define SDMMC_LOG_BUFFER_HEXDUMP( tag, buffer, buff_len, level ) FtDumpHexWord((u32 *)(buffer), (u32)(buff_len))

int sdmmc_init_memory_pool(void);
boolean sdmmmc_host_is_aligned_memory(const void *buf_p);

#ifdef __cplusplus
}
#endif

#endif