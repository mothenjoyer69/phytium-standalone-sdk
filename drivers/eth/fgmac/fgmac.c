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
 * FilePath: fgmac.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:32:11
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


/***************************** Include Files *********************************/
#include <string.h>

#include "ft_io.h"
#include "ft_error_code.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "fgmac_hw.h"
#include "fgmac.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGMAC_DEBUG_TAG "FGMAC"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)


/************************** Function Prototypes ******************************/
static FError FGmacReset(FGmac *instance_p);
static FError FGmacResetDma(FGmac *instance_p);

/************************** Variable Definitions *****************************/

/*****************************************************************************/

/* 此文件主要为了完成用户对外接口，用户可以使用这些接口直接开始工作 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

/**
 * @name: FGmacCfgInitialize
 * @msg: 完成FGMAC驱动实例的初始化，使之可以使用
 * @return {FError} 驱动初始化的错误码信息，FGMAC_SUCCESS 表示初始化成功，其它返回值表示初始化失败
 * @param {FGmac} *instance_p 驱动控制数据
 * @param {FGmacConfig} *cofig_p 驱动配置数据
 * @note 此函数会重置FGMAC控制器和FGMAC控制数据
 */
FError FGmacCfgInitialize(FGmac *instance_p, const FGmacConfig *input_config_p)
{
	FASSERT(instance_p && input_config_p);
    FError ret = FGMAC_SUCCESS; 

   	/* indicating device is started */
	if (FT_COMPONENT_IS_READY == instance_p->is_ready)
	{
		FGMAC_WARN("device is already initialized!!!");
	}

	/* de-initialize device instance */
	FGmacDeInitialize(instance_p);
	instance_p->config = *input_config_p;

    /* reset gmac ctrl */
	ret = FGmacReset(instance_p);
	if (FGMAC_SUCCESS != ret)
		return ret;

	/* reset dma ctrl */
	ret = FGmacResetDma(instance_p);
	if (FGMAC_SUCCESS == ret)
	{
		instance_p->is_ready = FT_COMPONENT_IS_READY;
	}

	return ret;	
}

/**
 * @name: FGmacDeInitialize
 * @msg: 完成FGMAC驱动实例去使能，清零实例数据
 * @return {FError} 驱动初始化的错误码信息，FGMAC_SUCCESS 表示去初始化成功，其它返回值表示去初始化失败
 * @param {FGmac} *instance_p 驱动控制数据
 * @note 此函数会重置FGMAC控制数据
 */
FError FGmacDeInitialize(FGmac *instance_p)
{
	FASSERT(instance_p);
    FError ret = FGMAC_SUCCESS;

    instance_p->is_ready = 0;
    memset(instance_p, 0, sizeof(*instance_p));

	return ret;	
}

/**
 * @name: FGmacReset
 * @msg: 重置FGMAC控制器
 * @return {*}
 * @param {FGmac} *instance_p 驱动控制数据
 */
