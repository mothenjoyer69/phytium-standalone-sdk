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
 * FilePath: ethernetif_dma.c
 * Date: 2022-04-02 16:43:32
 * LastEditTime: 2022-04-19 21:27:57
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include "lwipopts.h"
#include "lwip/stats.h"
#include "lwip/sys.h"
#include "lwip/inet_chksum.h"
#include "ethernetif.h"

#include "ftypes.h"
#include "fxmac.h"
#include "fparameters.h"
#include "lwip_port.h"
#include "finterrupt.h"
#include "fxmac_bd.h"

#include "fcache.h"
#ifdef __aarch64__
#include "faarch64.h"
#else
#include "fcp15.h"
#endif

#include "fdebug.h"


#define FXMAC_DMA_DEBUG_TAG "FXMAC_DMA"
#define FXMAC_DMA_PRINT_E(format, ...) FT_DEBUG_PRINT_E(FXMAC_DMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_DMA_PRINT_I(format, ...) FT_DEBUG_PRINT_I(FXMAC_DMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_DMA_PRINT_D(format, ...) FT_DEBUG_PRINT_D(FXMAC_DMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_DMA_PRINT_W(format, ...) FT_DEBUG_PRINT_W(FXMAC_DMA_DEBUG_TAG, format, ##__VA_ARGS__)

#define FXMAC_LWIP_CONFIG_N_TX_DESC 64
#define FXMAC_LWIP_CONFIG_N_RX_DESC 64

/* Byte alignment of BDs */
#define BD_ALIGNMENT (FXMAC_DMABD_MINIMUM_ALIGNMENT*2)

/* A max of 4 different ethernet interfaces are supported */
static uintptr tx_pbufs_storage[4*FXMAC_LWIP_CONFIG_N_TX_DESC];
static uintptr rx_pbufs_storage[4*FXMAC_LWIP_CONFIG_N_RX_DESC];

static u32 fxmac_intr_num;


#if defined __aarch64__
u8 bd_space[0x200000] __attribute__ ((aligned (0x200000)));
#else
u8 bd_space[0x100000] __attribute__ ((aligned (0x100000)));
#endif


static volatile u32 bd_space_index = 0;
static volatile u32 bd_space_attr_set = 0;

#define FXMAC_BD_TO_INDEX(ringptr, bdptr)				\
	(((uintptr)bdptr - (uintptr)(ringptr)->base_bd_addr) / (ringptr)->separation)

/**
 * @name:  IsTxSpaceAvailable
 * @msg:   获取当前bdring 剩余计数
 * @param {ethernetif} *ethernetif_p
 * @return {*} 返回
 */
u32 IsTxSpaceAvailable(ethernetif *ethernetif_p)
{
	FXmacBdRing *txring;
	u32 freecnt = 0;

	txring = &(FXMAC_GET_TXRING(ethernetif_p->xmac_ctrl));

	/* tx space is available as long as there are valid BD's */
	freecnt = FXMAC_BD_RING_GET_FREE_CNT(txring);
	return freecnt;
}

/**
 * @name: GetBaseIndexTxBuf
 * @msg: 获取当前用于存放lwip queue 结构体的指针地址，深度为FXMAC_LWIP_CONFIG_N_TX_DESC
 * @return {*}
 * @param {ethernetif} *ethernetif_p
 */
static inline u32 GetBaseIndexTxBuf(ethernetif *ethernetif_p)
{
	return ethernetif_p->xmac_ctrl.config.instance_id *FXMAC_LWIP_CONFIG_N_TX_DESC;
}

static inline u32 GetBaseIndexRxBuf(ethernetif *ethernetif_p)
{
	return ethernetif_p->xmac_ctrl.config.instance_id * FXMAC_LWIP_CONFIG_N_RX_DESC;
}

/**
 * @name: FXmacProcessSentBds
 * @msg:   释放发送队列q参数
 * @return {*}
 * @param {ethernetif} *ethernetif_p
 * @param {FXmacBdRing} *txring
 */
