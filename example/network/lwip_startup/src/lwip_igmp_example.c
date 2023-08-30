/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: lwip_igmp_example.c
 * Created Date: 2023-07-21 17:13:57
 * Last Modified: 2023-08-07 17:30:28
 * Description:  This file is for igmp test,which can control the netif to join the corresponding multicast group and receive multicast data.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0  liuzhihong   2023/8/2            first release
 */

#include "lwipopts.h"
#include "lwip/udp.h"
#include "lwip/ip_addr.h"
#include "lwip/inet.h"
#include "lwip/igmp.h"
#if LWIP_IGMP

#define IGMP_MULTICAST_IP_ADDRESS "224.10.10.3"
#define IGMP_MULTICAST_PORT 5001
#define IGMP_MULTICAST_RXPKT_COUNT 100


static ip_addr_t multicast_ip;


void print_app_header(void)
{
	printf("\n\r----- IGMP test application ------\n\r");
	printf("IGMP application listening to Multicast IP %s ",
			IGMP_MULTICAST_IP_ADDRESS);
	printf("on port %d\r\n", IGMP_MULTICAST_PORT);
	printf("On Host: Run $ iperf -c %s -t 2 -u -b 1M -B ",
			IGMP_MULTICAST_IP_ADDRESS);
	printf("<Host IP address>\n\r\n");
}

void udp_multicast_recv(void *arg, struct udp_pcb *tpcb,
		struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
	err_t err;
	static u32_t rxpkts;

	if (tpcb == NULL) {
		printf("igmp_app: NULL pcb\n\r");
		return;
	}

	if (p == NULL) {
		printf("igmp_app: Received NULL pbuf\n\r");
		return;
	}
	rxpkts++;

	if (rxpkts == IGMP_MULTICAST_RXPKT_COUNT) 
	{

		printf("Received %d Multicast packets\n\r", rxpkts);

		/* send the received Multicast packet back to
		 * network to check transmit path
		 */
		err = udp_sendto(tpcb, p, &multicast_ip, IGMP_MULTICAST_PORT);
		if (err != ERR_OK) {
			printf("Failed to send Multicast packet, ");
			printf("err: %d\n\r", err);
			printf("IGMP application test failed\n\r");
		} else {
			printf("Multicast packet sent\n\r");
			printf("IGMP application test passed\n\r");
		}

		/* We are done with RX multicast packet,
		 * so, we should leave this Multicast group */
		err = igmp_leavegroup(IP_ADDR_ANY,
				(ip_addr_t *) (&multicast_ip));
		if (err != ERR_OK) {
			printf("igmp_leavegroup failed with error: %d\n\r",
					err);
		} else
			printf("IGMP application left group : %s\n\r",
					IGMP_MULTICAST_IP_ADDRESS);

	}
	/* Free received packet here */
	pbuf_free(p);
	return;
}

void start_application(void)
{

	print_app_header();

	struct udp_pcb *pcb = NULL;
	err_t err;

	err = inet_aton(IGMP_MULTICAST_IP_ADDRESS, &multicast_ip);
	if (!err) {
		printf("igmp_app: Invalid Server IP address: %d\r\n",
				err);
		return;
	}

	/* IGMP join group for Multicast IP */
	err = igmp_joingroup(IP_ADDR_ANY, (ip_addr_t *)(&multicast_ip));
	if (err != ERR_OK) {
		printf("igmp_app: igmp_joingroup failed with  ");
		printf("error: %d\n\r", err);
		return;
	}
	printf("IGMP application joined group : %s\n\r",
			IGMP_MULTICAST_IP_ADDRESS);

	pcb = udp_new();
	if (pcb == NULL) {
		printf("igmp_app: Error creating PCB. Out of Memory\r\n");
		return;
	}

	/* Bind UDP PCB to a particular Multicast IP and port */
	err = udp_bind(pcb, &multicast_ip, IGMP_MULTICAST_PORT);
	if (err != ERR_OK) {
		printf("igmp_app: Unable to bind to multicast port %d, ",
				IGMP_MULTICAST_PORT);
		printf("err = %d\r\n", err);
		udp_remove(pcb);
		return;
	}

	/* register recv callback for Multicast packets */
	udp_recv(pcb, udp_multicast_recv, NULL);

	return;
}
#endif