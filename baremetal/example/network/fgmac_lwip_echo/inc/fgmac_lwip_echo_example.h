/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-11 08:33:06
 * @LastEditTime: 2021-11-12 11:41:17
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FGMAC_LWIP_ECHO_EXAMPLE_H
#define  EXAMPLE_FGMAC_LWIP_ECHO_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

int FGmacLwipSetup(const char *ip, const char *netmask, const char *gateway, int exit_time);
int FGmacLwipRecv(int exit_time);
int FGmacLwipPing(const char *op_ip, int ping_times);

#ifdef __cplusplus
}
#endif

#endif