void FXmacProcessSentBds(ethernetif *ethernetif_p, FXmacBdRing *txring)
{
	FXmacBd *txbdset;
	FXmacBd *curbdpntr;
	u32 n_bds;
	FError status;
	u32 n_pbufs_freed = 0;
	u32 bdindex;
	struct pbuf *p;
	u32 *temp;
	u32 index;

	index = GetBaseIndexTxBuf(ethernetif_p);

	while (1) 
	{
		/* obtain processed BD's */
		n_bds = FXmacBdRingFromHwTx(txring, FXMAC_LWIP_CONFIG_N_TX_DESC, &txbdset);
		if (n_bds == 0)
		{
			return;
		}
		/* free the processed BD's */
		n_pbufs_freed = n_bds;
		curbdpntr = txbdset;
		while (n_pbufs_freed > 0) 
		{
			bdindex = FXMAC_BD_TO_INDEX(txring, curbdpntr);
			temp = (u32 *)curbdpntr;
			*temp = 0; /* Word 0 */
			temp++;
			if (bdindex == (FXMAC_LWIP_CONFIG_N_TX_DESC - 1)) 
			{
				*temp = 0xC0000000; /* Word 1 ,used/Wrap – marks last descriptor in transmit buffer descriptor list.*/
			} 
			else 
			{
				*temp = 0x80000000; /* Word 1 , Used – must be zero for GEM to read data to the transmit buffer.*/
			}
			DSB();
			p = (struct pbuf *)tx_pbufs_storage[index + bdindex];
			if (p != NULL) 
			{
				pbuf_free(p);
			}
			tx_pbufs_storage[index + bdindex] = 0;
			curbdpntr = FXMAC_BD_RING_NEXT(txring, curbdpntr);
			n_pbufs_freed--;
			DSB();
		}

		status = FXmacBdRingFree(txring, n_bds, txbdset);
		if (status != FT_SUCCESS) 
		{
			FXMAC_DMA_PRINT_I("Failure while freeing in Tx Done ISR\r\n");
		}
	}
	return;
}

void FXmacSendHandler(void *arg)
{
	struct LwipPort *xmac_netif_p;
	ethernetif   *ethernetif_p;
	FXmacBdRing *txringptr;
	u32 regval;

	xmac_netif_p = (struct LwipPort *)(arg);
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	txringptr = &(FXMAC_GET_TXRING(ethernetif_p->xmac_ctrl));
	regval = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_TXSR_OFFSET);
	FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address,FXMAC_TXSR_OFFSET, regval); /* 清除中断状态位来停止中断 */
	
	/* If Transmit done interrupt is asserted, process completed BD's */
	FXmacProcessSentBds(ethernetif_p, txringptr);
}

FError FXmacSgsend(ethernetif *ethernetif_p, struct pbuf *p)
{
	struct pbuf *q;
	u32 n_pbufs;
	FXmacBd *txbdset, *txbd, *last_txbd = NULL;
	FXmacBd *temp_txbd;
	FError status;
	FXmacBdRing *txring;
	u32 bdindex;
	u32 lev;
	u32 index;
	u32 max_fr_size;

	lev = MFCPSR();
	MTCPSR(lev | 0xC0); /* Mask IRQ and FIQ interrupts in cpsr */

	txring = &(FXMAC_GET_TXRING(ethernetif_p->xmac_ctrl));

	index = GetBaseIndexTxBuf (ethernetif_p);

	/* first count the number of pbufs */
	for (q = p, n_pbufs = 0; q != NULL; q = q->next)
		n_pbufs++;

	/* obtain as many BD's */
	status = FXmacBdRingAlloc(txring, n_pbufs, &txbdset);
	if (status != FT_SUCCESS) 
	{
		MTCPSR(lev);
		FXMAC_DMA_PRINT_I("sgsend: Error allocating TxBD\r\n");
		return ERR_GENERAL;
	}

	for(q = p, txbd = txbdset; q != NULL; q = q->next)
	{
		bdindex = FXMAC_BD_TO_INDEX(txring, txbd);
		if (tx_pbufs_storage[index + bdindex] != 0) 
		{
			MTCPSR(lev);
			FXMAC_DMA_PRINT_I("PBUFS not available\r\n");
			return ERR_GENERAL;
		}

		/* Send the data from the pbuf to the interface, one pbuf at a
		   time. The size of the data in each pbuf is kept in the ->len
		   variable. */
		FCacheDCacheFlushRange((uintptr)q->payload, (uintptr)q->len);
		FXMAC_BD_SET_ADDRESS_TX(txbd, (uintptr)q->payload);

#ifdef XMAC_USE_JUMBO
		max_fr_size = FXMAC_MAX_FRAME_SIZE_JUMBO - 18;
#else
		max_fr_size = FXMAC_MAX_FRAME_SIZE - 18;
#endif
		if (q->len > max_fr_size)
			FXMAC_BD_SET_LENGTH(txbd, max_fr_size & 0x3FFF);
		else
			FXMAC_BD_SET_LENGTH(txbd, q->len & 0x3FFF);

		tx_pbufs_storage[index + bdindex] = (uintptr)q;

		pbuf_ref(q);
		last_txbd = txbd;
		FXMAC_BD_CLEAR_LAST(txbd);
		txbd = FXMAC_BD_RING_NEXT(txring, txbd);
	}
	FXMAC_BD_SET_LAST(last_txbd);
	/* For fragmented packets, remember the 1st BD allocated for the 1st
	   packet fragment. The used bit for this BD should be cleared at the end
	   after clearing out used bits for other fragments. For packets without
	   just remember the allocated BD. */
	temp_txbd = txbdset;
	txbd = txbdset;
	txbd = FXMAC_BD_RING_NEXT(txring, txbd);
	q = p->next;
	for(; q != NULL; q = q->next) 
	{
		FXMAC_BD_CLEAR_TX_USED(txbd);
		DSB();
		txbd = FXMAC_BD_RING_NEXT(txring, txbd);
	}
	FXMAC_BD_CLEAR_TX_USED(temp_txbd);
	DSB();

	status = FXmacBdRingToHw(txring, n_pbufs, txbdset);
	if (status != FT_SUCCESS) 
	{
		MTCPSR(lev);
		FXMAC_DMA_PRINT_I("sgsend: Error submitting TxBD\r\n");
		return ERR_GENERAL;
	}
	/* Start transmit */
	FXMAC_WRITEREG32((ethernetif_p->xmac_ctrl).config.base_address,
						FXMAC_NWCTRL_OFFSET,
						(FXMAC_READREG32((ethernetif_p->xmac_ctrl).config.base_address,
						FXMAC_NWCTRL_OFFSET) | FXMAC_NWCTRL_STARTTX_MASK));

	MTCPSR(lev);

	return status;
}

