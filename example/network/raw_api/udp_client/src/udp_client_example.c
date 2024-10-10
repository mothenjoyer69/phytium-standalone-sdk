/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: udp_client_example.c
 * Created Date: 2024-05-30 19:05:18
 * Last Modified: 2024-06-12 17:37:59
 * Description:  This file is for udp client example function implementation.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0   liuzhihong  2024/06/04          first release
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "sdkconfig.h"
#include "ftypes.h"
#include "fassert.h"
#include "fparameters.h"
#include "eth_board.h"
#ifndef SDK_CONFIG_H__
    #error "Please include sdkconfig.h first"
#endif

#include "lwip_port.h"
#include "lwip/ip4_addr.h"
#include "lwip/init.h"
#include "netif/ethernet.h"
#include "lwip/netif.h"
#include "lwip/tcpip.h"
#include "lwip/inet.h"
#include "lwip/udp.h"

#define ETH_NAME_PREFIX 'e'

#define CONFIG_DEFAULT_INIT(config,driver_config,instance_id,interface_type)           \
		.config.magic_code = LWIP_PORT_CONFIG_MAGIC_CODE,  \
		.config.driver_type = driver_config,		  \
		.config.mac_instance = instance_id,                          \
		.config.mii_interface = interface_type, \
		.config.autonegotiation = 1,                       \
		.config.phy_speed = LWIP_PORT_SPEED_1000M,         \
		.config.phy_duplex = LWIP_PORT_FULL_DUPLEX, \
		.config.capability = LWIP_PORT_MODE_MULTICAST_ADDRESS_FILITER, 

#define UDP_LOCAL_PORT 5001
#define UDP_REMOTE_PORT 5002

typedef struct
{
    UserConfig lwip_mac_config;
    u32 dhcp_en;
    char*  ipaddr;
    char*  netmask; 
    char*  gw;
    unsigned char mac_address[6];
    struct netif netif;
} BoardMacConfig;

static BoardMacConfig board_mac_config[MAC_NUM] = 
{
    #if defined(MAC_NUM0)
            {
                CONFIG_DEFAULT_INIT(lwip_mac_config,MAC_NUM0_LWIP_PORT_TYPE,MAC_NUM0_CONTROLLER,MAC_NUM0_MII_INTERFACE)
                .dhcp_en=0,
                .ipaddr="192.168.4.10",
                .gw="192.168.4.1",
                .netmask="255.255.255.0",
                .mac_address={0x98, 0x0e, 0x24, 0x00, 0x11, 0x0},
            },
    #endif
    #if defined(MAC_NUM1) 
            {
                CONFIG_DEFAULT_INIT(lwip_mac_config,MAC_NUM1_LWIP_PORT_TYPE,MAC_NUM1_CONTROLLER,MAC_NUM1_MII_INTERFACE)
                .dhcp_en=0,
                .ipaddr="192.168.4.11",
                .gw="192.168.4.1",
                .netmask="255.255.255.0",
                .mac_address={0x98, 0x0e, 0x24, 0x00, 0x11, 0x1},
            },
    #endif
};

static void SetIP(ip_addr_t* ipaddr,ip_addr_t* gw,ip_addr_t* netmask,u32 mac_id)
{
    
    if(inet_aton(board_mac_config[mac_id].ipaddr,ipaddr)==0)
        printf("The addr of ipaddr is wrong\r\n");      
    if(inet_aton(board_mac_config[mac_id].gw,gw)==0)
        printf("The addr of gw is wrong\r\n");
    if(inet_aton(board_mac_config[mac_id].netmask,netmask)==0)
        printf("The addr of netmask is wrong\r\n");

}


void UdpClient(struct netif *netif)
{
    struct udp_pcb *client_pcb;
    struct pbuf *q = NULL;

    /* create a udp_pcb */
    client_pcb = udp_new();
    FASSERT(client_pcb != NULL)
    
    /*bind the local port and local ip */
    ip_addr_t ipaddr;
    IP_ADDR4(&ipaddr, 192, 168, 4, 10);
    udp_bind_netif(client_pcb, netif);
    udp_bind(client_pcb, &ipaddr, UDP_LOCAL_PORT);
    IP_ADDR4(&ipaddr, 192, 168, 4, 50);
    udp_connect(client_pcb, &ipaddr, UDP_REMOTE_PORT);

    /*applying for memory resources*/
    const char *reply = "This is a data from Udp client!\n";
    q = pbuf_alloc(PBUF_TRANSPORT, strlen(reply) + 1, PBUF_RAM);
    if (!q)
    {
        printf("Out of PBUF_RAM.\n");
        return;
    }

    memset(q->payload, 0, q->len);
    memcpy(q->payload, reply, strlen(reply));

    /*sending data*/
    printf("We sent a data to Udp Server.\n");
    udp_send(client_pcb, q);
    printf("We have been sent a data to Udp Server.\n");
    /*Releasing resources*/
    udp_remove(client_pcb);
    pbuf_free(q);
}

int UdpClientCreate(void)
{
    FError ret = FT_SUCCESS;
    /* mac init */
    for (int i = 0; i < MAC_NUM; i++)
    {
       
        struct netif *netif_p = NULL;
        ip_addr_t ipaddr,netmask, gw;
        board_mac_config[i].lwip_mac_config.name[0] = ETH_NAME_PREFIX;
        itoa(board_mac_config[i].lwip_mac_config.mac_instance, &(board_mac_config[i].lwip_mac_config.name[1]), 10);

        /* mac ip addr set: char* -> ip_addr_t */
        SetIP(&ipaddr,&gw,&netmask,i);
    /* ******************************************************************* */

        netif_p= &board_mac_config[i].netif;
        /* Add network interface to the netif_list, and set it as default */
        if (!LwipPortAdd(netif_p, &ipaddr, &netmask, &gw, board_mac_config[i].mac_address, (UserConfig *)&board_mac_config[i]))
        {
            printf("Error adding N/W interface %d.\n\r",board_mac_config[i].lwip_mac_config.mac_instance);
            ret = ERR_GENERAL;
            goto exit;
        }
        printf("LwipPortAdd mac_instance %d is over.\n\r",board_mac_config[i].lwip_mac_config.mac_instance);

        netif_set_default(netif_p);

        if (netif_is_link_up(netif_p))
        {
            /* 当netif完全配置好时，必须调用该函数 */
            netif_set_up(netif_p);
            if (board_mac_config[i].dhcp_en == 1)
            {
                LwipPortDhcpSet(netif_p, TRUE);
            }
        }
        else
        {
            /* 当netif链接关闭时，必须调用该函数 */
            netif_set_down(netif_p);
        }
       
    }
    printf("Network setup complete.\n");

    UdpClient(&board_mac_config[MAC_NUM0].netif);

exit:
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d:Udp client example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d:Udp client example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

void UdpClientDeinit(void)
{

    for (int i = 0; i < MAC_NUM; i++)
    {
        struct netif *netif_p = NULL;
        netif_p=&board_mac_config[i].netif;
        LwipPortStop(netif_p,board_mac_config[i].dhcp_en); 
    }
}