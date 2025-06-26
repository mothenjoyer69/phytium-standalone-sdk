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
 * FilePath: lwip_http_example.c
 * Created Date: 2024-08-26 14:30:04
 * Last Modified: 2024-08-26 11:00:11
 * Description:  This file is for lwip http example function implementation.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------    ---------------------------------
 *  1.0   huangjin     2024/08/26          first release
 */
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "strto.h"
#include "sdkconfig.h"
#include "ftypes.h"
#include "fassert.h"
#include "fparameters.h"
#include "eth_board.h"
#ifndef SDK_CONFIG_H__
    #error "Please include sdkconfig.h first"
#endif

#include "lwip/inet.h"
#include "lwip/tcp.h"

#define TCP_HTTP_SERVER_PORT 80
#define ETH_NAME_PREFIX 'e'

static const char http_html_hdr[] = "HTTP/1.1 200 OK\r\nContent-type: text/html\r\n\r\n";
static const char http_index_html[] = "<html><head><title>Phytium Http Server!</title></head><body><h1>Welcome to our lwIP HTTP server!</h1><p>This is a small test page, provided by the phytium development board.</body></html>";

#define CONFIG_DEFAULT_INIT(config,driver_config,instance_id,interface_type)           \
		.config.magic_code = LWIP_PORT_CONFIG_MAGIC_CODE,  \
		.config.driver_type = driver_config,		  \
		.config.mac_instance = instance_id,                          \
		.config.mii_interface = interface_type, \
		.config.autonegotiation = 1,                       \
		.config.phy_speed = LWIP_PORT_SPEED_1000M,         \
		.config.phy_duplex = LWIP_PORT_FULL_DUPLEX, \
		.config.capability = LWIP_PORT_MODE_NAIVE, 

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

/* HTTP服务器信息处理回调函数 */
static err_t HttpServerCallback(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err)
{
    char *data = NULL;

    if (p != NULL)
    {       
        /* 更新接收窗口 */
        tcp_recved(pcb, p->tot_len);
        data =  p->payload;

        /* 如果是http请求，返回html信息，否则无响应 */
        if(p->len >=3 && data[0] == 'G'&& data[1] == 'E'&& data[2] == 'T')
        {
            tcp_write(pcb, http_html_hdr, sizeof(http_html_hdr)-1, 0);
            tcp_write(pcb, http_index_html, sizeof(http_index_html)-1, 0);        
        }
        else
        {
            printf("recv data is not http request!\r\n");
        }
        pbuf_free(p);
        tcp_close(pcb);
    }
    else if (err == ERR_OK)
    {
        return tcp_close(pcb);
    }
        return ERR_OK;
}

/* HTTP接收回调函数，客户端建立连接后，本函数被调用 */
static err_t HttpServerAccept(void *arg, struct tcp_pcb *pcb, err_t err)
{
  /* 注册HTTP服务器回调函数 */
  tcp_recv(pcb, HttpServerCallback);
 
  return ERR_OK;
}

/* HTTP服务器初始化配置 */
static void Http_Server_Init(void)
{
    struct tcp_pcb *pcb = NULL;                           

    printf("Http server init.\r\n");

    /* 生成一个新的TCP控制块 */
    pcb = tcp_new();
    if (pcb == NULL)
    {
        printf("Http server init: tcp_new failed.\r\n");
    }                               

    /* 控制块绑定到本地IP和对应端口 */
    tcp_bind(pcb, IP_ADDR_ANY, TCP_HTTP_SERVER_PORT);      

    /* 服务器进入侦听状态 */
    pcb = tcp_listen(pcb);                       

    /* 注册服务器accept回调函数 */
    tcp_accept(pcb, HttpServerAccept);

    printf("Http server open success!\r\n");                                                                 
}

int LwipHttpCreate(void)
{
    FError ret = FT_SUCCESS;
    /* mac init */
    for (int i = 0; i < MAC_NUM; i++)
    {
        struct netif *netif_p = NULL;
        ip_addr_t ipaddr, netmask, gw;
        board_mac_config[i].lwip_mac_config.name[0] = ETH_NAME_PREFIX;
        itoa(board_mac_config[i].lwip_mac_config.mac_instance, &(board_mac_config[i].lwip_mac_config.name[1]), 10);

        /* mac ip addr set: char* -> ip_addr_t */
        SetIP(&ipaddr,&gw,&netmask,i);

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

    /* 开始http测试 */
    Http_Server_Init();

exit:
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: Lwip http example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: Lwip http example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

void LwipHttpDeinit(void)
{
    for (int i = 0; i < MAC_NUM; i++)
    {
        struct netif *netif_p = NULL;
        netif_p = &board_mac_config[i].netif;
        LwipPortStop(netif_p,board_mac_config[i].dhcp_en); 
    }
}