static FError FGmacReset(FGmac *instance_p)
{
	FASSERT(instance_p);
	FGmacMacAddr mac_addr;
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FGMAC_SUCCESS;
	u32 reg_val;
    static boolean swr_done = FALSE;    

	/* do software reset only for the first init */
    if (FALSE == swr_done)
    {
        ret = FGmacSoftwareReset(base_addr, FGMAC_RETRY_TIMES);
        if (FGMAC_SUCCESS != ret)
            return ret;

        swr_done = TRUE;
    }

	/* backup mac address before software reset */
	memset(mac_addr, 0, sizeof(mac_addr));
	FGmacGetMacAddr(base_addr, mac_addr);

    /* recover mac address after softwate reset */
	FGmacSetMacAddr(base_addr, mac_addr);

	/* set bus mode */
	FGMAC_WRITE_REG32(base_addr, FGMAC_DMA_BUS_MODE_OFFSET, FGMAC_DMA_BUS_INIT);

	ret = FGmacFlushTxFifo(base_addr, FGMAC_RETRY_TIMES);
	if (FGMAC_SUCCESS != ret)
		return ret;

    /* gmac ctrl init */
    FGMAC_WRITE_REG32(base_addr, FGMAC_CONF_OFFSET, FGMAC_CONF_INIT);

	/* disable flow control */ 
    FGMAC_WRITE_REG32(base_addr, FGMAC_FLOW_CTRL_OFFSET, 0x0); 

	/* clear dma status */
    FGMAC_SET_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET, FGMAC_DMA_STATUS_CLR_ABLE);
    
	/* disable all interrupts */
	FGMAC_WRITE_REG32(base_addr, FGMAC_DMA_INTR_OFFSET, 0x0);

    /********ctrl reg*********/
    /* Set the WD bit according to ETH Watchdog value */
    /* Set the JD: bit according to ETH Jabber value */
    /* Set the IFG bit according to ETH InterFrameGap value */
    /* Set the DCRS bit according to ETH CarrierSense value */
    /* Set the FES bit according to ETH Speed value */
    /* Set the DO bit according to ETH ReceiveOwn value */
    /* Set the LM bit according to ETH LoopbackMode value */
    /* Set the DM bit according to ETH Mode value */
    /* Set the IPCO bit according to ETH ChecksumOffload value */
    /* Set the DR bit according to ETH RetryTransmission value */
    /* Set the ACS bit according to ETH AutomaticPadCRCStrip value */
    /* Set the BL bit according to ETH BackOffLimit value */
    /* Set the DC bit according to ETH DeferralCheck value */ 
    reg_val  = FGMAC_READ_REG32(base_addr, FGMAC_CONF_OFFSET);
    reg_val &= ~(FGMAC_CONF_WD | FGMAC_CONF_JD | FGMAC_CONF_DCRS | FGMAC_CONF_DO |
                 FGMAC_CONF_LOOPBACK_MODE);
    reg_val |= FGMAC_CONF_IFG(0);

	if (FGMAC_CHECKSUM_BY_HARDWARE == instance_p->config.cheksum_mode)
		reg_val |= FGMAC_CONF_IPC;
	else
		reg_val &= ~FGMAC_CONF_IPC;

    reg_val |= FGMAC_CONF_DISABLE_RETRY;
    reg_val &= ~FGMAC_CONF_ACS;
    reg_val |= FGMAC_CONF_BL(0);
    reg_val &= ~FGMAC_CONF_DC;

    reg_val &= ~FGMAC_CONF_FES;
    FGMAC_WRITE_REG32(base_addr, FGMAC_CONF_OFFSET, reg_val);

    /********filter reg*********/
    /* Set the RA bit according to ETH ReceiveAll value */
    /* Set the SAF and SAIF bits according to ETH SourceAddrFilter value */
    /* Set the PCF bit according to ETH PassControlFrames value */
    /* Set the DBF bit according to ETH BroadcastFramesReception value */
    /* Set the DAIF bit according to ETH DestinationAddrFilter value */
    /* Set the PR bit according to ETH PromiscuousMode value */
    /* Set the PM, HMC and HPF bits according to ETH MulticastFramesFilter value */
    /* Set the HUC and HPF bits according to ETH UnicastFramesFilter value */    
    reg_val  = FGMAC_READ_REG32(base_addr, FGMAC_FRAME_FILTER_OFFSET);
    reg_val |= FGMAC_FRAME_FILTER_RA;
    reg_val |= FGMAC_FRAME_FILTER_PCF(2);
    reg_val &= ~FGMAC_FRAME_FILTER_PM;
    reg_val &= ~FGMAC_FRAME_FILTER_DBF;
    reg_val &= ~FGMAC_FRAME_FILTER_DAIF;
    reg_val &= ~FGMAC_FRAME_FILTER_PR;  
    FGMAC_WRITE_REG32(base_addr, FGMAC_FRAME_FILTER_OFFSET, reg_val);

	/********hash reg*********/ 
	FGMAC_WRITE_REG32(base_addr, FGMAC_HASH_HIGH_OFFSET, 0x0);
	FGMAC_WRITE_REG32(base_addr, FGMAC_HASH_LOW_OFFSET, 0x0);

    /********flow ctrl reg*********/
    /* Set the PT bit according to ETH PauseTime value */
    /* Set the DZPQ bit according to ETH ZeroQuantaPause value */
    /* Set the PLT bit according to ETH PauseLowThreshold value */
    /* Set the UP bit according to ETH UnicastPauseFrameDetect value */
    /* Set the RFE bit according to ETH ReceiveFlowControl value */
    /* Set the TFE bit according to ETH TransmitFlowControl value */   
    reg_val  = FGMAC_READ_REG32(base_addr, FGMAC_FLOW_CTRL_OFFSET);
    reg_val |= FGMAC_FLOW_DZPQ;
    reg_val |= FGMAC_FLOW_PLT(0);
    reg_val &= ~FGMAC_FLOW_RFE;
    reg_val &= ~FGMAC_FLOW_TFE;
    FGMAC_WRITE_REG32(base_addr, FGMAC_FLOW_CTRL_OFFSET, reg_val);

   /********vlan tag reg*********/ 
    /* Set the ETV bit according to ETH VLANTagComparison value */
    /* Set the VL bit according to ETH VLANTagIdentifier value */     
    reg_val = FGMAC_VLAN_TAG_VL(0);
    reg_val &= ~FGMAC_VLAN_TAG_ETV; 
    FGMAC_WRITE_REG32(base_addr, FGMAC_VLAN_TAG_OFFSET, reg_val);

	return ret;
}

