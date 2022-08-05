/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: ethernetif_hw.c
 * Date: 2022-04-02 16:43:32
 * LastEditTime: 2022-04-19 21:27:57
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fxmac.h"
#include "ethernetif.h"
#include "lwipopts.h"
#include "interrupt.h"
#include "eth_ieee_reg.h"
#include "cpu_info.h"
#include "ft_debug.h"

#define FXMAC_LWIP_HW_DEBUG_TAG "FXMAC_LWIP_HW"
#define FXMAC_LWIP_HW_PRINT_E(format, ...) FT_DEBUG_PRINT_E(FXMAC_LWIP_HW_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_LWIP_HW_PRINT_I(format, ...) FT_DEBUG_PRINT_I(FXMAC_LWIP_HW_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_LWIP_HW_PRINT_D(format, ...) FT_DEBUG_PRINT_D(FXMAC_LWIP_HW_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_LWIP_HW_PRINT_W(format, ...) FT_DEBUG_PRINT_W(FXMAC_LWIP_HW_DEBUG_TAG, format, ##__VA_ARGS__)


void FXmacInit(ethernetif *ethernetif_p, struct netif *netif)
{
	FXmac *xmac_p;
	u32 status = FT_SUCCESS;
	xmac_p = &ethernetif_p->xmac_ctrl;

#ifdef XMAC_USE_JUMBO
	FXmacSetOptions(xmac_p, FXMAC_JUMBO_ENABLE_OPTION);
#endif

#ifdef LWIP_IGMP
	FXmacSetOptions(xmac_p, FXMAC_MULTICAST_OPTION,0);
#endif

	/* set mac address */
	status = FXmacSetMacAddress(xmac_p, (void*)(netif->hwaddr), 1);
	if (status != FT_SUCCESS)
	{
		FXMAC_LWIP_HW_PRINT_E("In %s:Emac Mac Address set failed...\r\n",__func__);
	}

	FXmacSelectClk(xmac_p);
	FXmacInitInterface(xmac_p);
}

void FXmacInitOnError(ethernetif *ethernetif_p, struct netif *netif)
{
	FXmac *xmac_p;
	u32 status = FT_SUCCESS;
	xmac_p = &ethernetif_p->xmac_ctrl;

	/* set mac address */
	status = FXmacSetMacAddress(xmac_p, (void*)(netif->hwaddr), 1);
	if (status != FT_SUCCESS) 
	{
		FXMAC_LWIP_HW_PRINT_E("In %s:Emac Mac Address set failed...\r\n",__func__);
	}
}



void FXmacRestartTransmitter(void *arg)
{
	u32 reg;
	struct LwipPort *xmac_netif_p;
	ethernetif   *ethernetif_p;

	xmac_netif_p = (struct LwipPort *)(arg);
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);;

	reg = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address,
						FXMAC_NWCTRL_OFFSET);
	reg = reg & (~FXMAC_NWCTRL_TXEN_MASK);
	FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address,
											FXMAC_NWCTRL_OFFSET, reg);

	reg = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address,
							FXMAC_NWCTRL_OFFSET);
	reg = reg | (FXMAC_NWCTRL_TXEN_MASK);
	FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address,
											FXMAC_NWCTRL_OFFSET, reg);
}