void SetupRxBds(ethernetif *ethernetif_p, FXmacBdRing *rxring)
{
	FXmacBd *rxbd;
	FError status;
	struct pbuf *p;
	u32 freebds;
	u32 bdindex;
	u32 *temp;
	u32 index;

	index = GetBaseIndexRxBuf(ethernetif_p);

	freebds = FXMAC_BD_RING_GET_FREE_CNT(rxring);
	while (freebds > 0) 
	{
		freebds--;

#ifdef XMAC_USE_JUMBO
		p = pbuf_alloc(PBUF_RAW, MAX_FRAME_SIZE_JUMBO, PBUF_POOL);
#else
		p = pbuf_alloc(PBUF_RAW, FXMAC_MAX_FRAME_SIZE, PBUF_POOL);
#endif
		if (!p) 
		{
#if LINK_STATS
			lwip_stats.link.memerr++;
			lwip_stats.link.drop++;
#endif
			FXMAC_DMA_PRINT_I("unable to alloc pbuf in recv_handler\r\n");
			return;
		}
		status = FXmacBdRingAlloc(rxring, 1, &rxbd);
		if (status != FT_SUCCESS) 
		{
			FXMAC_DMA_PRINT_I("SetupRxBds: Error allocating RxBD\r\n");
			pbuf_free(p);
			return;
		}
		status = FXmacBdRingToHw(rxring, 1, rxbd);
		if (status != FT_SUCCESS) 
		{
			FXMAC_DMA_PRINT_I("Error committing RxBD to hardware: ");
			if (status == FXMAC_ERR_SG_LIST) 
			{
				FXMAC_DMA_PRINT_I("XST_DMA_SG_LIST_ERROR: this function was called out of sequence with FXmacBdRingAlloc()\r\n");
			}
			else 
			{
				FXMAC_DMA_PRINT_I("set of BDs was rejected because the first BD did not have its start-of-packet bit set, or the last BD did not have its end-of-packet bit set, or any one of the BD set has 0 as length value\r\n");
			}

			pbuf_free(p);
			FXmacBdRingUnAlloc(rxring, 1, rxbd);
			return;
		}
#ifdef XMAC_USE_JUMBO
			FCacheDCacheInvalidateRange((uintptr)p->payload, (uintptr)MAX_FRAME_SIZE_JUMBO);	
#else
			FCacheDCacheInvalidateRange((uintptr)p->payload, (uintptr)FXMAC_MAX_FRAME_SIZE);
#endif
		bdindex = FXMAC_BD_TO_INDEX(rxring, rxbd);
		temp = (u32 *)rxbd;
		if (bdindex == (FXMAC_LWIP_CONFIG_N_RX_DESC - 1)) 
		{
			*temp = 0x00000002;
		} 
		else 
		{
			*temp = 0;
		}
		temp++;
		*temp = 0;
		DSB();

		FXMAC_BD_SET_ADDRESS_RX(rxbd, (uintptr)p->payload);
		rx_pbufs_storage[index + bdindex] = (uintptr)p;
	}
}