static FError FGmacResetDma(FGmac *instance_p)
{
	FASSERT(instance_p);
	u32 reg_val;
	FError ret = FGMAC_SUCCESS;
	uintptr base_addr = instance_p->config.base_addr;

    /********dma op reg*********/
    /* Set the DT bit according to ETH DropTCPIPChecksumErrorFrame value */
    /* Set the RSF bit according to ETH ReceiveStoreForward value */
    /* Set the DFF bit according to ETH FlushReceivedFrame value */
    /* Set the TSF bit according to ETH TransmitStoreForward value */
    /* Set the TTC bit according to ETH TransmitThresholdControl value */
    /* Set the FEF bit according to ETH ForwardErrorFrames value */
    /* Set the FUF bit according to ETH ForwardUndersizedGoodFrames value */
    /* Set the RTC bit according to ETH ReceiveThresholdControl value */
    /* Set the OSF bit according to ETH SecondFrameOperate value */    
    reg_val  = FGMAC_READ_REG32(base_addr, FGMAC_DMA_OP_OFFSET);
    reg_val &= FGMAC_DMA_OP_CLEAR_MASK;
    reg_val &= ~FGMAC_DMA_OP_DT;
    reg_val |= FGMAC_DMA_OP_RSF;
    reg_val &= ~FGMAC_DMA_OP_DFF;
    reg_val |= FGMAC_DMA_OP_TSF;
    reg_val |= FGMAC_DMA_OP_TTC(7);
    reg_val |= FGMAC_DMA_OP_OSF;
    FGMAC_WRITE_REG32(base_addr, FGMAC_DMA_OP_OFFSET, reg_val);

    /********dma bus mode reg*********/
    /* Set the AAL bit according to ETH AddressAlignedBeats value */
    /* Set the FB bit according to ETH FixedBurst value */
    /* Set the RPBL and 4*PBL bits according to ETH RxDMABurstLength value */
    /* Set the PBL and 4*PBL bits according to ETH TxDMABurstLength value */
    /* Set the Enhanced DMA descriptors bit according to ETH EnhancedDescriptorFormat value*/
    /* Set the DSL bit according to ETH DesciptorSkipLength value */
    /* Set the PR and DA bits according to ETH DMAArbitration value */    
    reg_val  = FGMAC_READ_REG32(base_addr, FGMAC_DMA_BUS_MODE_OFFSET);
    reg_val |= FGMAC_DMA_BUS_AAL;
    reg_val |= FGMAC_DMA_BUS_FB;
    reg_val |= FGMAC_DMA_BUS_RPBL(32);
    reg_val |= FGMAC_DMA_BUS_PBL(32);
    reg_val |= FGMAC_DMA_BUS_ATDS;
    reg_val |= FGMAC_DMA_BUS_PR(0);
    reg_val |= FGMAC_DMA_BUS_USP;
	FGMAC_WRITE_REG32(base_addr, FGMAC_DMA_BUS_MODE_OFFSET, reg_val);

	FGMAC_WRITE_REG32(base_addr, FGMAC_DMA_AXI_BUS_MOD_OFFSET, 0x0000000e);

	return FGMAC_SUCCESS;
}