void FXmacLinkChange(void *args)
{
	u32 ctrl;
	u32 link,link_status;
	u32 speed;
	u32 speed_bit;
	u32 duplex;
	u32 status = FT_SUCCESS;

	FXmac *xmac_p;
	struct LwipPort *xmac_netif_p;
	ethernetif   *ethernetif_p;

	xmac_netif_p = (struct LwipPort *)(args);
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	xmac_p = &ethernetif_p->xmac_ctrl;

	if(xmac_p->config.interface == FXMAC_PHY_INTERFACE_MODE_SGMII)
	{
		FXMAC_LWIP_HW_PRINT_I("xmac_p->config.base_address is %p \r\n",xmac_p->config.base_address);
		ctrl = FXMAC_READREG32(xmac_p->config.base_address, FXMAC_PCS_AN_LP_OFFSET);
		link = (ctrl & FXMAC_PCS_LINK_PARTNER_NEXT_PAGE_STATUS) >> 15 ;
		FXMAC_LWIP_HW_PRINT_I("link status is 0x%x\r\n", link);

		switch(link)
		{
			case 0:
				link_status = FXMAC_LINKDOWN;
			break;
			case 1:
				link_status = FXMAC_LINKUP;
			break;
			default:
				FXMAC_LWIP_HW_PRINT_E("link status is error 0x%x \r\n",link);
				return;
		}
		
		if (xmac_p->config.auto_neg == 0)
		{
			if(link_status == FXMAC_LINKUP)
			{
				FXMAC_LWIP_HW_PRINT_I("No neg link up (%d/%s)\r\n",xmac_p->config.speed ,xmac_p->config.duplex == 1 ?"FULL":"Half");
				xmac_p->link_status = FXMAC_NEGOTIATING;
			}
			else
			{
				FXMAC_LWIP_HW_PRINT_I("No neg link down \r\n");
				xmac_p->link_status = FXMAC_LINKDOWN;
			}
		}

		/* read sgmii reg to get status */
		ctrl = FXMAC_READREG32(xmac_p->config.base_address, FXMAC_PCS_AN_LP_OFFSET);
		speed_bit =(ctrl&FXMAC_PCS_AN_LP_SPEED)>> FXMAC_PCS_AN_LP_SPEED_OFFSET ;
		duplex =(ctrl&FXMAC_PCS_AN_LP_DUPLEX)>> FXMAC_PCS_AN_LP_DUPLEX_OFFSET ;
		
		if(speed_bit == 2)
		{
			speed = FXMAC_SPEED_1000;
		}
		else if(speed_bit == 1) 
		{
			speed = FXMAC_SPEED_100;
		}
		else
		{
			speed = FXMAC_SPEED_10;
		}

		if(link_status != xmac_p->link_status)
		{
			FXMAC_LWIP_HW_PRINT_I("sgmii link_status has changed \r\n");
		}

		/* add erase NCFGR config */
		if((speed != xmac_p->config.speed) || (duplex != xmac_p->config.duplex) )
		{
			FXMAC_LWIP_HW_PRINT_I("sgmii link_status has changed \r\n");
			FXMAC_LWIP_HW_PRINT_I("new speed is %d, duplex is %d\r\n", speed, duplex);
		}
		
		if(link_status == FXMAC_LINKUP)
		{
			if(link_status != xmac_p->link_status)
			{
				xmac_p->link_status = FXMAC_NEGOTIATING;
				FXMAC_LWIP_HW_PRINT_I("need NEGOTIATING");
			}

		}
		else
		{
			xmac_p->link_status = link_status; 
			FXMAC_LWIP_HW_PRINT_I("change status is 0x%x",link_status);
		}
	}
	
}

/**
 * @name: phy_link_detect
 * @msg:  获取当前link status
 * @note: 
 * @param {FXmac} *instance_p
 * @param {u32} phy_addr
 * @return {*} 1 is link up , 0 is link down
 */
static u32 phy_link_detect(FXmac *instance_p, u32 phy_addr)
{
	u16 status;

	/* Read Phy Status register twice to get the confirmation of the current
	 * link status.
	 */
	
	FXmacPhyRead(instance_p, phy_addr, PHY_STATUS_REG_OFFSET, &status);

	if (status & PHY_STAT_LINK_STATUS)
		return 1;
	return 0;
}

static u32 phy_autoneg_status(FXmac *instance_p, u32 phy_addr)
{
	u16 status;

	/* Read Phy Status register twice to get the confirmation of the current
	 * link status.
	 */
	FXmacPhyRead(instance_p, phy_addr, PHY_STATUS_REG_OFFSET, &status);

	if (status & PHY_STATUS_AUTONEGOTIATE_COMPLETE)
		return 1;
	return 0;
}


