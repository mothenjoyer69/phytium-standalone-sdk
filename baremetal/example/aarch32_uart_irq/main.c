/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-01 16:21:17
 * @LastEditTime: 2021-07-01 16:23:03
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>


extern void IrqInit();
extern void Uart1TestIrq(void);
extern void Uart1Init(void);
int main()
{
    printf("irq test\r\n");
    IrqInit();
    Uart1Init();
    Uart1TestIrq();
    while (1)
    {
    }

    return 0;
}