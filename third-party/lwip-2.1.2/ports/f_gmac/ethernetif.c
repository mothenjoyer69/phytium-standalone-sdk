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
#include "parameters.h"
#ifndef SDK_CONFIG_H__
	#error "Please include sdkconfig.h first"
#endif

#ifndef CONFIG_USE_SYS_TICK
	#error "Please enable system tick by CONFIG_USE_SYS_TICK first"
#endif
#include "generic_timer.h"
#include "gmac.h"
#include "gmac_dma.h"
#include "ft_debug.h"

/* Define those to better describe your network interface. */
#define IFNAME0 's'
#define IFNAME1 't'

/**
 * Helper struct to hold private data used to operate your ethernet interface.
 * Keeping the ethernet address of the MAC in this struct is not necessary
 * as it is already kept in the struct netif.
 * But this is only an example, anyway...
 */
struct ethernetif {
    struct eth_addr *ethaddr;
    GmacCtrl *ethctrl;
};

#define GMAC_RX_DESCNUM     16//1024U
#define GMAC_TX_DESCNUM     16//1024U
static GmacCtrl gctrl; /* huge size ctrl block */
static struct ethernetif netifctrl;
/* align buf and descriptor by 128 */
static u8 txBuf[GMAC_TX_DESCNUM * GMAC_MAX_PACKET_SIZE] __aligned(GMAC_DMA_MIN_ALIGN);
static u8 rxBuf[GMAC_RX_DESCNUM * GMAC_MAX_PACKET_SIZE] __aligned(GMAC_DMA_MIN_ALIGN);
static GmacDmaDesc txDesc[GMAC_TX_DESCNUM] __aligned(GMAC_DMA_MIN_ALIGN);
static GmacDmaDesc rxDesc[GMAC_RX_DESCNUM] __aligned(GMAC_DMA_MIN_ALIGN);

/**
 * @name: eth_ctrl_init
 * @msg: config gmac and initialization
 * @return {*}
 * @param {GmacCtrl} *pctrl
 */
static u32 eth_ctrl_init(GmacCtrl *pctrl)
{
	LWIP_ASSERT("pctrl != NULL", (pctrl != NULL));
	u32 ret = GMAC_SUCCESS;

	memset(pctrl, 0U, sizeof(GmacCtrl));
	ret = GmacCfgInitialize(pctrl, GmacLookupConfig(GMAC_INSTANCE_0));
	LWIP_ERROR("eth_ctrl_init: init cfg failed\n", (GMAC_SUCCESS == ret), return ERR_IF);

	ret = GmacHwInitialize(pctrl);
	LWIP_ERROR("eth_ctrl_init: init hardware failed\n", (GMAC_SUCCESS == ret), return ERR_IF);

	ret |= GmacDmaInitRxDescRing(pctrl, &rxDesc[0], &rxBuf[0], 
								 GMAC_MAX_PACKET_SIZE, GMAC_RX_DESCNUM);
    ret |= GmacDmaInitTxDescRing(pctrl, &txDesc[0], &txBuf[0], 
								 GMAC_MAX_PACKET_SIZE, GMAC_TX_DESCNUM);
	LWIP_ERROR("eth_ctrl_init: init hardware failed\n", (GMAC_SUCCESS == ret), return ERR_IF);

	ret = GmacIntrInit(pctrl);
	LWIP_ERROR("eth_ctrl_init: init gmac intrrupt failed\n", (GMAC_SUCCESS == ret), return ERR_IF);

	return ret;
}

/**
 * In this function, the hardware should be initialized.
 * Called from ethernetif_init().
 *
 * @param netif the already initialized lwip network interface structure
 *        for this ethernetif
 */
