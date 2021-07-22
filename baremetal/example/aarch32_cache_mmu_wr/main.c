/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 08:06:52
 * @LastEditTime: 2021-07-16 17:05:29
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>

extern void CacheTest();
extern void MMUTest();
extern void FloatTest();
int main()
{
    printf("cache & mmu test!!\r\n");

    CacheTest();
    FloatTest();
    return 0;
}
