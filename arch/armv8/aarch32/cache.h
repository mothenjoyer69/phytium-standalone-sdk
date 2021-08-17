/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 08:59:15
 * @LastEditTime: 2021-08-04 17:22:22
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_AARCH32_CACHE_H
#define BSP_ARCH_AARCH32_CACHE_H

void DcacheEnable(void);
void DcacheDisable(void);
void DcacheInvalidate(void);
void DcacheInvalidateRange(intptr adr, intptr len);
void DcacheFlush(void);
void DcacheFlushRange(intptr adr, intptr len);

void IcacheEnable(void);
void IcacheDisable(void);
void IcacheInvalidate(void);

#endif