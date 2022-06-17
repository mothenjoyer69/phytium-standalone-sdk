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
 * FilePath: fsdio.c
 * Date: 2022-05-26 16:27:54
 * LastEditTime: 2022-05-26 16:27:54
 * Description:  This files is for SDIO user function implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2021/12/2    init
 * 1.1   zhugengyu  2022/6/6     modify according to tech manual.
 */

/***************************** Include Files *********************************/

#include "ft_io.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_types.h"
#include "fsleep.h"

#include "cache.h"

#include "fsdio_hw.h"
#include "fsdio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
static FError FSdioReset(FSdio *const instance_p);

/*****************************************************************************/
/**
 * @name: FSdioCfgInitialize
 * @msg: initialization SDIO controller instance
 * @return {FError} FSDIO_SUCCESS if initialization success, otherwise failed
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioConfig} *input_config_p, SDIO controller configure
 * @note get into card-detect mode after initialization, bus width = 1, card freq = 400kHz
 */
FError FSdioCfgInitialize(FSdio *const instance_p, const FSdioConfig *input_config_p)
{
	FASSERT(instance_p && input_config_p);
	FError ret = FSDIO_SUCCESS;

	if (FT_COMPONENT_IS_READY == instance_p->is_ready)
	{
		FSDIO_WARN("device is already initialized!!!");
	}

    if (&instance_p->config != input_config_p)
	    instance_p->config = *input_config_p;

    ret = FSdioReset(instance_p); /* reset the device */

	if (FSDIO_SUCCESS == ret)
	{
		instance_p->is_ready = FT_COMPONENT_IS_READY;
        FSDIO_INFO("device initialize success !!!");
    }

    return ret;
}

/**
 * @name: FSdioDeInitialize
 * @msg: deinitialization SDIO controller instance
 * @return {NONE}
 * @param {FSdio} *instance_p, SDIO controller instance
 */
void FSdioDeInitialize(FSdio *const instance_p)
{
	FASSERT(instance_p);
    uintptr base_addr = instance_p->config.base_addr;

    FSdioSetInterruptMask(instance_p, FSDIO_GENERAL_INTR, FSDIO_INT_ALL, FALSE); /* 关闭控制器中断位 */
    FSdioSetInterruptMask(instance_p, FSDIO_IDMA_INTR, FSDIO_DMAC_INT_ENA_ALL, FALSE); /* 关闭DMA中断位 */

    FSdioClearRawStatus(base_addr); /* 清除中断状态 */
    FSdioClearDMAStatus(base_addr);

    FSDIO_CLR_BIT(base_addr, FSDIO_PWREN_OFFSET, FSDIO_PWREN_ENABLE); /* 关闭电源 */
    FSdioSetClockEnable(base_addr, FALSE); /* 关闭卡时钟 */
    FSDIO_CLR_BIT(base_addr, FSDIO_UHS_REG_EXT_OFFSET, FSDIO_UHS_EXT_CLK_ENA); /* 关闭外部时钟 */
    FSDIO_CLR_BIT(base_addr, FSDIO_UHS_REG_OFFSET, FSDIO_UHS_REG_VOLT_180); /* 恢复为3.3v默认电压 */

    instance_p->is_ready = 0;
}

/**
 * @name: FSdioSetClkFreq
 * @msg: Set the Card clock freqency
 * @return {None}
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {u32} input_clk_hz, Card clock freqency in Hz
 */
