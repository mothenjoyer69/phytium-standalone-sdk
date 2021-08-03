/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-07-23 16:58:34
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "sdkconfig.h"
#include "ft_types.h"

#ifndef CONFIG_USE_NOR_QSPI
#error "Please include nor qspi componet first!!"
#endif

extern void NorFlashReadIDTest();
extern void NorFlashReadMemTest();
extern void NorFlashReadSrTest();
int main()
{
    //NorFlashReadIDTest();
    //NorFlashReadMemTest(FALSE);
    NorFlashReadSrTest();

    printf("test finish\r\n");
    return 0;
}