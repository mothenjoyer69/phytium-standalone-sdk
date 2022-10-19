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
 * FilePath: ethernetif.c
 * Date: 2022-04-02 16:43:32
 * LastEditTime: 2022-04-19 21:27:57
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <string.h>

#include "lwipopts.h"
#include "lwip/opt.h"
#include "lwip/def.h"
#include "lwip/mem.h"
#include "lwip/pbuf.h"
#include "lwip/sys.h"
#include "lwip/stats.h"
#include "lwip/igmp.h"
#include "netif/etharp.h"
#include "ethernetif.h"
#include "lwip_port.h"
#include "ethernetif_queue.h"
#include "fxmac.h"
#include "ft_debug.h"


#define FXMAC_LWIP_NET_DEBUG_TAG "FXMAC_LWIP_NET"
#define FXMAC_LWIP_NET_PRINT_E(format, ...) FT_DEBUG_PRINT_E(FXMAC_LWIP_NET_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_LWIP_NET_PRINT_I(format, ...) FT_DEBUG_PRINT_I(FXMAC_LWIP_NET_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_LWIP_NET_PRINT_D(format, ...) FT_DEBUG_PRINT_D(FXMAC_LWIP_NET_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_LWIP_NET_PRINT_W(format, ...) FT_DEBUG_PRINT_W(FXMAC_LWIP_NET_DEBUG_TAG, format, ##__VA_ARGS__)

extern void FXmacInitOnError(ethernetif *ethernetif_p, struct netif *netif);

#if LWIP_IPV6
#include "lwip/ethip6.h"
#endif

/* Define those to better describe your network interface. */
#define IFNAME0 'f'
#define IFNAME1 't'

FXmacConfig mac_config;
struct netif *NetIf;

/*
 * this function is always called with interrupts off
 * this function also assumes that there are available BD's
 */
static err_t unbuffered_low_level_output(ethernetif *ethernetif_p, struct pbuf *p)
{
    FError status = 0;

#if ETH_PAD_SIZE
    pbuf_header(p, -ETH_PAD_SIZE); /* drop the padding word */
#endif
    status = FXmacSgsend(ethernetif_p, p);
    if (status != FT_SUCCESS)
    {
#if LINK_STATS
        lwip_stats.link.drop++;
#endif
    }

#if ETH_PAD_SIZE
    pbuf_header(p, ETH_PAD_SIZE); /* reclaim the padding word */
#endif

#if LINK_STATS
    lwip_stats.link.xmit++;
#endif /* LINK_STATS */

    return ERR_OK;
}

/*
 * low_level_output():
 *
 * Should do the actual transmission of the packet. The packet is
 * contained in the pbuf that is passed to the function. This pbuf
 * might be chained.
 *
 */
static err_t low_level_output(struct netif *netif, struct pbuf *p)
{
    SYS_ARCH_DECL_PROTECT(lev);
    err_t err;
    u32 freecnt;
    FXmacBdRing *txring;

    struct LwipPort *xmac_netif_p = (struct LwipPort *)(netif->state);
    ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);

    SYS_ARCH_PROTECT(lev);

    /* check if space is available to send */
    freecnt = IsTxSpaceAvailable(ethernetif_p);
    
    if (freecnt <= 5)
    {
        txring = &(FXMAC_GET_TXRING(ethernetif_p->xmac_ctrl));
        FXmacProcessSentBds(ethernetif_p, txring);
    }

    if (IsTxSpaceAvailable(ethernetif_p))
    {
        unbuffered_low_level_output(ethernetif_p, p);
        err = ERR_OK;
    }
    else
    {
#if LINK_STATS
        lwip_stats.link.drop++;
#endif
        FXMAC_LWIP_NET_PRINT_E("pack dropped, no space\r\n");
        err = ERR_MEM;
    }

    SYS_ARCH_UNPROTECT(lev);
    return err;
}

/*
 * low_level_input():
 *
 * Should allocate a pbuf and transfer the bytes of the incoming
 * packet from the interface into the pbuf.
 *
 */
static struct pbuf *low_level_input(struct netif *netif)
{
    struct LwipPort *xmac_netif_p = (struct LwipPort *)(netif->state);
    ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);
    struct pbuf *p;
    
    /* see if there is data to process */
    if (FXmacPqQlength(&ethernetif_p->recv_q) == 0)
        return NULL;
    /* return one packet from receive q */
    p = (struct pbuf *)FXmacPqDequeue(&ethernetif_p->recv_q);

    return p;
}

/*
 * ethernetif_input():
 *
 * This function should be called when a packet is ready to be read
 * from the interface. It uses the function low_level_input() that
 * should handle the actual reception of bytes from the network
 * interface.
 *
 * Returns the number of packets read (max 1 packet on success,
 * 0 if there are no packets)
 *
 */

