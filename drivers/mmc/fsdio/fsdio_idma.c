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
 * FilePath: fsdio_idma.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:43:30
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2021/12/2    init
 */

/***************************** Include Files *********************************/
#include <string.h>

#include "ft_io.h"
#include "ft_assert.h"
#include "ft_debug.h"

#include "cache.h"

#include "fsdio_hw.h"
#include "fsdio.h"
#include "fsdio_idma.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
FError FSdioResetIDmaTable(FSdio *instance_p, void *buf_p, u32 blk_sz, u32 blk_cnt)
{
    FASSERT(instance_p && buf_p);
    FSdioIDmaChan *idma_chan = &instance_p->desc_chan;
    volatile FSdioIDmaDesc *desc_p = idma_chan->desc;
    u32 loop;
    uintptr dma_addr;
    u32 attr;
    boolean is_first, is_last;

    if (blk_cnt > idma_chan->desc_num)
    {
        FSDIO_ERROR("DMA buffer space (%d) is not enought, need (%d)", 
                    idma_chan->desc_num, blk_cnt);
        return FSDIO_ERR_BUF_OVER_SIZE;
    }

    memset((void *)desc_p, 0, sizeof(volatile FSdioIDmaDesc) * idma_chan->desc_num);

    for (loop = 0; loop < idma_chan->desc_num; loop++)
    {
        dma_addr = (uintptr)buf_p + blk_sz * loop;

        is_first = ((0 == loop) ? TRUE : FALSE); /* 是否第一个描述符 */
        is_last = (((idma_chan->desc_num - 1) == loop) ? TRUE : FALSE); /* 是否最后一个描述符 */

        desc_p[loop].attribute |= FSDIO_IDMAC_DES0_CH; /* 将DMA描述符链表的方式排列 */
        desc_p[loop].attribute |= FSDIO_IDMAC_DES0_OWN; /* 将DMA的控制权交给CPU */
        desc_p[loop].attribute |= is_first ? FSDIO_IDMAC_DES0_FD : 0; /* 标记当前描述符在链表中的位置 */
        desc_p[loop].attribute |= is_last ? FSDIO_IDMAC_DES0_LD : 0;
        desc_p[loop].addr_lo = LOWER_32_BITS(dma_addr); /* 保存DMA缓冲区地址 */
        desc_p[loop].addr_hi = UPPER_32_BITS(dma_addr);
        desc_p[loop].desc_lo = (is_last ? 0 : (LOWER_32_BITS((uintptr)&desc_p[loop + 1]))); /* 保存DMA描述符地址 */
        desc_p[loop].desc_hi = (is_last ? 0 : (UPPER_32_BITS((uintptr)&desc_p[loop + 1])));
        desc_p[loop].len = blk_sz; /* 设置单条描述符对应的缓冲区大小 */
    }

    /* flush cache of  */
    FCacheDCacheInvalidateRange((uintptr)(buf_p), blk_sz * blk_cnt);
    FCacheDCacheInvalidateRange((uintptr)(desc_p), sizeof(volatile FSdioIDmaDesc) * idma_chan->desc_num);
    return FSDIO_SUCCESS;
}

FError FSdioInitIDmaTable(FSdio *instance_p, const FSdioIDmaChan *input_idma_chan)
{
    FASSERT(instance_p && input_idma_chan);
    FSdioIDmaChan *idma_chan = &instance_p->desc_chan;
    uintptr base_addr = instance_p->config.base_addr;
    volatile FSdioIDmaDesc *desc_p;

    memset(idma_chan, 0, sizeof(*idma_chan));
    idma_chan->desc = input_idma_chan->desc;
    idma_chan->desc_idx = 0;
    idma_chan->desc_num = input_idma_chan->desc_num;

    desc_p = idma_chan->desc;
    memset((void *)desc_p, 0, sizeof(*desc_p));

    return FSdioResetIDma(base_addr, FSDIO_TIMEOUT);
}

FError FSdioStopIDma(FSdio *instance_p)
{
    FASSERT(instance_p);
    uintptr base_addr = instance_p->config.base_addr;
    FError ret = FSDIO_SUCCESS;

    FSDIO_CLR_BITS(base_addr, FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_USE_INTERNAL_DMAC);
    ret = FSdioResetCtrl(base_addr, FSDIO_CNTRL_DMA_RESET, FSDIO_TIMEOUT);
    FSDIO_CLR_BITS(base_addr, FSDIO_REG_BUS_MODE_OFFSET, FSDIO_BUS_MODE_DE | FSDIO_BUS_MODE_FB);

    return ret;
}