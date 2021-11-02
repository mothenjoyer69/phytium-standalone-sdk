/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-10-27 14:46:26
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "sdkconfig.h"

extern int FCanPolledExample(void);
extern int FCanIrqExample(void);

void main(void)
{
    FCanPolledExample();
    FCanIrqExample();
}