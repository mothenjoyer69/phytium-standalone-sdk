/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-01 16:49:09
 * @LastEditTime: 2021-07-02 09:42:27
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "generic_timer.h"

extern void ArchTimerTest();
int main()
{
    printf("timer test\r\n");
    ArchTimerTest();
    while (1)
    {
        Aarch32Delay(1000); //wait for 1 second
        printf("loop tick\r\n");
    }
    
    return 0;
}