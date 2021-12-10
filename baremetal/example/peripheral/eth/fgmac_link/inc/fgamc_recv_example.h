/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-11 08:33:06
 * @LastEditTime: 2021-11-15 10:01:06
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FGMAC_RECV_EXAMPLE_H
#define  EXAMPLE_FGMAC_RECV_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

int EthLinkRecvSetup(void);
int EthLinkRecvLoop(int exit_time);
void EthLinkDumpInfo(void);

#ifdef __cplusplus
}
#endif

#endif