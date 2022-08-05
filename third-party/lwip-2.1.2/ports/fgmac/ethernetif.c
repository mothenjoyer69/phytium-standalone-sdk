/*
 * Copyright (c) 2001-2004 Swedish Institute of Computer Science.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
 * SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT
 * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
 * OF SUCH DAMAGE.
 *
 * This file is part of the lwIP TCP/IP stack.
 *
 * Author: Adam Dunkels <adam@sics.se>
 *
 */

#include <string.h>
#include "../include/lwip/opt.h"
#include "../include/lwip/mem.h"
#include "../include/lwip/memp.h"
#include "../include/lwip/timeouts.h"
#include "../include/netif/ethernet.h"
#include "../include/lwip/etharp.h"
#include "../include/lwip/debug.h"
#include "ethernetif.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
	#error "Please include sdkconfig.h first"
#endif
#include "parameters.h"
#include "ft_debug.h"

#ifndef CONFIG_USE_SYS_TICK
	#error "Please enable system tick by CONFIG_USE_SYS_TICK first"
#endif
#include "generic_timer.h"
#include "interrupt.h"
#include "cpu_info.h"
#include "fgmac.h"
#include "fgmac_hw.h"
#include "fgmac_phy.h"
#include "ethernetif.h"
#include "lwip_port.h"

#ifdef CONFIG_FGMAC_PHY_AR803X
#include "fgmac_ar803x.h"
#endif

#if LWIP_IPV6
#include "lwip/ethip6.h"
#endif

/**
 * Helper struct to hold private data used to operate your ethernet interface.
 * Keeping the ethernet address of the MAC in this struct is not necessary
 * as it is already kept in the struct netif.
 * But this is only an example, anyway...
 */

#define GMAC_RX_DESCNUM     CONFIG_GMAC_RX_DESCNUM
#define GMAC_TX_DESCNUM     CONFIG_GMAC_TX_DESCNUM
#define GMAC_MTU            1500
static FGmac gmac;
static FGmacConfig gmac_config;
static struct ethernetif  netifctrl;

/* align buf and descriptor by 128 */
static u8 tx_buf[GMAC_TX_DESCNUM * GMAC_MAX_PACKET_SIZE] __aligned(GMAC_DMA_MIN_ALIGN);
static u8 rx_buf[GMAC_RX_DESCNUM * GMAC_MAX_PACKET_SIZE] __aligned(GMAC_DMA_MIN_ALIGN);
static FGmacDmaDesc tx_desc[GMAC_TX_DESCNUM] __aligned(GMAC_DMA_MIN_ALIGN);
static FGmacDmaDesc rx_desc[GMAC_RX_DESCNUM] __aligned(GMAC_DMA_MIN_ALIGN);

static void eth_ctrl_phy_status_checker(void *param)
{
    FASSERT(param != NULL);
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;

    u32 phy_status = FGMAC_READ_REG32(base_addr, FGMAC_MAC_PHY_STATUS);

    if (FGMAC_RGSMIIIS_LNKSTS_UP == (FGMAC_RGSMIIIS_LNKSTS & phy_status))
    {
		FGmacPhyCfgInitialize(instance_p);
		LWIP_DEBUGF(NETIF_DEBUG, ("link is up\r\n"));
	}
    else
    {
		LWIP_DEBUGF(NETIF_DEBUG, ("link is down\r\n"));
    }

    return;
}

