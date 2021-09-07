/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-09-06 14:55:02
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "sdkconfig.h"
#include <stdio.h>
#include "fsleep.h"
#include "parameters.h"
#include "interrupt.h"
// #include "gicv3.h"

int main()
{

    extern void GmacInitTest();
    GmacInitTest();

    while (1)
    {
        printf(".\r\n");
        fsleep_seconds(2);
    }
    return 0;
}