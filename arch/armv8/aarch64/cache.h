/*
 * @[H]: Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-16 16:34:20
 * @LastEditTime: 2021-11-17 09:55:38
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef ARM_ARMV8_AARCH64_CACHE_H
#define ARM_ARMV8_AARCH64_CACHE_H


    /***************************** Include Files *********************************/
#include "ft_types.h"
    /************************** Constant Definitions *****************************/

    /**************************** Type Definitions *******************************/

    /************************** Variable Definitions *****************************/

    /***************** Macros (Inline Functions) Definitions *********************/


    /************************** Function Prototypes ******************************/
    void FCacheDCacheEnable(void);
    void FCacheDCacheDisable(void);
    void FCacheDCacheInvalidate(void);
    void FCacheDCacheInvalidateLine(intptr adr);
    void FCacheDCacheInvalidateRange(intptr adr, intptr len);
    void FCacheDCacheFlush(void);
    void FCacheDCacheFlushLine(intptr adr);
    void FCacheDCacheFlushRange(intptr adr, intptr len);

    void FCacheICacheEnable(void);
    void FCacheICacheDisable(void);
    void FCacheICacheInvalidate(void);


#endif