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
 * FilePath: fsdio_hw.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:38:03
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2021/12/2    init
 */

#include "ft_assert.h"
#include "ft_debug.h"

#include "parameters.h"

#include "fsdio_hw.h"
#include "fsdio.h"

/***************************** Include Files *********************************/

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-HW"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/**
 * @name: FSdioWaitClkReady
 * @msg: 阻塞等待直到CLK Ready状态为1或者retry次数完成
 * @return {FError} FSDIO_SUCCESS: 成功，FSDIO_ERR_TIMEOUT: 等待超时
 * @param {uintptr} base_addr, FSDIO控制器基地址
 * @param {int} retries, 等待重试次数
 */
FError FSdioWaitClkReady(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    do
    {
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_CCLK_READY_OFFSET);
    } while ((FSDIO_CIU_CLK_READY != reg_val & FSDIO_CIU_CLK_READY) && 
             (retries-- > 0));
    
    if ((FSDIO_CIU_CLK_READY != reg_val & FSDIO_CIU_CLK_READY) && 
        (retries <= 0))
    {
        FSDIO_ERROR("wait clk ready timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;
    }

    return FSDIO_SUCCESS;
}

FError FSdioWaitCardBusy(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    do
    {
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_STATUS_OFFSET);
    } while ((FSDIO_STATUS_CARD_BUSY & reg_val) && 
             (retries-- > 0));

    if ((FSDIO_STATUS_CARD_BUSY & reg_val) && (retries <= 0))
    {
        FSDIO_ERROR("wait card not busy timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;
    }

    return FSDIO_SUCCESS;
}

FError FSdioWaitCmdSend(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    do
    {
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_CMD_OFFSET);
    } while ((FSDIO_CMD_START & reg_val) && 
             (retries-- > 0));

    if ((FSDIO_CMD_START & reg_val) && (retries <= 0))
    {
        FSDIO_ERROR("wait cmd send timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;
    }

    return FSDIO_SUCCESS;
}

FError FSdioWaitStatus(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

 	do
	{
		reg_val = FSDIO_INT_ALL & FSDIO_READ_REG(base_addr, FSDIO_REG_RAW_INTS_OFFSET);
	} while ((!reg_val) && (retries-- > 0));

	if (reg_val & FSDIO_INT_ERR)
	{
		FSDIO_ERROR("wait cmd failed !!! status: 0x%x", reg_val);
		return FSDIO_ERR_CMD_FAILED;
	}
	else if (retries <= 0)
	{
		FSDIO_ERROR("wait cmd timeout !!! status: 0x%x", reg_val);
		return FSDIO_ERR_TIMEOUT;
	}

    return FSDIO_SUCCESS;
}

FError FSdioWaitDMAStatus(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    do
    {
        reg_val = FSDIO_DMAC_STATUS_ALL & FSDIO_READ_REG(base_addr, FSDIO_REG_DMAC_STATUS_OFFSET);
    } while ((!reg_val) && (retries-- > 0));

    if (reg_val & FSDIO_DMAC_STATUS_ERR)
    {
        FSDIO_ERROR("wait transfer DMA failed !!!");
        return FSDIO_ERR_DATA_FAILED;
    }
    else if (retries <= 0)
    {
        FSDIO_ERROR("wait data transfer timeout!!!");
        return FSDIO_ERR_TIMEOUT;
    }

    return FSDIO_SUCCESS;
}

FError FSdioResetIDma(uintptr base_addr, int retries)
{
    FASSERT(retries > 1);
    u32 reg_val = 0;

    FSDIO_WRITE_REG(base_addr, FSDIO_REG_BUS_MODE_OFFSET, 0x0);
    reg_val = FSDIO_BUS_MODE_SWR;
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_BUS_MODE_OFFSET, reg_val); /* reset internal dma */

    do
    {
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_BUS_MODE_OFFSET);
    } while ((reg_val & FSDIO_BUS_MODE_SWR) && 
             (retries-- > 0));

    if ((reg_val & FSDIO_BUS_MODE_SWR) && (retries <= 0))
    {
        FSDIO_ERROR("reset internal dma timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;       
    }
    
    return FSDIO_SUCCESS;
}

FError FSdioResetCtrl(uintptr base_addr, u32 reset_bits, int retries)
{
    FASSERT(retries > 1);
    static const u32 all_reset_bits = FSDIO_CNTRL_DMA_RESET | FSDIO_CNTRL_FIFO_RESET | 
                                      FSDIO_CNTRL_CONTROLLER_RESET;
    u32 reg_val = 0;

    if ((reset_bits | all_reset_bits) != all_reset_bits)
    {
        FSDIO_ERROR("input reset bits 0x%x not support!!", reset_bits);
        return FSDIO_ERR_INVALID_PARA;
    }

    reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_CNTRL_OFFSET);
    reg_val |= reset_bits; /* set reset bits */
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CNTRL_OFFSET, reg_val);

    do
    {
        /* wait for the reset bits to be cleared by hardware */
        reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_CNTRL_OFFSET);
    } while ((reg_val & reset_bits) && (retries-- > 0));
    
    if ((reg_val & reset_bits) && (retries <= 0))
    {
        FSDIO_ERROR("wait reset done timeout !!! status: 0x%x",
                    reg_val);
        return FSDIO_ERR_TIMEOUT;
    }

    return FSdioSendPrivateCmd(base_addr, FSDIO_CMD_UPD_CLK, 0); /* update clk */
}