enum ethernet_link_status FXmacLwipPortLinkDetect(struct LwipPort *xmac_netif_p)
{
	u32 link_speed, phy_link_status;
	ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	FXmac *instance_p = &ethernetif_p->xmac_ctrl;

	if (instance_p->is_ready != (u32)FT_COMPONENT_IS_READY)
	{
		return ETH_LINK_UNDEFINED;
	}
	
	phy_link_status = phy_link_detect(instance_p, instance_p->phy_address);

	if ((instance_p->link_status == FXMAC_LINKUP) && (!phy_link_status))
		instance_p->link_status = FXMAC_LINKDOWN;

	switch (instance_p->link_status) 
	{
		case FXMAC_LINKUP:
			return ETH_LINK_UP;
		case FXMAC_LINKDOWN:
			instance_p->link_status = FXMAC_NEGOTIATING;
			FXMAC_LWIP_HW_PRINT_D("Ethernet Link down");
			return ETH_LINK_DOWN;
		case FXMAC_NEGOTIATING:
			if (phy_link_status && phy_autoneg_status(instance_p, instance_p->phy_address)) 
			{
				err_t phy_ret;
				phy_ret = FXmacPhyInit(instance_p,instance_p->config.speed,instance_p->config.duplex,instance_p->config.auto_neg);

				if (phy_ret != FT_SUCCESS)
				{
					FXMAC_LWIP_HW_PRINT_E("FXmacPhyInit is error \r\n");
					return ETH_LINK_DOWN;
				}
				FXmacSelectClk(instance_p);
				FXmacInitInterface(instance_p);

				/* Initiate Phy setup to get link speed */
				instance_p->link_status = FXMAC_LINKUP;
				FXMAC_LWIP_HW_PRINT_D("Ethernet Link up");
			}
			return ETH_LINK_DOWN;
		default:
			return ETH_LINK_DOWN;

	}
}

enum ethernet_link_status  FXmacPhyReconnect(struct LwipPort *xmac_netif_p)
{
	FXmac *instance_p;
	ethernetif   *ethernetif_p;
	FASSERT(xmac_netif_p != NULL);
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	
	instance_p = &ethernetif_p->xmac_ctrl;

	if(instance_p->config.interface == FXMAC_PHY_INTERFACE_MODE_SGMII)
	{
		InterruptMask(instance_p->config.queue_irq_num[0]);
		if(instance_p->link_status == FXMAC_NEGOTIATING )
		{
			/* 重新自协商 */
			err_t phy_ret;
			phy_ret = FXmacPhyInit(instance_p,instance_p->config.speed,instance_p->config.duplex,instance_p->config.auto_neg);
			if (phy_ret != FT_SUCCESS)
			{
				FXMAC_LWIP_HW_PRINT_I("FXmacPhyInit is error \r\n");
				InterruptUmask(instance_p->config.queue_irq_num[0]);
				return ETH_LINK_DOWN;
			}
			FXmacSelectClk(instance_p);
			FXmacInitInterface(instance_p);
			instance_p->link_status = FXMAC_LINKUP;
		}

		InterruptUmask(instance_p->config.queue_irq_num[0]);

		switch (instance_p->link_status)
		{
		case FXMAC_LINKDOWN:
			return ETH_LINK_DOWN;
		case FXMAC_LINKUP:
			return ETH_LINK_UP;
		default:
			return ETH_LINK_DOWN;
		}
	}
	else if((instance_p->config.interface == FXMAC_PHY_INTERFACE_MODE_RMII)||(instance_p->config.interface == FXMAC_PHY_INTERFACE_MODE_RGMII ))
	{
		return FXmacLwipPortLinkDetect(xmac_netif_p);
	}
	else
	{
		switch (instance_p->link_status)
		{
		case FXMAC_LINKDOWN:
			return ETH_LINK_DOWN;
		case FXMAC_LINKUP:
			return ETH_LINK_UP;
		default:
			return ETH_LINK_DOWN;
		}
	}
}

