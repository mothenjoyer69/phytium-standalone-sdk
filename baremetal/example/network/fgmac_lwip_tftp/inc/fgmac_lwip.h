/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 15:05:05
 * @LastEditTime: 2021-11-12 16:38:47
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FGMAC_LWIP_H
#define  EXAMPLE_FGMAC_LWIP_H

#ifdef __cplusplus
extern "C"
{
#endif

int FGmacLwipSetup(const char *ip, const char *netmask, const char *gateway, int exit_time);
void FGmacLwipNetifEnable(void);
void FGmacLwipNetifDisable(void);
void FGmacLwipWaitPoll(int exit_time);

#ifdef __cplusplus
}
#endif

#endif