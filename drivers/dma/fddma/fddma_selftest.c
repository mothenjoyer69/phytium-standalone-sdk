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
 * FilePath: fddma_selftest.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:47
 * Description:  This files is for ddma self test
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu  2022/5/13    init commit
 */

/***************************** Include Files *********************************/
#include <string.h>

#include "kernel.h"
#include "parameters.h"
#include "ft_assert.h"
#include "ft_debug.h"

#include "fddma_hw.h"
#include "fddma.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FDDMA_DEBUG_TAG "DDMA-TEST"
#define FDDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARN(format, ...)   FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/****************************************************************************/
/**
 * @name: FDdmaRwRegister
 * @msg: 读写DDMA通用寄存器
 * @return {*}
 * @param {uintptr} base_addr, DDMA控制器基地址
 * @param {u32} offset, 寄存器偏移量
 * @param {u32} rw_val，写入寄存器的值
 * @param {char} *tag, 寄存器名
 */
static void FDdmaRwRegister(uintptr base_addr, u32 offset, u32 rw_val, const char *tag)
{
    FASSERT(tag && (0 != base_addr));
    u32 prev_val = FDdmaReadReg(base_addr, offset);
    FDdmaWriteReg(base_addr, offset, rw_val);
    u32 curr_val = FDdmaReadReg(base_addr, offset);

    if (rw_val == curr_val)
        FDDMA_DEBUG("%s@0x%x: 0x%x --> 0x%x", tag, offset, FDdmaReadReg(base_addr, offset));
    else
        FDDMA_ERROR("%s@0x%x: 0x%x --> 0x%x", tag, offset, FDdmaReadReg(base_addr, offset));

    return;
}

/**
 * @name: FDdmaRwChanRegister
 * @msg: 读写DDMA通道寄存器
 * @return {*}
 * @param {uintptr} base_addr, DDMA控制器基地址
 * @param {u32} offset, 寄存器偏移量
 * @param {u32} rw_val，写入寄存器的值
 * @param {char} *tag, 寄存器名
 * @param {u32} chan_id, 寄存器通道id
 */
static void FDdmaRwChanRegister(uintptr base_addr, u32 offset, u32 rw_val, const char *tag, u32 chan_id)
{
    FASSERT(tag && (0 != base_addr));
    u32 prev_val = FDdmaReadReg(base_addr, offset);
    FDdmaWriteReg(base_addr, offset, rw_val);
    u32 curr_val = FDdmaReadReg(base_addr, offset);

    if (rw_val == curr_val)
        FDDMA_DEBUG("%s-%d@0x%x: 0x%x --> 0x%x", tag, chan_id, offset, FDdmaReadReg(base_addr, offset));
    else
        FDDMA_ERROR("%s-%d@0x%x: 0x%x --> 0x%x", tag, chan_id, offset, FDdmaReadReg(base_addr, offset));

    return;
}

/**
 * @name: FDdmaRdRegister
 * @msg: 读DDMA控制器寄存器
 * @return {*}
 * @param {uintptr} base_addr, DDMA控制器基地址
 * @param {u32} offset, 寄存器偏移量
 * @param {char} *tag, 寄存器名
 */
static void FDdmaRdRegister(uintptr base_addr, u32 offset, const char *tag)
{
    FDDMA_DEBUG("%s@0x%x: 0x%x", tag, offset, FDdmaReadReg(base_addr, offset));
}

/**
 * @name: FDdmaSelfTest
 * @msg: DDMA控制器寄存器自检测试
 * @return {无}
 * @param {uintptr} base_addr, DDMA控制器基地址
 */
void FDdmaSelfTest(uintptr base_addr)
{
    FDdmaRwRegister(base_addr, FDDMA_CTL_OFFSET, BIT(1) | BIT(0), "dma_ctl[rw]");
    FDdmaRwRegister(base_addr, FDDMA_CHAN_0_3_CFG_OFFSET, GENMASK(31, 0), "dma_chal_confg[rw]");
    FDdmaRwRegister(base_addr, FDDMA_STA_OFFSET,
                    BIT(28) | BIT(24) | BIT(20) | BIT(16) | BIT(12) | BIT(8) | BIT(4) | BIT(0),
                    "dma_sta[rw]");
    FDdmaRwRegister(base_addr, FDDMA_MASK_INTR_OFFSET,
                    GENMASK(7, 0) | BIT(31), "dma_mask_int[rw]");
    FDdmaRwRegister(base_addr, FDDMA_CHAN_BIND_OFFSET, GENMASK(7, 0), "dma_channel_bind[rw]");
    FDdmaRdRegister(base_addr, FDDMA_GCAP_OFFSET, "dma_gcap[rd]");
    FDdmaRwRegister(base_addr, FDDMA_CHAN_4_7_CFG_OFFSET, GENMASK(31, 0), "dma_chal_confg1[rw]");

    for (u32 chan = FDDMA_CHAN_0; chan < FDDMA_NUM_OF_CHAN; chan++)
    {
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_DDR_UP_ADDR_OFFSET(chan), 
                            GENMASK(31, 0), "dma_chalX_ddr_upaddr[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_DDR_LOW_ADDR_OFFSET(chan), 
                            GENMASK(31, 0), "dma_chalX_ddr_lwadd[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_DEV_ADDR_OFFSET(chan), 
                            GENMASK(31, 0), "dma_chalX_dev_addr[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_TS_OFFSET(chan), 
                            GENMASK(31, 0), "dma_chalX_ts[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_CRT_UP_ADDR_OFFSET(chan), 
                            GENMASK(31, 0), "dma_chalX_crt_upaddr[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_CRT_LOW_ADDR_OFFSET(chan), 
                            GENMASK(31, 0), "dma_chalX_crt_lwaddr[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_CTL_OFFSET(chan), 
                                    GENMASK(3, 0), "dma_chalX_ctl[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_STS_OFFSET(chan), 
                                    GENMASK(1, 0), "dma_chalX_sts[rw]", chan);
        FDdmaRwChanRegister(base_addr, FDDMA_CHAN_TIMEOUT_CNT_OFFSET(chan), 
                                    BIT(31) | GENMASK(27, 0), "dma_chalX_timeout_cnt[rw]", chan);
    }

    return;
}