static void low_level_init(struct netif *netif)
{
	LWIP_ASSERT("netif != NULL", (netif != NULL));
	u32 ret = GMAC_SUCCESS;
	struct ethernetif *eth = netif->state;
	GmacCtrl *pCtrl = eth->ethctrl;

	LWIP_ASSERT("eth != NULL", (eth != NULL));

	ret = eth_ctrl_init(pCtrl);
	LWIP_ERROR("low_level_init: eth bsp init failed\n", (GMAC_SUCCESS == ret), return);

	netif->flags |= NETIF_FLAG_LINK_UP; //set link-status flag

#if LWIP_ARP || LWIP_ETHERNET

	/* set MAC hardware address length */
	netif->hwaddr_len = ETH_HWADDR_LEN;

	/* set MAC hardware address */
	netif->hwaddr[0] = pCtrl->config.macAddr[0];
	netif->hwaddr[1] = pCtrl->config.macAddr[1];
	netif->hwaddr[2] = pCtrl->config.macAddr[2];
	netif->hwaddr[3] = pCtrl->config.macAddr[3];
	netif->hwaddr[4] = pCtrl->config.macAddr[4];
	netif->hwaddr[5] = pCtrl->config.macAddr[5];

	/* maximum transfer unit */
	netif->mtu = GMAC_MTU;

/* Accept broadcast address and ARP traffic */
/* don't set NETIF_FLAG_ETHARP if this device is not an ethernet one */
#if LWIP_ARP
  	netif->flags |= NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP | NETIF_FLAG_LINK_UP;
#else
  	netif->flags |= NETIF_FLAG_BROADCAST;
#endif /* LWIP_ARP */

	ret = GmacDmaStart(pCtrl);
	LWIP_ERROR("low_level_init: eth start failed\n", (GMAC_SUCCESS == ret), return);

#endif /* LWIP_ARP || LWIP_ETHERNET */

	LWIP_DEBUGF(NETIF_DEBUG, ("init success\n"));
	return;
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
	volatile GmacDmaDesc *pTxDesc;
	GmacCtrl *pCtrl = eth->ethctrl;
	u32 frame_length = 0;
	u32 buffer_offset = 0;
	u32 bytes_left_to_cp = 0;
	u32 payload_offset = 0;

	if ((FT_COMPONENT_IS_READY != pCtrl->isReady) || 
		(NULL == pCtrl->txDesc))
	{
		return ERR_BUF;
	}

	pTxDesc = &pCtrl->txDesc[pCtrl->txRing.descBufIdx];
	buffer  = (u8 *)(intptr)pTxDesc->buf1Addr;
	LWIP_ASSERT("txDesc->buf1Addr != NULL", (buffer != NULL));

	/* 将以太网帧从pbuf复制到以太网发送缓冲区 */
	for (q = p; NULL != q; q = q->next)
	{
		/* 这个缓冲区是否可用？如果不可用，返回错误 */
		if (GMAC_DMA_TDES0_OWN & pTxDesc->status)
		{
			ret = ERR_USE;
			LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: error usage\n"));
			goto error;
		}

		// LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: trans buf...\n"));
		// FtDumpHexByte(q->payload, q->len);		

		/* 获取当前缓冲区中的字节长度 */
		bytes_left_to_cp = q->len;
		payload_offset = 0;

		/* 检查要复制的数据长度是否大于Tx缓冲区大小, 当数据长度大于以太网发送缓冲区的时候，就需要分批次复制 */
		while ((bytes_left_to_cp + buffer_offset) > GMAC_MAX_PACKET_SIZE)
		{
			/* 将数据复制到Tx缓冲区 */
			memcpy((u8 *)((u8 *)buffer + buffer_offset),
					(u8 *)((u8 *)q->payload + payload_offset),
					(GMAC_MAX_PACKET_SIZE - buffer_offset));

			/* 指向下一个描述符 */
			GMAC_DMA_INC_DESC(pCtrl->txRing.descBufIdx, pCtrl->txRing.descMaxNum);
			pTxDesc = &pCtrl->txDesc[pCtrl->txRing.descBufIdx];

			/* 检查下一个描述符的缓冲区是否可用 */
			if (GMAC_DMA_TDES0_OWN & pTxDesc->status)
			{
				ret = ERR_USE;
				LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: error usage\n"));
				goto error;
			}

			/* 移到下一个缓冲区 */
			buffer = (u8 *)(intptr)(pTxDesc->buf1Addr);

			/* 更新偏移量相关数据 */
			bytes_left_to_cp = bytes_left_to_cp - (GMAC_MAX_PACKET_SIZE - buffer_offset);
			payload_offset   = payload_offset + (GMAC_MAX_PACKET_SIZE - buffer_offset);
			frame_length 	 = frame_length + (GMAC_MAX_PACKET_SIZE - buffer_offset);
			buffer_offset 	 = 0;
		}

		/* 复制剩余的bytes_left_to_cp个字节 */
		memcpy((u8 *)((u8 *)buffer + buffer_offset), 
				(u8 *)((u8 *)q->payload + payload_offset),
				bytes_left_to_cp);

		buffer_offset = buffer_offset + bytes_left_to_cp;
		frame_length = frame_length + bytes_left_to_cp;
		GMAC_DMA_INC_DESC(pCtrl->txRing.descBufIdx, pCtrl->txRing.descMaxNum);
	}

	/* 将数据从以太网发送出去 */
	if (GMAC_SUCCESS != GmacDmaTransFrame(pCtrl, frame_length))
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("low_level_output: trans frame failed\n"));
		ret = ERR_IF;
	}