void ethernetif_input(struct netif *netif)
{
    struct eth_hdr *ethhdr;
    struct pbuf *p;
    SYS_ARCH_DECL_PROTECT(lev);
    
    /* move received packet into a new pbuf */
    SYS_ARCH_PROTECT(lev);
    p = low_level_input(netif);
    SYS_ARCH_UNPROTECT(lev);

    /* no packet could be read, silently ignore this */
    if (p == NULL)
    {
        return;
    }

    /* points to packet payload, which starts with an Ethernet header */
    ethhdr = p->payload;

#if LINK_STATS
    lwip_stats.link.recv++;
#endif /* LINK_STATS */

    switch (htons(ethhdr->type))
    {
    /* IP or ARP packet? */
    case ETHTYPE_IP:
    case ETHTYPE_ARP:
#if LWIP_IPV6
    /*IPv6 Packet?*/
    case ETHTYPE_IPV6:
#endif
#if PPPOE_SUPPORT
        /* PPPoE packet? */
    case ETHTYPE_PPPOEDISC:
    case ETHTYPE_PPPOE:
#endif /* PPPOE_SUPPORT */
        /* full packet send to tcpip_thread to process */
        if (netif->input(p, netif) != ERR_OK)
        {
            LWIP_DEBUGF(NETIF_DEBUG, ("ethernetif_input: IP input error\r\n"));
            pbuf_free(p);
            p = NULL;
        }
        break;

    default:
        pbuf_free(p);
        p = NULL;
        break;
    }
    

    return;
}

static err_t low_level_init(struct netif *netif)
{
    struct LwipPort *xmac_netif_p;
    ethernetif *ethernetif_p;
    FXmac * instance_p = NULL;
    u32 dmacrreg;
    s32_t status = FT_SUCCESS;
    NetIf = netif;
    err_t phy_ret;
    UserConfig *config_p;

    ethernetif_p = mem_malloc(sizeof *ethernetif_p);
    if (ethernetif_p == NULL)
    {
        LWIP_DEBUGF(NETIF_DEBUG, ("ethernetif_p: out of memory\r\n"));
        return ERR_MEM;
    }

    xmac_netif_p = mem_malloc(sizeof *xmac_netif_p);
    if (xmac_netif_p == NULL)
    {
        LWIP_DEBUGF(NETIF_DEBUG, ("xmac_netif_p: out of memory\r\n"));
        mem_free(ethernetif_p);
        return ERR_MEM;
    }

    xmac_netif_p->state = (void *)ethernetif_p;
    FXmacQueueInit(&ethernetif_p->recv_q);
    FXmacQueueInit(&ethernetif_p->send_q);
    
    /* maximum transfer unit */
#ifdef XMAC_USE_JUMBO
    netif->mtu = FXMAC_MTU_JUMBO - FXMAC_HDR_SIZE;
#else
    netif->mtu = FXMAC_MTU - FXMAC_HDR_SIZE;
#endif

    netif->flags = NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP |
                   NETIF_FLAG_LINK_UP;

    /* obtain config of this emac */
    FXMAC_LWIP_NET_PRINT_I("netif->state is %p \r\n ",netif->state);
    instance_p = &ethernetif_p->xmac_ctrl;
    
    config_p = (UserConfig *)netif->state;
    if(config_p == NULL)
    {
        FXMAC_LWIP_NET_PRINT_E("UserConfig is NULL");
        return ERR_ARG;
    }

    mac_config = *(FXmacConfig *)FXmacLookupConfig(config_p->mac_instance);

    switch (config_p->mii_interface)
    {
        case LWIP_PORT_INTERFACE_RGMII:
            mac_config.interface = FXMAC_PHY_INTERFACE_MODE_RGMII;
            break;
        case LWIP_PORT_INTERFACE_SGMII:
            mac_config.interface = FXMAC_PHY_INTERFACE_MODE_SGMII;
            break;
        default:
            mac_config.interface = FXMAC_PHY_INTERFACE_MODE_RGMII;
            break;
    }

    mac_config.auto_neg = config_p->autonegotiation; /* 1 is autonegotiation ,0 is manually set */
    mac_config.speed = config_p->phy_speed;  /* FXMAC_PHY_SPEED_XXX */
    mac_config.duplex = config_p->phy_duplex; /* FXMAC_PHY_XXX_DUPLEX */

    status = FXmacCfgInitialize(instance_p, &mac_config);
    if (status != FT_SUCCESS)
    {
        FXMAC_LWIP_NET_PRINT_E("In %s:EmacPs Configuration Failed....\r\n", __func__);
        return ERR_ARG;
    }

    /* initialize the mac */
    FXmacInit(ethernetif_p, netif); 

#if defined(LWIP_IPV6)
    /* enable copy all frames */
    FXmacSetOptions(instance_p, FXMAC_PROMISC_OPTION, 0);
#endif

    /* initialize phy */
    phy_ret = FXmacPhyInit(instance_p,instance_p->config.speed,instance_p->config.duplex,instance_p->config.auto_neg);

    if (phy_ret != FT_SUCCESS)
    {
        FXMAC_LWIP_NET_PRINT_W("FXmacPhyInit is error \r\n");
    }

    FXmacSelectClk(instance_p);
	FXmacInitInterface(instance_p);

    /* initialize dma */
    dmacrreg = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_DMACR_OFFSET);
    dmacrreg = dmacrreg | FXMAC_DMACR_INCR16_AHB_AXI_BURST; /* Attempt to use bursts of up to 16. */
    FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_DMACR_OFFSET, dmacrreg);

    FXmacSetupIsr(xmac_netif_p);
    FXmacInitDma(xmac_netif_p);
    FXmacHwStart(ethernetif_p);

    /* replace the state in netif (currently the emac baseaddress)
     * with the mac instance pointer.
     */
    netif->state = (void *)xmac_netif_p;
    FXMAC_LWIP_NET_PRINT_I("ready to leave netif \r\n");
    return ERR_OK;
}