FError FSdioSendPrivateCmd(uintptr base_addr, u32 cmd, u32 arg)
{
    u32 reg_val = 0;
    u32 retries = 0;
    FError ret = FSDIO_SUCCESS;

    FSDIO_INFO("send cmd 0x%x with arg 0x%x", cmd, arg);   

    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CMDARG_OFFSET, arg); /* write cmd argument */

    ret = FSdioWaitCardBusy(base_addr, FSDIO_TIMEOUT); /* wait until card not busy */
    if (FSDIO_SUCCESS != ret)
        return ret;

    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CMD_OFFSET, FSDIO_CMD_START | cmd); /* send cmd */

    ret = FSdioWaitCmdSend(base_addr, FSDIO_TIMEOUT); /* wait until cmd send */
    if (FSDIO_SUCCESS != ret)
        return ret;

    return ret;
}

void FSdioSetBusWidth(uintptr base_addr, u32 width)
{
    u32 reg_val;

    switch (width)
    {
        case FSDIO_BUS_WIDTH_1:
            reg_val = FSDIO_BUS_1BITS;
            break;
        case FSDIO_BUS_WIDTH_4:
            reg_val = FSDIO_BUS_4BITS;
            break;
        case FSDIO_BUS_WIDTH_8:
            reg_val = FSDIO_BUS_8BITS;
            break;
        default:
            reg_val = FSDIO_BUS_4BITS;
            break;
    }

    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CTYPE_OFFSET, reg_val);
    FSDIO_INFO("bus width = %d", width);
    return;    
}

u32 FSdioGetBusWidth(uintptr base_addr)
{
    u32 reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_CTYPE_OFFSET);
    u32 bus_width = FSDIO_BUS_WIDTH_1;

    if (FSDIO_BUS_8BITS & reg_val)
    {
        bus_width = FSDIO_BUS_WIDTH_8;
    }
    else if (FSDIO_BUS_4BITS & reg_val)
    {
        bus_width = FSDIO_BUS_WIDTH_4;
    }

    return bus_width;
}

void FSdioSetDDRMode(uintptr base_addr, boolean enable)
{
    if (enable)
    {
        FSDIO_SET_BITS(base_addr, FSDIO_REG_UHS_REG_OFFSET, FSDIO_UHS_REG_DDR);
        FSDIO_SET_BITS(base_addr, FSDIO_REG_EMMC_DDR_REG_OFFSET, FSDIO_EMMC_DDR_CYCLE);
    }
    else
    {
        FSDIO_CLR_BITS(base_addr, FSDIO_REG_UHS_REG_OFFSET, FSDIO_UHS_REG_DDR);
        FSDIO_CLR_BITS(base_addr, FSDIO_REG_EMMC_DDR_REG_OFFSET, FSDIO_EMMC_DDR_CYCLE);
    }

    FSDIO_INFO("ddr mode= %d", enable);
    return;    
}

void FSdioSetCardClkFreq(uintptr base_addr, u32 input_clk_hz)
{
    u32 reg_val;
    u32 first_uhs_div;
    u32 div, drv, sample;

    FSDIO_INFO("will change clock, clk_rate: %ld, input clk: %d",
               FSDIO_CLK_RATE_HZ, input_clk_hz);

    FSdioSetClk(base_addr, FALSE); /* disable clk */

    if (FSDIO_25_MHZ <= input_clk_hz)
    {
        reg_val = FSDIO_UHS_REG(0x1, 0x0, 0x4) | FSDIO_UHS_EXT_CLK_ENA;
    }
    else if (FSDIO_400_KHZ == input_clk_hz)
    {
        reg_val = FSDIO_UHS_REG(0x0, 0x1, 0x5) | FSDIO_UHS_EXT_CLK_ENA;
    }
    else
    {
        reg_val = FSDIO_UHS_REG(0x1, 0x0, 0x5) | FSDIO_UHS_EXT_CLK_ENA;
    }

    FSDIO_WRITE_REG(base_addr, FSDIO_REG_UHS_REG_EXT_OFFSET, reg_val); 

    /* set clk divider */
    first_uhs_div = ((FSDIO_UHS_CLK_DIV_MASK & reg_val) >> 8) + 1;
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

    reg_val = FSDIO_CLK_DIV(sample, drv, div);
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_CLKDIV_OFFSET, reg_val);

    FSDIO_INFO("UHS_REG_EXT ext: %x, CLKDIV: %x",
               FSDIO_READ_REG(base_addr, FSDIO_REG_UHS_REG_EXT_OFFSET),
               FSDIO_READ_REG(base_addr, FSDIO_REG_CLKDIV_OFFSET));

    FSdioSetClk(base_addr, TRUE); /* enable clk */
    return;
}