void FXmacSetupIsr(struct LwipPort *xmac_netif_p)
{
	ethernetif *ethernetif_p;
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(ethernetif_p->xmac_ctrl.config.queue_irq_num[0],cpu_id);
	/* Setup callbacks */
	FXmacSetHandler(&ethernetif_p->xmac_ctrl, FXMAC_HANDLER_DMASEND, FXmacSendHandler, xmac_netif_p);
    FXmacSetHandler(&ethernetif_p->xmac_ctrl, FXMAC_HANDLER_DMARECV, FXmacRecvHandler, xmac_netif_p);
    FXmacSetHandler(&ethernetif_p->xmac_ctrl, FXMAC_HANDLER_ERROR, FXmacErrorHandler, xmac_netif_p);
	FXmacSetHandler(&ethernetif_p->xmac_ctrl, FXMAC_HANDLER_LINKCHANGE, FXmacLinkChange, xmac_netif_p);
	
    InterruptSetPriority(ethernetif_p->xmac_ctrl.config.queue_irq_num[0], 0);
    InterruptInstall(ethernetif_p->xmac_ctrl.config.queue_irq_num[0], FXmacIntrHandler, &ethernetif_p->xmac_ctrl, "fxmac");
    InterruptUmask(ethernetif_p->xmac_ctrl.config.queue_irq_num[0]);
}

void FXmacHwStart(ethernetif *ethernetif_p)
{
	/* start the temac */
	FXmacStart(&ethernetif_p->xmac_ctrl);
}


void FXmacErrorHandler(void *arg,u8 direction, u32 error_word)
{
	struct LwipPort *xmac_netif_p;
	ethernetif   *ethernetif_p;
	FXmacBdRing *rxring;
	FXmacBdRing *txring;

	xmac_netif_p = (struct LwipPort *)(arg);
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	rxring = &FXMAC_GET_RXRING((ethernetif_p->xmac_ctrl));
	txring = &FXMAC_GET_TXRING((ethernetif_p->xmac_ctrl));
	
	if (error_word != 0)
	{
		switch (direction)
		{
			case FXMAC_RECV:
			if (error_word & FXMAC_RXSR_HRESPNOK_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Receive DMA error\r\n");
				FXmacHandleDmaTxError(xmac_netif_p);
			}
			if (error_word & FXMAC_RXSR_RXOVR_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Receive over run\r\n");
				FXmacRecvHandler(arg);
				SetupRxBds(ethernetif_p, rxring);
			}
			if (error_word & FXMAC_RXSR_BUFFNA_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Receive buffer not available\r\n");
				FXmacRecvHandler(arg);
				SetupRxBds(ethernetif_p, rxring);
			}
			break;
			case FXMAC_SEND:
			if (error_word & FXMAC_TXSR_HRESPNOK_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Transmit DMA error\r\n");
				FXmacHandleDmaTxError(xmac_netif_p);
			}
			if (error_word & FXMAC_TXSR_URUN_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Transmit under run\r\n");
				FXmacHandleTxErrors(xmac_netif_p);
			}
			if (error_word & FXMAC_TXSR_BUFEXH_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Transmit buffer exhausted\r\n");
				FXmacHandleTxErrors(xmac_netif_p);
			}
			if (error_word & FXMAC_TXSR_RXOVR_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Transmit retry excessed limits\r\n");
				FXmacHandleTxErrors(xmac_netif_p);
			}
			if (error_word & FXMAC_TXSR_FRAMERX_MASK)
			{
				FXMAC_LWIP_HW_PRINT_I("Transmit collision\r\n");
				FXmacProcessSentBds(ethernetif_p, txring);
			}
			break;
		}
	}
}


