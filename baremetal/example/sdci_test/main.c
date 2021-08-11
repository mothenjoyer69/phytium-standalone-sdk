/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-08-09 14:08:36
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "sdkconfig.h"
#ifndef CONFIG_USE_F_SDCI
    #error "please enable SDCI component first !!!"
#endif
#include "fsleep.h"

int main()
{
#ifdef CONFIG_DISCOVER_SD_CARD
    extern void SdcardDiscoverTest();
    SdcardDiscoverTest();
#endif

#ifdef CONFIG_WRITE_READ_SD_CARD
    extern void SdcardWRTest();
    SdcardWRTest();
#endif

#ifdef CONFIG_WRITE_READ_SD_CARD_IN_LOOP
    extern void SdcardWRLoopTest();
    SdcardWRLoopTest();
#endif

#ifdef CONFIG_SDCI_CARD_REMOVE_EVT
    extern void SdcardCardRemoveIntrTest();
    SdcardCardRemoveIntrTest();
#endif
    while (1)
    {
        fsleep_millisec(100);
    }
    return 0;
}