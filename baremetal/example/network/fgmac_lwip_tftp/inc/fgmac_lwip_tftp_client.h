/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 15:03:16
 * @LastEditTime: 2021-11-12 15:58:41
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FGMAC_LWIP_TFTP_CLIENT_H
#define  EXAMPLE_FGMAC_LWIP_TFTP_CLIENT_H

#ifdef __cplusplus
extern "C"
{
#endif

int FGmacTftpClientSetup(const char *ip, const char *srv_ip, const char *netmask, const char *gateway, 
                         const char* mount_point,
                         int exit_time);
int FGmacTftpClientGet(const char *file_name);

#ifdef __cplusplus
}
#endif

#endif