error:
	/* 当发送下溢标志置位时，清除它并发出传输轮询请求以恢复传输 */
	GmacDmaResumeUnderflow(pCtrl);
	if (ERR_OK != ret)
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("output failed: 0x%x\n", ret));
	}
	return ret;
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
	volatile GmacDmaDesc *pRxDesc;
	GmacCtrl *pCtrl = eth->ethctrl;
	u32 buffer_offset = 0;
	u32 bytes_left_to_cp = 0;
	u32 payload_offset = 0;
	u32 buffer_idx;

	if ((FT_COMPONENT_IS_READY != pCtrl->isReady) || 
		(NULL == pCtrl->rxDesc))
	{
		LWIP_DEBUGF(NETIF_DEBUG, ("low_level_input: eth not ready\n")); 
		return NULL;
	}

	/* 获取以太网数据 */
	if (GMAC_SUCCESS != GmacDmaRxFrame(pCtrl))
	{
		return NULL;
	}

	/* 将接收到的数据的大小并放入len变量中 */
	buffer_idx = pCtrl->rxRing.descBufIdx;
	len = GMAC_DMA_GET_RX_LEN(pCtrl->rxDesc[buffer_idx].status);
	buffer = (u8 *)(intptr)pCtrl->rxDesc[buffer_idx].buf1Addr;
	LWIP_ASSERT("rxDesc->buf1Addr != NULL", (buffer != NULL));

	if (0 < len)
	{
		/* 从LwIP内存池中分配pbuf，存储数据 */
		p = pbuf_alloc(PBUF_RAW, len, PBUF_POOL);   
	}

	if (NULL != p)
	{
		pRxDesc = &pCtrl->rxDesc[buffer_idx];
		buffer_offset = 0;

		/* 遍历pbuf链表将所有数据都存储进来 */
		for (q = p; NULL != q; q = q->next)
		{
			bytes_left_to_cp = q->len;
			payload_offset = 0;

			/* 检查当前pbuf中要复制的字节的长度是否大于Rx缓冲区大小，如果大于，需要分几次copy */
			while (GMAC_MAX_PACKET_SIZE < (bytes_left_to_cp + buffer_offset))
			{
				/* 将数据复制到pbuf */
				memcpy((u8 *)((u8 *)q->payload + payload_offset),
						(u8 *)((u8 *)buffer + buffer_offset),
						(GMAC_MAX_PACKET_SIZE - buffer_offset));

				/* 指向下一个描述符 */
				GMAC_DMA_INC_DESC(buffer_idx, pCtrl->rxRing.descMaxNum);
				if (buffer_idx == pCtrl->rxRing.descIdx)
				{
					break;
				}

				pRxDesc = &pCtrl->rxDesc[buffer_idx];
				buffer = (u8 *)(intptr)(pRxDesc->buf1Addr);
				LWIP_ASSERT("rxDesc->buf1Addr != NULL", (buffer != NULL));

				bytes_left_to_cp = bytes_left_to_cp - (GMAC_MAX_PACKET_SIZE - buffer_offset);
				payload_offset   = payload_offset + (GMAC_MAX_PACKET_SIZE - buffer_offset);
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
	pRxDesc = &pCtrl->rxDesc[pCtrl->rxRing.descBufIdx];

	/* 在Rx描述符中设置对应的标志位 */
	for (buffer_idx = pCtrl->rxRing.descBufIdx;
		 buffer_idx != pCtrl->rxRing.descIdx;
		 GMAC_DMA_INC_DESC(buffer_idx, pCtrl->rxRing.descMaxNum))
	{
		pRxDesc->status |= GMAC_DMA_TDES0_OWN;
		pRxDesc = &pCtrl->rxDesc[buffer_idx];
	}

	//LWIP_DEBUGF(NETIF_DEBUG, ("low_level_input: recv buf...\n"));
	//FtDumpHexByte(p->payload, len);

	pCtrl->rxRing.descBufIdx = pCtrl->rxRing.descIdx; /* Sync index */

	/* 当设置Rx缓冲区不可用时，清除它并恢复接收 */
	if (GMAC_SUCCESS != GmacDmaResumeRecv(pCtrl))
		return NULL;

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

	//LWIP_DEBUGF(NETIF_DEBUG, ("ethernetif_input: data input\n"));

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

static void arp_timer(void *arg)
{
	(void)arg;
	etharp_tmr();
	sys_timeout(ARP_TMR_INTERVAL, arp_timer, NULL);
}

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
	LWIP_ASSERT("netif != NULL", (netif != NULL));

	memset(&netifctrl, 0, sizeof(netifctrl));

	LWIP_DEBUGF(NETIF_DEBUG, ("*******start init eth\n"));

#if LWIP_NETIF_HOSTNAME
	/* Initialize interface hostname */
  	netif->hostname = "lwip";
#endif /* LWIP_NETIF_HOSTNAME */

	netif->state = &netifctrl; // 通过state将ethernetif结构传递到上层
  	netif->name[0] = IFNAME0;
  	netif->name[1] = IFNAME1;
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
	netifctrl.ethctrl = &gctrl;
	low_level_init(netif);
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
* @brief  Returns the current time in milliseconds
*         when LWIP_TIMERS == 1 and NO_SYS == 1
* @param  None
* @retval Time
*/
u32_t sys_now(void)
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