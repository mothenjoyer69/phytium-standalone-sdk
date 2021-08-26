/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-08-25 18:40:20
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "parameters.h"
#include "ft_types.h"
#include "gicv3.h"
#include "interrupt.h"

extern void LwipRawTest();
int main()
{
    /* 初始化中断 */
    ArmGicRedistAddressSet(0, GICV3_RD_BASEADDRESS + 0, 0);
    InterruptInit(GICV3_BASEADDRESS, 0);

    LwipRawTest();
    return 0;
}