static void eth_ctrl_dma_err_checker(void *param)
{
    FASSERT(param != NULL);
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;

    u32 reg_val = FGMAC_READ_REG32(base_addr, FGMAC_DMA_INTR_OFFSET);
    u32 status  = FGMAC_READ_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET);	

    if ((FGMAC_DMA_STATUS_TPS & status) && (FGMAC_DMA_INTR_ENA_TSE & reg_val))
    {
        LWIP_ERROR("Transmit process stopped\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_TU & status) && (FGMAC_DMA_INTR_ENA_TUE & reg_val))
    {
		LWIP_ERROR("Transmit Buffer Unavailable\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_TJT & status) && (FGMAC_DMA_INTR_ENA_THE & reg_val))
    {
		LWIP_ERROR("Transmit Jabber Timeout\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_OVF & status) && (FGMAC_DMA_INTR_ENA_OVE & reg_val))
    {
		LWIP_ERROR("Receive Overflow\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_UNF & status) && (FGMAC_DMA_INTR_ENA_UNE & reg_val))
    {
		LWIP_ERROR("Transmit Underflow\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_RU & status) && (FGMAC_DMA_INTR_ENA_RUE & reg_val))
    {
		LWIP_ERROR("Receive Buffer Unavailable\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_RPS & status) && (FGMAC_DMA_INTR_ENA_RSE & reg_val))
    {
		LWIP_ERROR("Receive Process Stopped\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_RWT & status) && (FGMAC_DMA_INTR_ENA_RWE & reg_val))
    {
		LWIP_ERROR("Receive Watchdog Timeout\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_ETI & status) && (FGMAC_DMA_INTR_ENA_ETE & reg_val))
    {
		LWIP_ERROR("Early Transmit Interrupt\r\n", FALSE, return);
    }

    if ((FGMAC_DMA_STATUS_FBI & status) && (FGMAC_DMA_INTR_ENA_FBE & reg_val))
    {
		LWIP_ERROR("Fatal Bus Error\r\n", FALSE, return);
    }

    return;
}

void eth_ctrl_status_checker(void *param)
{
    FASSERT(param);
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 status = FGMAC_READ_REG32(base_addr, FGMAC_MAC_PHY_STATUS);
    u32 speed_status, duplex_status;
    u32 speed, duplex;

    /* Check the link status */
    if (FGMAC_RGSMIIIS_LNKSTS_UP == (FGMAC_RGSMIIIS_LNKSTS & status))
    {
        speed_status = FGMAC_RGSMIIIS_SPEED & status;
        duplex_status = FGMAC_RGSMIIIS_LNKMODE & status;

        if (FGMAC_RGSMIIIS_SPEED_125MHZ == speed_status)
            speed = FGMAC_PHY_SPEED_1000;
        else if (FGMAC_RGSMIIIS_SPEED_25MHZ == speed_status)
            speed = FGMAC_PHY_SPEED_100;
        else
            speed = FGMAC_PHY_SPEED_10;

        if (FGMAC_RGSMIIIS_LNKMODE_HALF == duplex_status)
            duplex = FGMAC_PHY_MODE_HALFDUPLEX;
        else
            duplex = FGMAC_PHY_MODE_FULLDUPLEX;

		LWIP_DEBUGF(NETIF_DEBUG, ("link is up --- %d/%s\r\n", 
                   speed, (FGMAC_PHY_MODE_FULLDUPLEX == duplex) ? "full" : "half"));
    }
    else
    {
		LWIP_DEBUGF(NETIF_DEBUG, ("link is down--- \r\n"));
    }

}

static void eth_link_trans_done_checker(void *param)
{
    FASSERT(param);
    FGmac *instance_p = (FGmac *)param;

    FGmacResumeDmaSend(instance_p->config.base_addr);

    return;
}

static void eth_ctrl_setup_interrupt(FGmac *instance_p)
{
    FGmacConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 irq_num = config_p->irq_num;
    u32 irq_priority = (0x8 << 4) + 4 * 16;
	u32 cpu_id;

    /* disable gmac & dma interrupts */
    FGmacSetInterruptMask(instance_p, FGMAC_CTRL_INTR, FGMAC_ISR_MASK_ALL_BITS);
    FGmacSetInterruptMask(instance_p, FGMAC_DMA_INTR, FGMAC_DMA_INTR_ENA_ALL_MASK);

    InterruptSetPriority(irq_num, irq_priority);
    InterruptInstall(irq_num, FGmacInterruptHandler, &gmac, "GMAC-IRQ");

	/*  set gmac interrupt to current core */
	GetCpuId(&cpu_id);
	InterruptSetTargetCpus(irq_num,cpu_id);

	/* register intr callback */
    FGmacRegisterEvtHandler(instance_p, FGMAC_PHY_STATUS_EVT, eth_ctrl_phy_status_checker);
    FGmacRegisterEvtHandler(instance_p, FGMAC_DMA_ERR_EVT, eth_ctrl_dma_err_checker);
    FGmacRegisterEvtHandler(instance_p, FGMAC_LINK_STATUS_EVT, eth_ctrl_status_checker);
	FGmacRegisterEvtHandler(instance_p, FGMAC_TX_COMPLETE_EVT, eth_link_trans_done_checker);

    /* enable gmac & dma interrupts */
    FGmacSetInterruptUmask(instance_p, FGMAC_CTRL_INTR, FGMAC_ISR_MASK_RSIM);
    FGmacSetInterruptUmask(instance_p, FGMAC_DMA_INTR, 
                            FGMAC_DMA_INTR_ENA_NIE | FGMAC_DMA_INTR_ENA_RIE | FGMAC_DMA_INTR_ENA_AIE );
	
	/* umask intr */
    InterruptUmask(irq_num);
	
	return;
}

/**
 * @name: eth_ctrl_init
 * @msg: config gmac and initialization
 * @return {*}
 * @param {FGmac} *instance_p
 */
static u32 eth_ctrl_init(FGmac *instance_p, FGmacMacAddr mac_addr, u32 id)
{
	LWIP_ASSERT("instance_p != NULL", (instance_p != NULL));
	u32 ret = FGMAC_SUCCESS;
	const FGmacConfig *def_config_p = NULL;
	u32 reg_val = 0;

	memset(instance_p, 0U, sizeof(FGmac));
	def_config_p = FGmacLookupConfig(id);
	if(NULL == def_config_p)
	LWIP_ERROR("eth_ctrl_init: init cfg failed\n", (NULL != def_config_p), return ERR_IF);

	gmac_config = *def_config_p;

	gmac_config.speed = FGMAC_PHY_SPEED_1000;
    gmac_config.mdc_clk_hz = FGMAC_PHY_MII_ADDR_CR_250_300MHZ;
    gmac_config.en_auto_negtiation = TRUE;
    gmac_config.duplex_mode = FGMAC_PHY_MODE_FULLDUPLEX;

	/* initialize gmac */
	ret = FGmacCfgInitialize(instance_p, &gmac_config);
	LWIP_ERROR("eth_ctrl_init: init gmac failed\n", (FGMAC_SUCCESS == ret), return ERR_IF);

	FGmacSetMacAddr(instance_p->config.base_addr, mac_addr);

	/* initialize phy */
    ret = FGmacPhyCfgInitialize(instance_p);
	LWIP_ERROR("eth_ctrl_init: init phy failed\n", (FGMAC_SUCCESS == ret), return ERR_IF);
	
	/* setup for ar803x */
#ifdef CONFIG_FGMAC_PHY_AR803X
	ret = FGmacAr803xDisableHibernate(instance_p);
	LWIP_ERROR("eth_ctrl_init: setup ar803x failed\n", (FGMAC_SUCCESS == ret), return ERR_IF);
	FFmacAr803xRxClockDelayControl(instance_p,0);
	FFmacAr803xRxClockDelayControl(instance_p,0);
#endif

	/* setup TX/RX DMA buffer */
	ret = FGmacSetupTxDescRing(instance_p, &tx_desc[0], &tx_buf[0],
							   GMAC_MAX_PACKET_SIZE, GMAC_TX_DESCNUM);
	LWIP_ERROR("eth_ctrl_init: init tx dma failed\n", (FGMAC_SUCCESS == ret), return ERR_IF);

	ret = FGmacSetupRxDescRing(instance_p, &rx_desc[0], &rx_buf[0], 
								 GMAC_MAX_PACKET_SIZE, GMAC_RX_DESCNUM);
	LWIP_ERROR("eth_ctrl_init: init rx dma failed\n", (FGMAC_SUCCESS == ret), return ERR_IF);
	
	/* clear rgmii interrupt due to phy reset */
  	reg_val = FGMAC_READ_REG32(instance_p->config.base_addr, FGMAC_MAC_PHY_STATUS);

	/* stop gmac transfer, start before dhcp or ping start */
	ret = FGmacStopTrans(instance_p);

	eth_ctrl_setup_interrupt(instance_p);

	return ret;
}

/**
 * In this function, the hardware should be initialized.
 * Called from ethernetif_init().
 *
 * @param netif the already initialized lwip network interface structure
 *        for this ethernetif
 */
static err_t low_level_init(struct netif *netif)
{
	LWIP_ASSERT("netif != NULL", (netif != NULL));
	u32 ret = FGMAC_SUCCESS;
	FGmac *instance_p = &gmac;
	UserConfig *config_p;

	FGmacMacAddr mac_addr;
	for(u8 i = 0; i<(sizeof(mac_addr)/sizeof(mac_addr[0])); i++)
	{
		mac_addr[i] = netif->hwaddr[i];
	}
	
	config_p = (UserConfig *)netif->state;
    if(config_p == NULL)
    {
        printf("UserConfig is NULL \r\n");
        return ERR_ARG;
    }
	printf("config_p->mac_instance is %d \r\n",config_p->mac_instance);
	ret = eth_ctrl_init(instance_p, mac_addr, (u32)config_p->mac_instance);

	if(ret != FGMAC_SUCCESS)
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("eth bsp init failed \n"));
		return ERR_ARG;
	}

	netif->flags |= NETIF_FLAG_LINK_UP; //set link-status flag

#if LWIP_ARP || LWIP_ETHERNET

	/* set MAC hardware address length */
	netif->hwaddr_len = ETH_HWADDR_LEN;

	uintptr base_addr = instance_p->config.base_addr;
	
	/* set MAC hardware address */
	memset(mac_addr, 0, sizeof(mac_addr));
	FGmacGetMacAddr(base_addr, mac_addr);

	/* maximum transfer unit */
	netif->mtu = GMAC_MTU;

	/* Accept broadcast address and ARP traffic */
	/* don't set NETIF_FLAG_ETHARP if this device is not an ethernet one */
#if LWIP_ARP
  	netif->flags |= NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP | NETIF_FLAG_LINK_UP;
#else
  	netif->flags |= NETIF_FLAG_BROADCAST;
#endif /* LWIP_ARP */

#endif /* LWIP_ARP || LWIP_ETHERNET */

	LWIP_DEBUGF(NETIF_DEBUG, ("init success\n"));
	return ERR_OK;
}

/**
 * This function should do the actual transmission of the packet. The packet is
 * contained in the pbuf that is passed to the function. This pbuf
 * might be chained.
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @param p the MAC packet to send (e.g. IP packet including MAC addresses and type)
 * @return ERR_OK if the packet could be sent
 *         an err_t value if the packet couldn't be sent
 *
 * @note Returning ERR_MEM here if a DMA queue of your MAC is full can lead to
 *       strange results. You might consider waiting for space in the DMA queue
 *       to become available since the stack doesn't retry to send a packet
 *       dropped because of memory failure (except for the TCP timers).
 * 
 * 发送数据的过程，用户在应用层想要通过一个网卡发送数据，那么就要将数据传入LwIP内核中，
 * 经过内核进行传输层封装、IP层封装等。简单来说，就是上层将要发送的数据层层封装，
 * 存储在pbuf数据包中，可能数据很大，需要多个pbuf才能存放得下，
 * 这时pbuf就以链表的形式存在，当发送数据的时候，就要将属于一个数据包的数据全部发送出去。
 * 此处需要注意的是，属于同一个数据包的所有数据都必须放在同一个以太网帧中发送。
 */

static err_t low_level_output(struct netif *netif, struct pbuf *p)
{
	LWIP_ASSERT("netif != NULL", (netif != NULL));
	struct pbuf *q;
	err_t ret = ERR_OK;
	struct ethernetif *eth = netif->state;
	LWIP_ASSERT("eth != NULL", (eth != NULL));
	u8 *buffer;
	volatile FGmacDmaDesc *tx_desc_p;
	FGmac *instance_p = eth->ethctrl;
	LWIP_ASSERT("instance_p != NULL", (instance_p != NULL));
	FGmacRingDescData *tx_ring_p = &instance_p->tx_ring;
	u32 frame_length = 0;
	u32 buffer_offset = 0;
	u32 bytes_left_to_cp = 0;
	u32 payload_offset = 0;
	const u32 max_packet_size = instance_p->config.max_packet_size;

	if ((FT_COMPONENT_IS_READY != instance_p->is_ready) || 
		(NULL == instance_p->tx_desc))
	{
		return ERR_BUF;
	}

	tx_desc_p = &instance_p->tx_desc[tx_ring_p->desc_buf_idx];
	buffer  = (u8 *)(intptr)tx_desc_p->buf_addr;
	LWIP_ASSERT("tx_desc->buf_addr != NULL", (buffer != NULL));

	/* 将以太网帧从pbuf复制到以太网发送缓冲区 */
	for (q = p; NULL != q; q = q->next)
	{
		/* 这个缓冲区是否可用？如果不可用，返回错误 */
		if (FGMAC_DMA_TDES0_OWN & tx_desc_p->status)
		{
			ret = ERR_USE;
			LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: error usage\n"));
			goto error;
		}
	
		/* 获取当前缓冲区中的字节长度 */
		bytes_left_to_cp = q->len;
		payload_offset = 0;

		/* 检查要复制的数据长度是否大于Tx缓冲区大小, 当数据长度大于以太网发送缓冲区的时候，就需要分批次复制 */
		while ((bytes_left_to_cp + buffer_offset) > max_packet_size)
		{
			/* 将数据复制到Tx缓冲区 */
			memcpy((u8 *)((u8 *)buffer + buffer_offset),
					(u8 *)((u8 *)q->payload + payload_offset),
					(max_packet_size - buffer_offset));

			/* 指向下一个描述符 */
			FGMAC_DMA_INC_DESC(tx_ring_p->desc_buf_idx, tx_ring_p->desc_max_num);
			tx_desc_p = &instance_p->tx_desc[tx_ring_p->desc_buf_idx];

			/* 检查下一个描述符的缓冲区是否可用 */
			if (FGMAC_DMA_TDES0_OWN & tx_desc_p->status)
			{
				ret = ERR_USE;
				LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: error usage\n"));
				goto error;
			}

			/* 移到下一个缓冲区 */
			buffer = (u8 *)(intptr)(tx_desc_p->buf_addr);

			/* 更新偏移量相关数据 */
			bytes_left_to_cp = bytes_left_to_cp - (max_packet_size - buffer_offset);
			payload_offset   = payload_offset + (max_packet_size - buffer_offset);
			frame_length 	 = frame_length + (max_packet_size - buffer_offset);
			buffer_offset 	 = 0;
		}

		/* 复制剩余的bytes_left_to_cp个字节 */
		memcpy((u8 *)((u8 *)buffer + buffer_offset), 
				(u8 *)((u8 *)q->payload + payload_offset),
				bytes_left_to_cp);

		buffer_offset = buffer_offset + bytes_left_to_cp;
		frame_length = frame_length + bytes_left_to_cp;
		FGMAC_DMA_INC_DESC(tx_ring_p->desc_buf_idx, tx_ring_p->desc_max_num);
	}

	/* 将数据从以太网发送出去 */
	if (FGMAC_SUCCESS != FGmacSendFrame(instance_p, frame_length))
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: trans frame failed\n"));
		ret = ERR_IF;
	}


error:
	/* 当发送下溢标志置位时，清除它并发出传输轮询请求以恢复传输 */
	FGmacResmuDmaUnderflow(instance_p->config.base_addr);
	if (ERR_OK != ret)
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("output failed: 0x%x\n", ret));
	}
	return ret;
}

static inline u32 get_dma_recv_len(u32 status)
{
    return ((FGMAC_DMA_RDES0_FRAME_LEN_MASK & (status)) >> FGMAC_DMA_RDES0_FRAME_LEN_SHIFT);
}


/**
 * Should allocate a pbuf and transfer the bytes of the incoming
 * packet from the interface into the pbuf.
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @return a pbuf filled with the received packet (including MAC header)
 *         NULL on memory error
 * 
 * 该函数用于从网卡中接收一个数据包，并将数据包封装在pbuf中递交给上层
 */
struct pbuf *low_level_input(struct netif *netif)
{
	LWIP_ASSERT("netif != NULL", (netif != NULL));
	struct pbuf *p = NULL;
	struct pbuf *q = NULL;
	struct ethernetif *eth = netif->state;
	LWIP_ASSERT("eth != NULL", (eth != NULL));
	u32 len = 0;
	u8 *buffer;
	volatile FGmacDmaDesc *rx_desc_p;
	FGmac *instance_p = eth->ethctrl;
	LWIP_ASSERT("instance_p != NULL", (instance_p != NULL));
	FGmacRingDescData *rx_ring_p = &instance_p->rx_ring;
	u32 buffer_offset = 0;
	u32 bytes_left_to_cp = 0;
	u32 payload_offset = 0;
	u32 buffer_idx;
	const u32 max_packet_size = instance_p->config.max_packet_size;

	if ((FT_COMPONENT_IS_READY != instance_p->is_ready) || 
		(NULL == instance_p->rx_desc))
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("low_level_input: eth not ready ,rx_desc is %p\n",instance_p->rx_desc)); 
		return NULL;
	}

	/* 获取以太网数据 */
	if (FGMAC_SUCCESS != FGmacRecvFrame(instance_p))
	{
		return NULL;
	}

	/* 将接收到的数据的大小并放入len变量中 */
	buffer_idx = rx_ring_p->desc_buf_idx;
	len = get_dma_recv_len(instance_p->rx_desc[buffer_idx].status);
	buffer = (u8 *)(intptr)instance_p->rx_desc[buffer_idx].buf_addr;
	LWIP_ASSERT("rx_desc->buf_addr != NULL", (buffer != NULL));
	if (0 < len)
	{
		/* 从LwIP内存池中分配pbuf，存储数据 */
		p = pbuf_alloc(PBUF_RAW, len, PBUF_POOL);
	}

	if (NULL != p)
	{
		rx_desc_p = &instance_p->rx_desc[buffer_idx];
		buffer_offset = 0;

		/* 遍历pbuf链表将所有数据都存储进来 */
		for (q = p; NULL != q; q = q->next)
		{
			bytes_left_to_cp = q->len;
			payload_offset = 0;

			/* 检查当前pbuf中要复制的字节的长度是否大于Rx缓冲区大小，如果大于，需要分几次copy */
			while (max_packet_size < (bytes_left_to_cp + buffer_offset))
			{
				/* 将数据复制到pbuf */
				memcpy((u8 *)((u8 *)q->payload + payload_offset),
						(u8 *)((u8 *)buffer + buffer_offset),
						(max_packet_size - buffer_offset));

				/* 指向下一个描述符 */
				FGMAC_DMA_INC_DESC(buffer_idx, rx_ring_p->desc_max_num);
				if (buffer_idx == rx_ring_p->desc_idx)
				{
					break;
				}

				rx_desc_p = &instance_p->rx_desc[buffer_idx];
				buffer = (u8 *)(intptr)(rx_desc_p->buf_addr);
				LWIP_ASSERT("rx_desc->buf_addr != NULL", (buffer != NULL));

				bytes_left_to_cp = bytes_left_to_cp - (max_packet_size - buffer_offset);
				payload_offset   = payload_offset + (max_packet_size - buffer_offset);
				buffer_offset = 0;
			}

			/* 复制pbuf中的剩余数据 */
			memcpy((u8 *)((u8 *)(q->payload) + payload_offset), 
				  (u8 *)((u8 *)buffer + buffer_offset),
				  bytes_left_to_cp);

			buffer_offset = buffer_offset + bytes_left_to_cp;
		}
	}

	/* 将描述符发布到DMA */
	/* 指向第一个描述符 */
	rx_desc_p = &instance_p->rx_desc[rx_ring_p->desc_buf_idx];

	/* 在Rx描述符中设置对应的标志位 */
	for (buffer_idx = rx_ring_p->desc_buf_idx;
		 buffer_idx != rx_ring_p->desc_idx;
		 FGMAC_DMA_INC_DESC(buffer_idx, rx_ring_p->desc_max_num))
	{
		rx_desc_p->status |= FGMAC_DMA_TDES0_OWN;
		rx_desc_p = &instance_p->rx_desc[buffer_idx];
	}

	rx_ring_p->desc_buf_idx = rx_ring_p->desc_idx; /* Sync index */

	/* 当设置Rx缓冲区不可用时，清除它并恢复接收 */
	FGmacResumeDmaRecv(instance_p->config.base_addr);
	return p;
}

/**
 * This function should be called when a packet is ready to be read
 * from the interface. It uses the function low_level_input() that
 * should handle the actual reception of bytes from the network
 * interface. Then the type of the received packet is determined and
 * the appropriate input function is called.
 *
 * @param netif the lwip network interface structure for this ethernetif
 */
void ethernetif_input(struct netif *netif)
{
	LWIP_ASSERT("netif != NULL", (netif != NULL));
	err_t err;
	struct pbuf *p;

	/* 将接收到的数据包移动到一个新的pbuf中 */
	p = low_level_input(netif);

	if (NULL == p)
		return;

	/* 通过网卡中的input回调函数递交到上层 */
	err = netif->input(p, netif);
	if (ERR_OK != err)
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("ethernetif_input: ip input error\n"));
		pbuf_free(p);
		p = NULL;
	}

	return;
}

#if LWIP_IPV4
static void arp_timer(void *arg)
{
	(void)arg;
	etharp_tmr();
	sys_timeout(ARP_TMR_INTERVAL, arp_timer, NULL);
}
#endif

#if !LWIP_ARP
/**
 * This function has to be completed by user in case of ARP OFF.
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @return ERR_OK if ...
 */
static err_t low_level_output_arp_off(struct netif *netif, struct pbuf *q, const ip4_addr_t *ipaddr)
{  
  	err_t errval;
	errval = ERR_OK;
    
/* USER CODE BEGIN 5 */ 
    
/* USER CODE END 5 */  
    
	return errval;
  
}
#endif /* LWIP_ARP */ 

/**
 * Should be called at the beginning of the program to set up the
 * network interface. It calls the function low_level_init() to do the
 * actual setup of the hardware.
 *
 * This function should be passed as a parameter to netif_add().
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @return ERR_OK if the loopif is initialized
 *         ERR_MEM if private data couldn't be allocated
 *         any other err_t on error
 * 接收网卡的数据，接收完毕后将数据封装在pbuf中通过网卡netif的input接口递交给上层
 */
err_t ethernetif_init(struct netif *netif)
{
	err_t ret;
	LWIP_ASSERT("netif != NULL", (netif != NULL));

	memset(&netifctrl, 0, sizeof(netifctrl));

	LWIP_DEBUGF(NETIF_DEBUG, ("*******start init eth\n"));

#if LWIP_NETIF_HOSTNAME
	/* Initialize interface hostname */
  	netif->hostname = "lwip";
#endif /* LWIP_NETIF_HOSTNAME */
	
	/* We directly use etharp_output() here to save a function call.
	* You can instead declare your own function an call etharp_output()
	* from it if you have to do some checks before sending (e.g. if link
	* is available...) */

#if LWIP_IPV4
#if LWIP_ARP || LWIP_ETHERNET
#if LWIP_ARP
	netif->output = etharp_output;
#else
  	/* The user should write ist own code in low_level_output_arp_off function */
	netif->output = low_level_output_arp_off;
#endif /* LWIP_ARP */
#endif /* LWIP_ARP || LWIP_ETHERNET */
#endif /* LWIP_IPV4 */

#if LWIP_IPV6
	netif->output_ip6 = ethip6_output;
#endif /* LWIP_IPV6 */

  	netif->linkoutput = low_level_output;
  	/* initialize the hardware */
	netifctrl.ethctrl = &gmac;

	ret = low_level_init(netif);
	if(ret != ERR_OK)
	{
		return ret;
	}

	netif->state = &netifctrl; // 通过state将ethernetif结构传递到上层

	netifctrl.ethaddr = (struct eth_addr *) &(netif->hwaddr[0]);

	return ERR_OK;
}

/**
* @brief  Returns the current time in milliseconds
*         when LWIP_TIMERS == 1 and NO_SYS == 1
* @param  None
* @retval Time
*/
u32_t sys_jiffies(void)
{
	return GenericGetTick();
}

/**
 * Sends a single character to the serial device.
 *
 * @param c character to send
 * @param fd serial device handle
 *
 * @note This function will block until the character can be sent.
 */
void sio_send(u8_t c, sio_fd_t fd)
{
	(void)c;
	(void)fd;
}

/**
 * Opens a serial device for communication.
 *
 * @param devnum device number
 * @return handle to serial device if successful, NULL otherwise
 */
sio_fd_t sio_open(u8_t devnum)
{
	sio_fd_t sd;
	(void)devnum;

	sd = 0; // dummy code

  	return sd;
}

/**
 * Reads from the serial device.
 *
 * @param fd serial device handle
 * @param data pointer to data buffer for receiving
 * @param len maximum length (in bytes) of data to receive
 * @return number of bytes actually received - may be 0 if aborted by sio_read_abort
 *
 * @note This function will block until data can be received. The blocking
 * can be cancelled by calling sio_read_abort().
 */
u32_t sio_read(sio_fd_t fd, u8_t *data, u32_t len)
{
	u32_t recved_bytes;
	(void)len;
	(void)data;
	(void)fd;

	recved_bytes = 0; // dummy code

	return recved_bytes;
}

/**
 * Tries to read from the serial device. Same as sio_read but returns
 * immediately if no data is available and never blocks.
 *
 * @param fd serial device handle
 * @param data pointer to data buffer for receiving
 * @param len maximum length (in bytes) of data to receive
 * @return number of bytes actually received
 */
u32_t sio_tryread(sio_fd_t fd, u8_t *data, u32_t len)
{
	u32_t recved_bytes;
	(void)len;
	(void)data;
	(void)fd;

	recved_bytes = 0; // dummy code

	return recved_bytes;
}