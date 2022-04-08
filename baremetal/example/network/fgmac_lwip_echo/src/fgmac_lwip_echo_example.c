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
 * FilePath: fgmac_lwip_echo_example.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:37:51
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "ft_debug.h"
#include "ft_assert.h"

#include "generic_timer.h"
#include "fsleep.h"

/* lwip network protocol */
#include "lwip/ip4_addr.h"
#include "lwip/init.h"
#include "lwip/timeouts.h"
#include "lwip/init.h"
#include "netif/ethernet.h"
#include "ethernetif.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"

#include "fgmac_lwip_echo_example.h"
#include "ping.h"

#define FGMAC_DEBUG_TAG "FGMAC-LWIP"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

#define SYS_TICKRATE_HZ 100
#define SYS_TICKINTR_PRIORITY  ((0x8 << 4) + 3 * 16)

static void FGmacLwipWaitPoll(int exit_time);
static void FGmacLwipNetifEnable();
static void FGmacLwipNetifDisable();

static struct netif  net_if;
static ip4_addr_t ip_addr;
static ip4_addr_t netmask_addr;
static ip4_addr_t gateway_addr;
static boolean setup_done = FALSE;
int FGmacLwipSetup(const char *ip, const char *netmask, const char *gateway, int exit_time)
{
    FASSERT(ip && netmask && gateway);

    memset(&ip_addr, 0 ,sizeof(ip_addr));
    memset(&netmask_addr, 0 ,sizeof(netmask_addr));
    memset(&gateway_addr, 0 ,sizeof(gateway_addr));
    if ((0 == ipaddr_aton(ip, &ip_addr)) || (0 == ipaddr_aton(netmask, &netmask_addr)) ||
        (0 == ipaddr_aton(gateway, &gateway_addr)))
    {
        FGMAC_ERROR("invalid input ip address !!!");
        return -1;
    }

    if (TRUE == setup_done)
    {
        FGMAC_ERROR("lwip netif has been added !!!");
        return -2;
    }

    /* 初始化system tick */
    GenericTimerSetupSystick(SYS_TICKRATE_HZ, NULL, SYS_TICKINTR_PRIORITY);  

    /* 初始化lwip网络协议栈 */
    lwip_init();  

    /* 在没有RTOS的情况下添加网络接口 (IPv4/IPv6)  */
    memset(&net_if, 0, sizeof(net_if));
    netif_add(&net_if, &ip_addr, &netmask_addr, &gateway_addr, NULL, ethernetif_init, ethernet_input); 

    /* 注册默认网络接口 */
    netif_set_default(&net_if);

    /* 使能网络接口 */
    FGmacLwipNetifEnable();

    /* 设置初始化完成标志，防止重复初始化 */
    setup_done = TRUE;

    /* 运行协议栈一段时间 */
    FGmacLwipWaitPoll(exit_time);

    /* 去使能网络接口 */
    FGmacLwipNetifDisable();

    return 0;
}

static void FGmacLwipNetifEnable()
{
    if (netif_is_link_up(&net_if))
    {
        /* 当netif完全配置好时，必须调用该函数 */
        FGMAC_INFO("link is up...");
        netif_set_up(&net_if);
        FGMAC_INFO("link is finish...");
    }
    else
    {
        /* 当netif链接关闭时，必须调用该函数 */
        FGMAC_WARN("link is down..");
        netif_set_down(&net_if);
    }     
}

static void FGmacLwipNetifDisable()
{
    /* 当netif链接关闭时，必须调用该函数 */
    FGMAC_WARN("link is down..");
    netif_set_down(&net_if);
}

static void FGmacLwipWaitPoll(int exit_time)
{
    printf("enter lwip poll...\r\n");
    while (0 < exit_time--)
    {
        /* 调用网卡接收函数 */
        ethernetif_input(&net_if);

        /* 处理LwIP中定时事件 */
        sys_check_timeouts();

        /* 睡眠100us */
        fsleep_microsec(100);
        if ((exit_time % 1000) == 0)
        {
            printf(".\r\n");
        }
    }
}

int FGmacLwipRecv(int exit_time)
{
    if (FALSE == setup_done)
    {
        FGMAC_ERROR("please setup lwip first !!!");
        return -2;
    }

    /* 使能网络接口 */
    FGmacLwipNetifEnable();

    /* 轮询等待接收数据 */
    FGmacLwipWaitPoll(exit_time);

    /* 去使能网络接口 */
    FGmacLwipNetifDisable();

    return 0;
}

static ip4_addr_t opposite_addr;
static boolean ping_ready = FALSE;
int FGmacLwipPing(const char *op_ip, int ping_times)
{
    int loop;

    if (FALSE == setup_done)
    {
        FGMAC_ERROR("please setup lwip first !!!");
        return -2;
    }

    memset(&opposite_addr, 0, sizeof(opposite_addr));
    if (0 == ipaddr_aton(op_ip, &opposite_addr))
    {
        FGMAC_ERROR("invalid input ip address !!!");
        return -1;
    }

    /* 使能网络接口 */
    FGmacLwipNetifEnable();

    /* 发送ping包 */
    printf("start ping %s...\r\n", op_ip);

    if (FALSE == ping_ready)
    {
        ping_init(&opposite_addr);
        ping_ready = TRUE;
    }

    for (loop = 0; loop < ping_times; loop++)
    {
        ping_send_now();

        /* 轮询等待接收数据 */
        FGmacLwipWaitPoll(5000); /* wait 50 ms for ping receive */
    }

    /* 去初始化 */
    ping_deinit();

    /* 去使能网络接口 */
    FGmacLwipNetifDisable();

    return 0;
}