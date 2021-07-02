/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 08:59:15
 * @LastEditTime: 2021-06-29 11:13:18
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_AARCH32_CACHE_H
#define BSP_ARCH_AARCH32_CACHE_H

typedef enum
{
    CACHE_CLEAN      = 0x01,
    CACHE_INVALIDATE = 0x02,
}cache_op;

// void IcacheInvalidate(void *addr, int size);
// void DcacheInvalidate(void *addr, int size);
// void DcacheClean(void *addr, int size);
void IcacheOps(int ops, void *addr, int size);
void DcacheOps(int ops, void *addr, int size);
int GetCpuIcacheStatus(void);
int GetCpuDcacheStatus(void);

#endif