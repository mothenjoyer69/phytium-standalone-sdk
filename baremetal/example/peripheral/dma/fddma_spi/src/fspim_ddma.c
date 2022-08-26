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
 * FilePath: fspim_ddma.c
 * Date: 2022-07-06 11:36:51
 * LastEditTime: 2022-07-06 11:36:52
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include "ft_debug.h"
#include "parameters.h"

#include "fspim_ddma.h"
#include "fspim_hw.h"
#include "fddma_hw.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static const u32 spim_rx_slave_id[FSPI_DEVICE_NUM] = 
{
    [FSPI0_ID] = FDDMA0_SPIM0_RX_SLAVE_ID,
    [FSPI1_ID] = FDDMA0_SPIM1_RX_SLAVE_ID,
    [FSPI2_ID] = FDDMA0_SPIM2_RX_SLAVE_ID,
    [FSPI3_ID] = FDDMA0_SPIM3_RX_SLAVE_ID
};

static const u32 spim_tx_slave_id[FSPI_DEVICE_NUM] = 
{
    [FSPI0_ID] = FDDMA0_SPIM0_TX_SLAVE_ID,
    [FSPI1_ID] = FDDMA0_SPIM1_TX_SLAVE_ID,
    [FSPI2_ID] = FDDMA0_SPIM2_TX_SLAVE_ID,
    [FSPI3_ID] = FDDMA0_SPIM3_TX_SLAVE_ID
};
/***************** Macros (Inline Functions) Definitions *********************/
#define FDDMA_DEBUG_TAG "DDMA-SPIM"
#define FDDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
FError FSpimSetupRxDMAChannel(FSpimDDMA *const instance, FDdmaChanIndex chan, void *mem_dst, uintptr trans_len)
{
    FASSERT(instance);
    FASSERT(instance->spim);
    FASSERT(instance->ddma);
    FSpim *spim_p = instance->spim;
    FDdma *ddma_p = instance->ddma;
    FDdmaChanConfig *chan_config = &instance->rx_chan.config;
    u32 spim_id = spim_p->config.instance_id;
    uintptr spim_base = spim_p->config.base_addr;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != spim_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        FDDMA_ERROR("SPIM-%d or DDMA-%d not yet init !!!", spim_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    /* parpare rx channel configs */
    chan_config->id = chan;
    chan_config->slave_id = spim_rx_slave_id[spim_id];
    chan_config->ddr_addr = (uintptr)mem_dst;
    chan_config->dev_addr = spim_base + FSPIM_DR_OFFSET; /* spi fifo */
    chan_config->req_mode = FDDMA_CHAN_REQ_RX;
    chan_config->timeout = 0xffff;
    chan_config->trans_len = trans_len;   

    FDDMA_INFO("rx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d",
                chan_config->id,
                chan_config->slave_id,
                chan_config->ddr_addr,
                chan_config->dev_addr,
                (FDDMA_CHAN_REQ_TX == chan_config->req_mode) ? "mem=>dev" : "dev=>mem",
                chan_config->trans_len);

    /* allocate rx channel */
    ret = FDdmaAllocateChan(ddma_p, &(instance->rx_chan), chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("rx channel bind failed: 0x%x", ret);
        return ret;
    }


    return ret;
}

FError FSpimSetupTxDMAChannel(FSpimDDMA *const instance, FDdmaChanIndex chan, void *mem_src, uintptr trans_len)
{
    FASSERT(instance);
    FASSERT(instance->spim);
    FASSERT(instance->ddma);
    FSpim *spim_p = instance->spim;
    FDdma *ddma_p = instance->ddma;
    FDdmaChanConfig *chan_config = &instance->tx_chan.config;
    u32 spim_id = spim_p->config.instance_id;
    uintptr spim_base = spim_p->config.base_addr;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != spim_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        FDDMA_ERROR("SPIM-%d or DDMA-%d not yet init !!!", spim_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    chan_config->id = chan;
    chan_config->slave_id = spim_tx_slave_id[spim_id];
    chan_config->ddr_addr = (uintptr)mem_src;
    chan_config->dev_addr = spim_base + FSPIM_DR_OFFSET; /* spi fifo */
    chan_config->req_mode = FDDMA_CHAN_REQ_TX;
    chan_config->timeout = 0xffff;
    chan_config->trans_len = trans_len;    

    FDDMA_INFO("tx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d",
                chan_config->id,
                chan_config->slave_id,
                chan_config->ddr_addr,
                chan_config->dev_addr,
                (FDDMA_CHAN_REQ_TX == chan_config->req_mode) ? "mem=>dev" : "dev=>mem",
                chan_config->trans_len);

    /* allocate tx channel */
    ret = FDdmaAllocateChan(ddma_p, &(instance->tx_chan), chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("tx channel bind failed: 0x%x", ret);
        return ret;
    }


    return ret;
}

FError FSpimRevokeRxDMAChannel(FSpimDDMA *const instance)
{
    FASSERT(instance);
    FASSERT(instance->spim);
    FASSERT(instance->ddma); 
    FSpim *spim_p = instance->spim;
    FDdma *ddma_p = instance->ddma;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != spim_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        FDDMA_ERROR("SPIM-%d or DDMA-%d not yet init !!!", spim_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    ret = FDdmaDeactiveChan(&(instance->rx_chan));
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("rx channel stop failed: 0x%x", ret);
        return FDDMA_ERR_CHAN_RUNNING;
    }

    return FDdmaDellocateChan(&(instance->rx_chan));    
}

FError FSpimRevokeTxDMAChannel(FSpimDDMA *const instance)
{
    FASSERT(instance);
    FASSERT(instance->spim);
    FASSERT(instance->ddma);
    FSpim *spim_p = instance->spim;
    FDdma *ddma_p = instance->ddma; 
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != spim_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        FDDMA_ERROR("SPIM-%d or DDMA-%d not yet init !!!", spim_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    ret = FDdmaDeactiveChan(&(instance->tx_chan));
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("tx channel stop failed: 0x%x", ret);
        return FDDMA_ERR_CHAN_RUNNING;
    }

    return FDdmaDellocateChan(&(instance->tx_chan));    
}

FError FSpimStartDMATransfer(FSpimDDMA *const instance, boolean tx, boolean rx)
{
	FASSERT(instance);
    FASSERT(instance->spim);
    FASSERT(instance->ddma);
	u32 reg_val;
    FSpim *spim_p = instance->spim;
    FDdma *ddma_p = instance->ddma;
	uintptr spim_base = spim_p->config.base_addr;
    uintptr ddma_base = ddma_p->config.base_addr;
	u32 data_width = spim_p->config.n_bytes;
    FDdmaChanIndex rx_chan_id = instance->rx_chan.config.id;
    FDdmaChanIndex tx_chan_id = instance->tx_chan.config.id;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != spim_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        FDDMA_ERROR("SPIM-%d or DDMA-%d not yet init !!!", spim_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    if (FDdmaIsChanRunning(ddma_base, rx_chan_id) || 
        FDdmaIsChanRunning(ddma_base, tx_chan_id))
    {
        FDDMA_ERROR("rx or tx chan is already running !!!");        
        return FDDMA_ERR_CHAN_BINDED;
    }

    /* enable rx channel and ready for use */
    ret = FDdmaActiveChan(&(instance->rx_chan));
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("rx channel start failed: 0x%x", ret);
        return ret;
    }

    /* enable tx channel and ready for use */
    ret = FDdmaActiveChan(&(instance->tx_chan));
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("tx channel start failed: 0x%x", ret);
        return ret;
    }

    ret = FDdmaStart(ddma_p);
    if (FDDMA_SUCCESS != ret)
    {
        FDDMA_ERROR("start ddma failed: 0x%x", ret);
        return ret;
    }

	return FSpimTransferDMA(spim_p, TRUE, TRUE);
}

FError FSpimStopDMATransfer(FSpimDDMA *const instance)
{
	FASSERT(instance);
    FASSERT(instance->spim);
    FASSERT(instance->ddma);
    FSpim *spim_p = instance->spim;
    FDdma *ddma_p = instance->ddma;
	uintptr spim_base = spim_p->config.base_addr;

    if ((FT_COMPONENT_IS_READY != spim_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        FDDMA_ERROR("SPIM-%d or DDMA-%d not yet init !!!", spim_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    return FDdmaStop(ddma_p);
}