void FXmacRecvHandler(void *arg)
{
	struct pbuf *p;
	FXmacBd *rxbdset, *curbdptr;
	struct LwipPort *xmac_netif_p;
	ethernetif *ethernetif_p;
	FXmacBdRing *rxring;
	volatile u32 bd_processed;
	u32 rx_bytes, k;
	u32 bdindex;
	u32 regval;
	u32 index;
	u32 gigeversion;

	xmac_netif_p = (struct LwipPort *)(arg);
	ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	rxring = &FXMAC_GET_RXRING(ethernetif_p->xmac_ctrl);

	index = GetBaseIndexRxBuf(ethernetif_p);

	/* If Reception done interrupt is asserted, call RX call back function
	 to handle the processed BDs and then raise the according flag.*/
	regval = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_RXSR_OFFSET);
	FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_RXSR_OFFSET, regval);

	while(1) 
	{
		bd_processed = FXmacBdRingFromHwRx(rxring, FXMAC_LWIP_CONFIG_N_RX_DESC, &rxbdset);
		if (bd_processed <= 0) 
		{
			break;
		}

		for (k = 0, curbdptr=rxbdset; k < bd_processed; k++) 
		{

			bdindex = FXMAC_BD_TO_INDEX(rxring, curbdptr);
			p = (struct pbuf *)rx_pbufs_storage[index + bdindex];

			/*
			 * Adjust the buffer size to the actual number of bytes received.
			 */
#ifdef XMAC_USE_JUMBO
			rx_bytes = FXMAC_GET_RX_FRAME_SIZE(&ethernetif_p->xmac_ctrl, curbdptr);
#else
			rx_bytes = FXMAC_BD_GET_LENGTH(curbdptr);
#endif
			pbuf_realloc(p, rx_bytes);

			/* Invalidate RX frame before queuing to handle
			 * L1 cache prefetch conditions on any architecture.
			 */
			FCacheDCacheInvalidateRange((uintptr)p->payload, rx_bytes);

			/* store it in the receive queue,
			 * where it'll be processed by a different handler
			 */
			if (FXmacPqEnqueue(&ethernetif_p->recv_q, (uintptr)p) < 0) 
			{
#if LINK_STATS
				lwip_stats.link.memerr++;
				lwip_stats.link.drop++;
#endif
				pbuf_free(p);
			}
			curbdptr = FXMAC_BD_RING_NEXT( rxring, curbdptr);
		}
		/* free up the BD's */
		FXmacBdRingFree(rxring, bd_processed, rxbdset);
		SetupRxBds(ethernetif_p, rxring);
#if !NO_SYS
		sys_sem_signal(&xmac_netif_p->sem_rx_data_available);
#endif
	}
	
	return;
}

void CleanDmaTxdescs(struct LwipPort *xmac_netif_p)
{
	FXmacBd bdtemplate;
	FXmacBdRing *txringptr;
	ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);

	txringptr = &FXMAC_GET_TXRING((ethernetif_p->xmac_ctrl));
	FXMAC_BD_CLEAR(&bdtemplate);
	FXMAC_BD_SET_STATUS(&bdtemplate, FXMAC_TXBUF_USED_MASK);

	/* Create the TxBD ring */
	FXmacBdRingCreate(txringptr, (uintptr) ethernetif_p->tx_bdspace,
			(uintptr) ethernetif_p->tx_bdspace, BD_ALIGNMENT,
				 FXMAC_LWIP_CONFIG_N_TX_DESC);
	FXmacBdRingClone(txringptr, &bdtemplate, FXMAC_SEND);
}