void FSdioSetClkFreq(FSdio *const instance_p, u32 input_clk_hz)
{
	FASSERT(instance_p);
	uintptr base_addr = instance_p->config.base_addr;
    u32 reg_val;
    u32 first_uhs_div;
    u32 div, drv, sample;

    FSDIO_INFO("will change clock, clk_rate: %ld, input clk: %d",
               FSDIO_CLK_RATE_HZ, input_clk_hz);

    FSdioSetClockEnable(base_addr, FALSE); /* disable clk */

    if (FSDIO_25_MHZ <= input_clk_hz)
    {
        reg_val = FSDIO_UHS_REG(0x1, 0x0, 0x4) | FSDIO_UHS_EXT_CLK_ENA;
        FASSERT_MSG(0x1000402 == reg_val, "uhs cfg for [25Mhz: inf]");
    }
    else if (FSDIO_400_KHZ == input_clk_hz)
    {
        reg_val = FSDIO_UHS_REG(0x0, 0x1, 0x5) | FSDIO_UHS_EXT_CLK_ENA;
        FASSERT_MSG(0x10502 == reg_val, "uhs cfg for [400Khz: 25Mhz)");
    }
    else
    {
        reg_val = FSDIO_UHS_REG(0x1, 0x0, 0x5) | FSDIO_UHS_EXT_CLK_ENA;
        FASSERT_MSG(0x01000502 == reg_val, "uhs cfg for [0: 400Khz)");
    }

    FSDIO_WRITE_REG(base_addr, FSDIO_UHS_REG_EXT_OFFSET, reg_val); 

    /* set clk divider */
    first_uhs_div = FSDIO_UHS_CLK_DIV_GET(reg_val) + 1;
    div = FSDIO_CLK_RATE_HZ / (2 * first_uhs_div * input_clk_hz);

    if ((2 < div) && (FSDIO_25_MHZ < input_clk_hz))
    {
        drv = div / 3;
        sample = div / 2;
    }
    else if (FSDIO_25_MHZ == input_clk_hz)
    {
        drv = 0;
        sample = div / 2;
    }
    else if (FSDIO_400_KHZ == input_clk_hz)
    {
        drv = div / 2;
        sample = 200;
    }
    else
    {
        sample = div / 2;
        drv = sample;
    }

    FSDIO_WRITE_REG(base_addr, FSDIO_CLKDIV_OFFSET, FSDIO_CLK_SAMPLE_SET(sample) |
                                                    FSDIO_CLK_DRV_SET(drv) |
                                                    FSDIO_CLK_DIVIDER_SET(div));

    FSdioSetClockEnable(base_addr, TRUE); /* enable clk */

    FSDIO_INFO("UHS_REG_EXT ext: %x, CLKDIV: %x",
               FSDIO_READ_REG(base_addr, FSDIO_UHS_REG_EXT_OFFSET),
               FSDIO_READ_REG(base_addr, FSDIO_CLKDIV_OFFSET));

    return;
}

/**
 * @name: FSdioWaitClkReady
 * @msg: Wait clock ready after modify clock setting
 * @return {FError} FSDIO_SUCCESS if wait success, FSDIO_ERR_TIMEOUT if wait timeout
 * @param {uintptr} base_addr, base address of SDIO controller
 * @param {int} retries, retry times in waiting
 */
static FError FSdioWaitClkReady(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    do
    {
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_GPIO_OFFSET);
    } while (!(reg_val & FSDIO_CLK_READY) && (retries-- > 0));
    
    if (!(reg_val & FSDIO_CLK_READY) && (retries <= 0))
    {
        FSDIO_ERROR("wait clk ready timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;
    }

    return FSDIO_SUCCESS;
}

/**
 * @name: FSdioSendUpdateClkCmd
 * @msg: Send private command to update clock
 * @return {FError} FSDIO_SUCCESS if wait success, FSDIO_ERR_TIMEOUT if update failed
 * @param {uintptr} base_addr, base address of SDIO controller
 * @param {int} retries, retry times in waiting command done status
 */
static FError FSdioSendUpdateClkCmd(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    FSDIO_WRITE_REG(base_addr, FSDIO_CMD_OFFSET, FSDIO_CMD_START | FSDIO_CMD_UPD_CLK);

    do
    {
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_CMD_OFFSET);
    } while ((reg_val & FSDIO_CMD_START) && (retries-- > 0)); 

    if ((reg_val & FSDIO_CMD_START) && (retries <= 0))
    {
        FSDIO_ERROR("wait clk update cmd timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;        
    }

    return FSDIO_SUCCESS;
}

/**
 * @name: FSdioReset
 * @msg: Reset SDIO controller instance
 * @return {FError} FSDIO_SUCCESS if reset success
 * @param {FSdio} *instance_p, SDIO controller instance
 */
