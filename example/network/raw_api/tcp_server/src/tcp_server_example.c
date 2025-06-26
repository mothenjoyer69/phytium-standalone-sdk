/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 * 
 * 
 * FilePath: tcp_server_example.c
 * Created Date: 2024-05-30 19:05:18
 * Last Modified: 2024-06-12 17:36:53
 * Description:  This file is for tcp server example function implementation.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0   liuzhihong  2024/06/05          first release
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

#define TCP_BOARD_SERVER_PORT 5001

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
                .ipaddr=MAC_NUM0_IP,
                .gw="192.168.4.1",
                .netmask="255.255.255.0",
                .mac_address=MAC_NUM0_ADDR,
            },
    #endif
    #if defined(MAC_NUM1) 
            {
                CONFIG_DEFAULT_INIT(lwip_mac_config,MAC_NUM1_LWIP_PORT_TYPE,MAC_NUM1_CONTROLLER,MAC_NUM1_MII_INTERFACE)
                .dhcp_en=0,
                .ipaddr=MAC_NUM1_IP,
                .gw="192.168.4.1",
                .netmask="255.255.255.0",
                .mac_address=MAC_NUM1_ADDR,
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
static err_t tcp_recv_callback(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{    
    /* p is NULL  means we received tcp packet with FIN flag */
    if (p == NULL) 
    {
        printf("Connection closed! Waiting client to connect.\n");
        return tcp_close(tpcb);
    }
    else
    {
        printf("We get data: %s",(char *)p->payload);
        /* update receive buffer */
        tcp_recved(tpcb, p->tot_len);
        /* Returning received data to the client */
        tcp_write(tpcb, p->payload, p->tot_len, 1);     
        memset(p->payload, 0, p->tot_len);
        pbuf_free(p);
    }
    return ERR_OK;
}

static err_t tcp_accept_callback(void *arg, struct tcp_pcb *newpcb, err_t err)
{
    printf("Connection Established!\r\n");
    tcp_recv(newpcb, tcp_recv_callback);
    return ERR_OK;
}

void TcpServerInit(void)
{
    ip_addr_t local_ip;
    struct tcp_pcb *temp_pcb;
    struct tcp_pcb *listen_pcb;
    err_t ret = ERR_OK;
    /* create a tcp_pcb*/
    temp_pcb = tcp_new();
    if (temp_pcb == NULL)
    {
        printf("Unable to create a new tcp_pcb\r\n");
        return ;
    }
    /* bind the local ip and local port */
    IP_ADDR4(&local_ip, MAC_NUM0_IP_ADDR0, MAC_NUM0_IP_ADDR1, MAC_NUM0_IP_ADDR2, MAC_NUM0_IP_ADDR3);
    ret = tcp_bind(temp_pcb, &local_ip, TCP_BOARD_SERVER_PORT);
    if (ret == ERR_USE)
    {
        printf("The port and ip are already binded!\n");
        tcp_close(temp_pcb);
        return;
    }
    /* listening */
    listen_pcb = tcp_listen(temp_pcb);
    /*register a connection-established function*/
    tcp_accept(listen_pcb, tcp_accept_callback);
    printf("Tcp Server Open Success!\r\n");
}

int TcpServerCreate(void)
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

    TcpServerInit();

exit:
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d:Tcp server example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d:Tcp server example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

void TcpServerDeinit(void)
{

    for (int i = 0; i < MAC_NUM; i++)
    {
        struct netif *netif_p = NULL;
        netif_p=&board_mac_config[i].netif;
        LwipPortStop(netif_p,board_mac_config[i].dhcp_en); 
    }
}