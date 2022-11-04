/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: exception_debug.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:27:11
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "faarch32.h"

#define NO_PRINTF

extern void OutByte(s8 byte);

void TracePos(void)
{
    OutByte('h') ;
    while (1) ;
}

void PrintLr(u32 lr)
{
    printf("lr is %x \r\n",lr);
}

void TraceSctrl()
{
    /* SCTLR bit :  0 --  M – Enable the MMU 
                    1 --  A – Alignment check enable 
                    2 --  C – Cache enable bit 
                    3 --  nTLSMD 
                    4 --  LSMAOE
                    5 --  CP15BEN
                    6 --  UNK
                    11 -- Z – Branch prediction enable
                    12 -- I – Instruction cache enable bit
                    13 -- V – This bit selects the base address of the exception vector table
                    16 -- nTWI 
                    18 -- nTWE, Traps EL0 execution
                    21 -- FI – FIQ configuration enable
                    22 -- U – Indicates use of the alignment model.
                    23 -- SPAN, Set Privileged Access Never
                    25 -- EE - Exception endianness
                    30 -- TE – Thumb exception enable */
    printf("MRC: 0x%lx\r\n", aarch32_sctrl_get());
}

void TraceTLB()
{
    /*
      TTBR0
    */
    printf("TLB: 0x%lx\r\n", aarch32_cntp_tlb_get());
}

void TraceR0(u32 r0)
{
    printf("r0: 0x%lx \r\n", r0);
}

void TraceR0R1(u32 r0, u32 r1)
{
    printf("r0: 0x%lx r1: 0x%lx\r\n", r0, r1);
}