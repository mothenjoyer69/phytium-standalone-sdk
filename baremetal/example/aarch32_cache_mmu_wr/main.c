/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 08:06:52
 * @LastEditTime: 2021-07-08 18:19:50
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
    printf("cache & mmu test on qemu!!\r\n");
    CacheTest();
    MMUTest();
    return 0;
}

void AsmStub()
{
    printf("stub\r\n");
}