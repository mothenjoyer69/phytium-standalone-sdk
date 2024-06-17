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
 * FilePath: tcp_client_example.c
 * Created Date: 2024-05-30 19:05:18
 * Last Modified: 2024-06-12 17:35:07
 * Description:  This file is for tcp client example function implementation.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0   liuzhihong  2024/06/06          first release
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
#include "lwip/tcp.h"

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
        
#define TCP_CLIENT_PORT 5001
#define TCP_SERVER_PORT 5001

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

static err_t client_poll_callback(void *arg, struct tcp_pcb *tpcb)
{

    err_t ret = ERR_OK;
    if(tpcb->state == ESTABLISHED)
    {
        if(arg == NULL)
        {
            uint8_t send_buf[] = "This is a data from Tcp client!\n";
            printf("Writing data to Send buffer \n");
            ret = tcp_write(tpcb, send_buf, sizeof(send_buf), 1);
            tcp_arg(tpcb,(void * )tpcb);
        }
        else
        {
            printf("Sending data finish! We need to disconnect from the server now !\n");
            /*  
                client send FIN packet to server 
                ESTABLISHED -> FIN_WAIT_1
            */
            ret = tcp_close(tpcb);
        }
    }
    else if(tpcb->state == CLOSE_WAIT)
    {
        printf("The pcb is not in ESTABLISHED state ! Close it now!\n");
         /*  
            client send FIN packet to server 
            CLOSE_WAIT  -> LAST_ACK
        */
        ret = tcp_close(tpcb);
    }
    return ret;
}

static err_t client_recv_callback(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    err_t ret = ERR_OK;
    if (p != NULL)
    {
        /*update the tcp send windows*/
        tcp_recved(tpcb, p->tot_len);
        printf("We get a data from server\n");
        memset(p->payload, 0, p->tot_len);
        pbuf_free(p);
    }
    else if (err == ERR_OK)
    {
        /*  
            client recived FIN packet from server,including two situations:
            1. FIN_WAIT_2 -> TIME_WAIT 
            2. ESTABLISHED -> CLOSE_WAIT

        */
        printf("The server disconnects from us !\n");
    }
    return ret;
}

static err_t client_connected_callback(void *arg, struct tcp_pcb *pcb, err_t err)
{
    
    printf("Tcp Client Connected To Server Success!\n");
    /*register a timer func the Cycle time is 10*500ms=5s */
    tcp_poll(pcb, client_poll_callback,4);
    /*register a receive func*/
    tcp_recv(pcb, client_recv_callback);

    return ERR_OK;
}

static void client_err_callback(void *arg, err_t err)
{
    switch (err)
    {
    case ERR_ABRT:
        printf("Connect error! Error type is ERR_ABRT\n"); 
        break;
    case ERR_RST:
        printf("Connect error! Error type is ERR_RST\n");
        break;
    case ERR_CLSD:
        printf("Connect error! Error type is ERR_CLSD\n");
        break;
    default:
        FASSERT_MSG(0,"code can not reach here!\n");
        break;
    }
}

void TcpClient(void)
{
    err_t ret;
    struct tcp_pcb *client_pcb;
    ip_addr_t local_ip;
    ip_addr_t remote_ip;
    /* create a tcp_pcb */
    client_pcb = tcp_new();
    IP_ADDR4(&local_ip, 192, 168, 4, 10);
    tcp_bind(client_pcb, &local_ip, TCP_CLIENT_PORT);
    IP_ADDR4(&remote_ip, 192, 168, 4, 50);
    printf("**************** Client Start Connectting ****************\n");
    /*return immediately, call pcb->err if connect failed*/
    ret = tcp_connect(client_pcb, &remote_ip, TCP_SERVER_PORT, client_connected_callback); 
    if (ret != ERR_OK)
    {
        printf("Memory is not enough! Connect Failed!\r\n");
        tcp_close(client_pcb);
        return;
    }
    /*register a Exception Handling Functions*/
    tcp_err(client_pcb, client_err_callback);
}

int TcpClientCreate(void)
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

    TcpClient();

exit:
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d:Tcp client example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d:Tcp client example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

void TcpClientDeinit(void)
{

    for (int i = 0; i < MAC_NUM; i++)
    {
        struct netif *netif_p = NULL;
        netif_p=&board_mac_config[i].netif;
        LwipPortStop(netif_p,board_mac_config[i].dhcp_en); 
    }
}