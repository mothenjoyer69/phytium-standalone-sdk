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
 * FilePath: lwip_echo_example.c
 * Date: 2022-04-11 16:05:49
 * LastEditTime: 2022-04-11 16:05:49
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "parameters.h"
#include "lwip_port.h"
#include "fsleep.h"
#include "lwip/init.h"
#include "lwip_echo_example.h"
#include "ft_debug.h"
#include "shell.h"
#if LWIP_IPV6
#include "lwip/ip.h"
#include "lwip/ip6_addr.h"
#else
#if LWIP_DHCP
#include "lwip/dhcp.h"
#endif
#endif

#define LWIP_TEST_DEBUG_TAG "LWIP_TEST"
#define LWIP_TEST_ERROR(format, ...)   FT_DEBUG_PRINT_E(LWIP_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define LWIP_TEST_INFO(format, ...)    FT_DEBUG_PRINT_I(LWIP_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define LWIP_TEST_DEBUG(format, ...)   FT_DEBUG_PRINT_D(LWIP_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define LWIP_TEST_WARN(format, ...)    FT_DEBUG_PRINT_W(LWIP_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#if !LWIP_IPV6
#if LWIP_DHCP
volatile int dhcp_timoutcnt;
err_t dhcp_start(struct netif *netif);
#endif
#endif

static struct netif server_netif;
struct netif *echo_netif;

int LwipEchoInit(UserConfig *UserConfig)
{
	static int lwip_init_flg = 0;
	/* the mac address of the board. this should be unique per board */
	unsigned char mac_ethernet_address[] =
	{0x98, 0x0e, 0x24, 0x00, 0x11, 0x22};

	echo_netif = &server_netif;

	TimerInit();

#if !LWIP_IPV6
	ip_addr_t ipaddr, netmask, gw;
#if LWIP_DHCP
    ipaddr.addr = 0;
	gw.addr = 0;
	netmask.addr = 0;
#else
	/* initialize IP addresses to be used */
	IP4_ADDR(&ipaddr,  192, 168,   4, 10);
	IP4_ADDR(&netmask, 255, 255, 255,  0);
	IP4_ADDR(&gw,      192, 168,   4,  1);
#endif
#endif


	if(lwip_init_flg == 0)
	{
		lwip_init(); //lwip only init 1 times
		lwip_init_flg++;
	}

#if !LWIP_IPV6
	/* Add network interface to the netif_list, and set it as default */
	if (!lwip_port_add(echo_netif, &ipaddr, &netmask,
						&gw, mac_ethernet_address,
						UserConfig))
	{
		LWIP_TEST_ERROR("Error adding N/W interface\n\r");
		return -2;
	}
	printf("lwip_port_add is over \n\r");
#else
	/* Add network interface to the netif_list, and set it as default */
	if (!lwip_port_add(echo_netif, NULL, NULL, NULL, mac_ethernet_address, UserConfig)) 
	{
		LWIP_TEST_ERROR("Error adding N/W interface\n\r");
		return -2;
	}
	echo_netif->ip6_autoconfig_enabled = 1;

	netif_create_ip6_linklocal_address(echo_netif, 1);
	netif_ip6_addr_set_state(echo_netif, 0, IP6_ADDR_VALID);

	LWIP_TEST_DEBUG("Board IPv6 address %x:%x:%x:%x:%x:%x:%x:%x\n\r",
			IP6_ADDR_BLOCK1(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK2(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK3(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK4(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK5(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK6(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK7(&echo_netif->ip6_addr[0]),
			IP6_ADDR_BLOCK8(&echo_netif->ip6_addr[0]));

#endif

	netif_set_default(echo_netif);

	/* now enable interrupts */
	TimerEnable();
	
	/* specify that the network if is up */
	netif_set_up(echo_netif);
	printf("network setup complete\n");
#if LWIP_DHCP && LWIP_IPV4
	/* Create a new DHCP client for this interface.
	 * Note: you must call dhcp_fine_tmr() and dhcp_coarse_tmr() at
	 * the predefined regular intervals after starting the client.
	 */
	lwip_port_start(echo_netif);
	
	dhcp_start(echo_netif);
	dhcp_timoutcnt = 5000;
	printf("network start dhcp\n");
	while(((echo_netif->ip_addr.addr) == 0) && (dhcp_timoutcnt > 0))
	{
		lwip_port_input(echo_netif);
		fsleep_millisec(2);
		dhcp_timoutcnt--;
	}

	if (dhcp_timoutcnt <= 0) 
	{
		if ((echo_netif->ip_addr.addr) == 0) 
		{
			LWIP_TEST_DEBUG("DHCP Timeout");
			LWIP_TEST_DEBUG("Configuring default IP of 192.168.4.10");
			IP4_ADDR(&(echo_netif->ip_addr),  192, 168,   4, 10);
			IP4_ADDR(&(echo_netif->netmask), 255, 255, 255,  0);
			IP4_ADDR(&(echo_netif->gw),      192, 168,   4,  1);
		}
	}

	ipaddr.addr = echo_netif->ip_addr.addr;
	gw.addr = echo_netif->gw.addr;
	netmask.addr = echo_netif->netmask.addr;

#endif
	return 0;
}

void LwipEchoPing(int ping_times)
{

	int milli_sec = 0;

	milli_sec = ping_times * 1000;
	/* receive and process packets */
	while (0 < milli_sec--) 
	{

		if(shellCtrlc())
		{
			printf("exit \r\n");
			break;
		}

		if((milli_sec %1000) == 0)
		{
			printf("time left %d second \r\n",ping_times -- );
		}
		
		if((milli_sec %200) == 0)
		{
			/* check connection status */
			lwip_port_link_detect(echo_netif);
		}

		fsleep_millisec(1);
		lwip_port_input(echo_netif);
	}
}



int LwipEchoDeinit(void)
{
	lwip_port_deinit(&server_netif);
}