void FXmacHandleDmaTxError(struct LwipPort *xmac_netif_p)
{
    ethernetif *ethernetif_p;
    s32_t status = FT_SUCCESS;
    u32 dmacrreg;

    SYS_ARCH_DECL_PROTECT(lev);
    SYS_ARCH_PROTECT(lev);

    ethernetif_p = (ethernetif *)(xmac_netif_p->state);
    FreeTxRxPbufs(ethernetif_p);
    status = FXmacCfgInitialize(&ethernetif_p->xmac_ctrl, &ethernetif_p->xmac_ctrl.config);

    if (status != FT_SUCCESS)
    {
        FXMAC_LWIP_NET_PRINT_E("In %s:EmacPs Configuration Failed....\r\n", __func__);
    }

    /* initialize the mac */
    FXmacInitOnError(ethernetif_p, NetIf);
    dmacrreg = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_DMACR_OFFSET);
    dmacrreg = dmacrreg | (FXMAC_DMACR_ORCE_DISCARD_ON_ERR_MASK); /* force_discard_on_err */
    FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_DMACR_OFFSET, dmacrreg);
    FXmacSetupIsr(xmac_netif_p);
    FXmacInitDma(xmac_netif_p);
    FXmacHwStart(ethernetif_p);

    SYS_ARCH_UNPROTECT(lev);
}

void FXmacHandleTxErrors(struct LwipPort *xmac_netif_p)
{
    ethernetif *ethernetif_p;
    u32 netctrlreg;

    SYS_ARCH_DECL_PROTECT(lev);
    SYS_ARCH_PROTECT(lev);
    ethernetif_p = (ethernetif *)(xmac_netif_p->state);
    netctrlreg = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address,
                                 FXMAC_NWCTRL_OFFSET);
    netctrlreg = netctrlreg & (~FXMAC_NWCTRL_TXEN_MASK);
    FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address,
                     FXMAC_NWCTRL_OFFSET, netctrlreg);
    FreeOnlyTxPbufs(ethernetif_p);

    CleanDmaTxdescs(xmac_netif_p);
    netctrlreg = FXMAC_READREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_NWCTRL_OFFSET);
    netctrlreg = netctrlreg | (FXMAC_NWCTRL_TXEN_MASK);
    FXMAC_WRITEREG32(ethernetif_p->xmac_ctrl.config.base_address, FXMAC_NWCTRL_OFFSET, netctrlreg);
    SYS_ARCH_UNPROTECT(lev);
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
    
    
	return errval;
  
}
#endif /* LWIP_ARP */ 

/*
 * ethernetif_init():
 *
 * Should be called at the beginning of the program to set up the
 * network interface. It calls the function low_level_init() to do the
 * actual setup of the hardware.
 *
 */

err_t ethernetif_init(struct netif *netif)
{
    err_t ret;
    LWIP_DEBUGF(NETIF_DEBUG, ("*******start init eth\n"));

    netif->name[0] = IFNAME0;
    netif->name[1] = IFNAME1;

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

    netif->linkoutput = low_level_output;
#if LWIP_IPV6
    netif->output_ip6 = ethip6_output;
#endif

    ret = low_level_init(netif);
    if(ret != ERR_OK)
    {
        FXMAC_LWIP_NET_PRINT_E("low_level_init is error");
        return ERR_ARG;
    }

    return ERR_OK;
}


void ethernetif_deinit(struct netif *netif)
{
    struct LwipPort *xmac_netif_p = (struct LwipPort *)(netif->state);
    if(xmac_netif_p == NULL)
    {
        FXMAC_LWIP_NET_PRINT_E("%s,xmac_netif_p is NULL\n", __FUNCTION__);
        return;
    }

    ethernetif *ethernetif_p = (ethernetif *)(xmac_netif_p->state);

    if(ethernetif_p)
    {
        mem_free(ethernetif_p);
    }

    mem_free(xmac_netif_p);
}
