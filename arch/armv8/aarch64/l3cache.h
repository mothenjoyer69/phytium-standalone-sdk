/*
 * @[H]: Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-17 10:52:39
 * @LastEditTime: 2021-11-17 11:06:13
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef ARM_ARMV8_AARCH64_L3CACHE_H
#define ARM_ARMV8_AARCH64_L3CACHE_H


/***************************** Include Files *********************************/

#include "parameters.h"
#include "ft_io.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/


    void FCacheL3CacheEnable(void);
    void FCacheL3CacheDisable(void);
    void FCacheL3CacheInvalidate(void);
    void FCacheL3CacheFlush(void);



#endif