FError FXmacInitDma(struct LwipPort *xmac_netif_p)
{
	FXmacBd bdtemplate;
	FXmacBdRing *rxringptr, *txringptr;
	FXmacBd *rxbd;
	struct pbuf *p;
	FError status;
	int i;
	u32 bdindex;
	volatile uintptr tempaddress;
	u32 index;
	u32 gigeversion;
	FXmacBd *bdtxterminate;
	FXmacBd *bdrxterminate;
	u32 *temp;

	ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	index = GetBaseIndexRxBuf(ethernetif_p);
	/*
	 * The BDs need to be allocated in uncached memory. Hence the 1 MB
	 * address range allocated for Bd_Space is made uncached
	 * by setting appropriate attributes in the translation table.
	 * The Bd_Space is aligned to 1MB and has a size of 1 MB. This ensures
	 * a reserved uncached area used only for BDs.
	 */
	if (bd_space_attr_set == 0)
	{
		bd_space_attr_set = 1;
	}

	rxringptr = &FXMAC_GET_RXRING(ethernetif_p->xmac_ctrl);
	txringptr = &FXMAC_GET_TXRING(ethernetif_p->xmac_ctrl);
	FXMAC_DMA_PRINT_I( "rxringptr: 0x%08x\r\n", rxringptr);
	FXMAC_DMA_PRINT_I( "txringptr: 0x%08x\r\n", txringptr);

	/* Allocate 64k for Rx and Tx bds each to take care of extreme cases */

	tempaddress = (uintptr)&(bd_space[bd_space_index]);
	ethernetif_p->rx_bdspace = (void *)tempaddress;
	bd_space_index += 0x10000;
	tempaddress = (uintptr)&(bd_space[bd_space_index]);
	ethernetif_p->tx_bdspace = (void *)tempaddress;
	bd_space_index += 0x10000;




	FXMAC_DMA_PRINT_I("rx_bdspace: %p \r\n", ethernetif_p->rx_bdspace);
	FXMAC_DMA_PRINT_I("tx_bdspace: %p \r\n", ethernetif_p->tx_bdspace);

	if (!ethernetif_p->rx_bdspace || !ethernetif_p->tx_bdspace) 
	{
		FXMAC_DMA_PRINT_I("%s@%d: Error: Unable to allocate memory for TX/RX buffer descriptors",
				__FILE__, __LINE__);
		return ERR_IF;
	}

	/* Setup RxBD space. */
	FXMAC_BD_CLEAR(&bdtemplate);
	
	/* Create the RxBD ring */
	status = FXmacBdRingCreate(rxringptr, (uintptr) ethernetif_p->rx_bdspace,
				(uintptr) ethernetif_p->rx_bdspace, BD_ALIGNMENT,
				     FXMAC_LWIP_CONFIG_N_RX_DESC);

	if(status != FT_SUCCESS)
	{
		FXMAC_DMA_PRINT_I("Error setting up RxBD space\r\n");
		return ERR_IF;
	}

	status = FXmacBdRingClone(rxringptr, &bdtemplate, FXMAC_RECV);
	if(status != FT_SUCCESS)
	{
		FXMAC_DMA_PRINT_I("Error initializing RxBD space\r\n");
		return ERR_IF;
	}

	FXMAC_BD_CLEAR(&bdtemplate);
	FXMAC_BD_SET_STATUS(&bdtemplate, FXMAC_TXBUF_USED_MASK);

	/* Create the TxBD ring */
	status = FXmacBdRingCreate(txringptr, (uintptr) ethernetif_p->tx_bdspace,
				(uintptr) ethernetif_p->tx_bdspace, BD_ALIGNMENT,
				     FXMAC_LWIP_CONFIG_N_TX_DESC);

	if (status != FT_SUCCESS) 
	{
		return ERR_IF;
	}

	/* We reuse the bd template, as the same one will work for both rx and tx. */
	status = FXmacBdRingClone(txringptr, &bdtemplate, FXMAC_SEND);
	if (status != FT_SUCCESS) 
	{
		return ERR_IF;
	}

	/*
	 * Allocate RX descriptors, 1 RxBD at a time.
	 */
	for (i = 0; i < FXMAC_LWIP_CONFIG_N_RX_DESC; i++) 
	{
#ifdef XMAC_USE_JUMBO
		p = pbuf_alloc(PBUF_RAW, FXMAC_MAX_FRAME_SIZE_JUMBO, PBUF_POOL);
#else
		p = pbuf_alloc(PBUF_RAW, FXMAC_MAX_FRAME_SIZE, PBUF_POOL);
#endif
		if (!p) 
		{
#if LINK_STATS
			lwip_stats.link.memerr++;
			lwip_stats.link.drop++;
#endif
			FXMAC_DMA_PRINT_I("unable to alloc pbuf in InitDma\r\n");
			return ERR_IF;
		}
		status = FXmacBdRingAlloc(rxringptr, 1, &rxbd);
		if (status != FT_SUCCESS) 
		{
			FXMAC_DMA_PRINT_I("InitDma: Error allocating RxBD\r\n");
			pbuf_free(p);
			return ERR_IF;
		}
		/* Enqueue to HW */
		status = FXmacBdRingToHw(rxringptr, 1, rxbd);
		if (status != FT_SUCCESS) 
		{
			FXMAC_DMA_PRINT_I("Error: committing RxBD to HW\r\n");
			pbuf_free(p);
			FXmacBdRingUnAlloc(rxringptr, 1, rxbd);
			return ERR_IF;
		}

		bdindex = FXMAC_BD_TO_INDEX(rxringptr, rxbd);
		temp = (u32 *)rxbd;
		*temp = 0;
		if (bdindex == (FXMAC_LWIP_CONFIG_N_RX_DESC - 1)) 
		{
			*temp = 0x00000002;
		}
		temp++;
		*temp = 0;
		DSB();

#ifdef XMAC_USE_JUMBO
		FCacheDCacheInvalidateRange((uintptr)p->payload, (uintptr)MAX_FRAME_SIZE_JUMBO);
#else
		FCacheDCacheInvalidateRange((uintptr)p->payload, (uintptr)FXMAC_MAX_FRAME_SIZE);
#endif
		FXMAC_BD_SET_ADDRESS_RX(rxbd, (uintptr)p->payload);

		rx_pbufs_storage[index + bdindex] = (uintptr)p;
	}

	FXmacSetQueuePtr(&(ethernetif_p->xmac_ctrl), ethernetif_p->xmac_ctrl.tx_bd_queue.bdring.base_bd_addr, 0, (u16)FXMAC_SEND);
	FXmacSetQueuePtr(&(ethernetif_p->xmac_ctrl), ethernetif_p->xmac_ctrl.rx_bd_queue.bdring.base_bd_addr, 0, (u16)FXMAC_RECV);

	fxmac_intr_num = ethernetif_p->xmac_ctrl.config.queue_irq_num[0];
	return 0;
}

