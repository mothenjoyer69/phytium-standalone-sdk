/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:39:08
 * @LastEditTime: 2021-07-09 08:50:06
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>

int core_mark_entry()
{
    printf("start coremark testing......\r\n");

    extern int core_mark(void);
    core_mark();

    return 0;
}

