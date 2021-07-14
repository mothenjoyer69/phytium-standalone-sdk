/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-01 17:12:55
 * @LastEditTime: 2021-07-12 10:13:25
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fsleep.h"
#include <stdio.h>

int main(void)
{
    while (1)
    {
        /* code */
        printf("hello world \r\n");
        fsleep_seconds(10);
    }
}