static FError FSdioReset(FSdio *const instance_p)
{
	FASSERT(instance_p);
	uintptr base_addr = instance_p->config.base_addr;
	u32 reg_val;
	FError ret = FSDIO_SUCCESS;
    
    /* 复位FIFO和DMA */
    if (FSDIO_IDMA_TRANS_MODE == instance_p->config.trans_mode)
    {
        FSdioResetCtrl(base_addr, FSDIO_CNTRL_FIFO_RESET | FSDIO_CNTRL_DMA_RESET);
    }
    else
    {
        FSdioResetCtrl(base_addr, FSDIO_CNTRL_FIFO_RESET);
    }

    /* 复位卡 */
    FSdioResetCard(base_addr);

    /* 复位idma */
    if (FSDIO_IDMA_TRANS_MODE == instance_p->config.trans_mode)
    {
        FSdioResetIDMA(base_addr);
    }

    /* 标准模式设置电压为3.3v, UHS模式设置电压为1.8v */
    if (FSDIO_SD_1_8V_VOLTAGE == instance_p->config.voltage)
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_UHS_REG_OFFSET, FSDIO_UHS_REG_VOLT_180);
    }
    else
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_UHS_REG_OFFSET, FSDIO_UHS_REG_VOLT_330);        
    }

    /* 使能电源 */
    FSDIO_WRITE_REG(base_addr, FSDIO_PWREN_OFFSET, FSDIO_PWREN_ENABLE); 

    /* 使能IDMA */
    if (FSDIO_IDMA_TRANS_MODE == instance_p->config.trans_mode)
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_BUS_MODE_OFFSET, FSDIO_BUS_MODE_DE); 
    }
    else
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_BUS_MODE_OFFSET, 0U);
    }

    /* 复位描述符地址 */
    FSdioSetDescriptor(base_addr, 0U);

    /* 使能全局中断和IDMA */
    if (FSDIO_IDMA_TRANS_MODE == instance_p->config.trans_mode)
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_CNTRL_OFFSET, 
                        FSDIO_CNTRL_USE_INTERNAL_DMAC | FSDIO_CNTRL_INT_ENABLE);
    }
    else
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_CNTRL_OFFSET, FSDIO_CNTRL_INT_ENABLE);
    }

    /* fifo 配置 */
    if (FSDIO_PIO_TRANS_MODE == instance_p->config.trans_mode)
    {
        /* pio 模式下必须一次传送一块数据，512字节 */
        reg_val = FSDIO_FIFOTH(FSDIO_FIFOTH_DMA_TRANS_1, FSDIO_PIO_RX_WMARK, FSDIO_PIO_TX_WMARK);
    }
    else
    {
        reg_val = FSDIO_FIFOTH(FSDIO_FIFOTH_DMA_TRANS_1, FSDIO_DMA_RX_WMARK, FSDIO_DMA_TX_WMARK);
    }
    FSDIO_WRITE_REG(base_addr, FSDIO_FIFOTH_OFFSET, reg_val);

    /* 修改时钟频率前需要先关断时钟，否则修改不会生效 */
    FSdioSetClockEnable(base_addr, FALSE);

    /* clk div, 设置一级时钟分频参数 */
    FSDIO_WRITE_REG(base_addr, FSDIO_UHS_REG_EXT_OFFSET, 
                               FSDIO_UHS_CLK_DIV(49) | FSDIO_UHS_EXT_CLK_ENA);

    /* 读 gpio 寄存器, 等待时钟分频完成 */
    ret = FSdioWaitClkReady(base_addr, FSDIO_TIMEOUT);
	if (FSDIO_SUCCESS != ret)
		return ret;


    /* 配置 clkdiv 寄存器，设置二级时钟分频参数 */
    FSDIO_WRITE_REG(base_addr, FSDIO_CLKDIV_OFFSET,
                               FSDIO_CLK_DRV_SET(0) | FSDIO_CLK_SAMPLE_SET(1) | 
                               FSDIO_CLK_DIVIDER_SET(50));

    /* 配置 clkena 寄存器，开启时钟 */
    FSdioSetClockEnable(base_addr, TRUE);

    /* 配置命令和数据超时为最长 */
    FSDIO_WRITE_REG(base_addr, FSDIO_TMOUT_OFFSET, 
                    FSDIO_TIMEOUT_DATA(0xffffff, 0xff));

    /* 配置 cmd 寄存器，更新时钟，等待时钟更新完成 */
    ret = FSdioSendUpdateClkCmd(base_addr, FSDIO_TIMEOUT);
	if (FSDIO_SUCCESS != ret)
		return ret;

    return ret;
}