void FreeTxRxPbufs(ethernetif *ethernetif_p)
{
	u32 index;
	u32 index1;
	struct pbuf *p;

	index1 = GetBaseIndexTxBuf(ethernetif_p);

	for (index = index1; index < (index1 + FXMAC_LWIP_CONFIG_N_TX_DESC); index++)
	{
		if(tx_pbufs_storage[index] != 0)
		{
			p = (struct pbuf *)tx_pbufs_storage[index];
			pbuf_free(p);
			tx_pbufs_storage[index] = 0;
		}
	}

	for (index = index1; index < (index1 + FXMAC_LWIP_CONFIG_N_TX_DESC); index++)
	{
		p = (struct pbuf *)rx_pbufs_storage[index];
		pbuf_free(p);
	}

}

void FreeOnlyTxPbufs(ethernetif *ethernetif_p)
{
	u32 index;
	u32 index1;
	struct pbuf *p;

	index1 = GetBaseIndexTxBuf(ethernetif_p);
	for (index = index1; index < (index1 + FXMAC_LWIP_CONFIG_N_TX_DESC); index++)
	{
		if (tx_pbufs_storage[index] != 0)
		{
			p = (struct pbuf *)tx_pbufs_storage[index];
			pbuf_free(p);
			tx_pbufs_storage[index] = 0;
		}
	}
}

/* reset Tx and Rx DMA pointers */
void ResetDma(struct LwipPort *xmac_netif_p)
{
	u8 txqueuenum;
	u32 gigeversion;
	ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);
	FXmacBdRing *txringptr = &FXMAC_GET_TXRING(ethernetif_p->xmac_ctrl);
	FXmacBdRing *rxringptr = &FXMAC_GET_RXRING(ethernetif_p->xmac_ctrl);

	FXmacBdringPtrReset(txringptr, ethernetif_p->tx_bdspace);
	FXmacBdringPtrReset(rxringptr, ethernetif_p->rx_bdspace);

	FXmacSetQueuePtr(&(ethernetif_p->xmac_ctrl), ethernetif_p->xmac_ctrl.tx_bd_queue.bdring.base_bd_addr, 0, (u16)FXMAC_SEND);
	FXmacSetQueuePtr(&(ethernetif_p->xmac_ctrl), ethernetif_p->xmac_ctrl.rx_bd_queue.bdring.base_bd_addr, 0, (u16)FXMAC_RECV);

}

void XmacDisableIntr(void)
{
	InterruptMask(fxmac_intr_num);
}

void FXmacEnableIntr(void)
{
	InterruptUmask(fxmac_intr_num);
}
