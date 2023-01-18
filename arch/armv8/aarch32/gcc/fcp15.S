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
 * FilePath: cp15.S
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:28:22
 * Description:  This file is for operation of some system registers
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  huanghe	2021-11		initialization
 */



.globl CpuGetSmpId
CpuGetSmpId:
    mrc     p15, #0, r0, c0, c0, #5
    bx      lr

.globl CpuMmuDisable
CpuMmuDisable:
    mcr     p15, #0, r0, c8, c7, #0    @ invalidate tlb
    mrc     p15, #0, r0, c1, c0, #0
    bic     r0, r0, #1
    mcr     p15, #0, r0, c1, c0, #0    @ clear mmu bit
    dsb
    bx      lr

.globl CpuMmuEnable
CpuMmuEnable:
    mrc     p15, #0, r0, c1, c0, #0
    orr     r0, r0, #0x001             @ bit 1, mmu enable
    mcr     p15, #0, r0, c1, c0, #0    @ set mmu enable bit
    dsb
    bx      lr

.globl CpuTlbSet
CpuTlbSet:
    orr     r1, r0, #0x6a
    mcr     p15, #0, r0, c2, c0, #0
    dmb
    bx      lr

_FLD_MAX_WAY:
   .word  0x3ff
_FLD_MAX_IDX:
   .word  0x7fff

.globl CpuDcacheCleanFlush
CpuDcacheCleanFlush:
    push    {r4-r11}
    dmb
    mrc     p15, #1, r0, c0, c0, #1  @ read clid register
    ands    r3, r0, #0x7000000       @ get level of coherency
    mov     r3, r3, lsr #23
    beq     finished
    mov     r10, #0
loop1:
    add     r2, r10, r10, lsr #1
    mov     r1, r0, lsr r2
    and     r1, r1, #7
    cmp     r1, #2
    blt     skip
    mcr     p15, #2, r10, c0, c0, #0
    isb
    mrc     p15, #1, r1, c0, c0, #0
    and     r2, r1, #7
    add     r2, r2, #4
    ldr     r4, _FLD_MAX_WAY
    ands    r4, r4, r1, lsr #3
    clz     r5, r4
    ldr     r7, _FLD_MAX_IDX
    ands    r7, r7, r1, lsr #13
loop2:
    mov     r9, r4
loop3:
    orr     r11, r10, r9, lsl r5
    orr     r11, r11, r7, lsl r2
    mcr     p15, #0, r11, c7, c14, #2
    subs    r9, r9, #1
    bge     loop3
    subs    r7, r7, #1
    bge     loop2
skip:
    add     r10, r10, #2
    cmp     r3, r10
    bgt     loop1

finished:
    dsb
    isb
    pop     {r4-r11}
    bx      lr

.globl CpuIcacheFlush
CpuIcacheFlush:
    mov r0, #0
    mcr p15, 0, r0, c7, c5, 0       @ I+BTB cache invalidate
    dsb
    isb
    bx      lr

.globl CpuVectorSetBase
CpuVectorSetBase:
    /* clear SCTRL.V to customize the vector address */
    mrc     p15, #0, r1, c1, c0, #0
    bic     r1, #(1 << 13)
    mcr     p15, #0, r1, c1, c0, #0
    /* set up the vector address */
    mcr     p15, #0, r0, c12, c0, #0
    dsb
    bx      lr

.globl CpuDcacheDisable
CpuDcacheDisable:
    push    {r4-r11, lr}
    bl      CpuDcacheCleanFlush
    mrc     p15, #0, r0, c1, c0, #0  // Read SCTLR.
    bic     r0,  r0, #(0x1 << 2)     // Disable D Cache.
    mcr     p15, #0, r0, c1, c0, #0 // Write SCTLR.
    pop     {r4-r11, lr}
    bx      lr

.globl CpuIcacheDisable
CpuIcacheDisable:
    mrc     p15, #0, r0, c1, c0, #0
    bic     r0,  r0, #0x00001000
    mcr     p15, #0, r0, c1, c0, #0
    bx      lr

.globl CpuIcacheEnable
CpuIcacheEnable:
    mrc     p15, #0, r0, c1, c0, #0
    orr     r0,  r0, #0x00001000
    mcr     p15, #0, r0, c1, c0, #0
    bx      lr

.globl CpuDcacheEnable
CpuDcacheEnable:
    mrc     p15, #0, r0, c1, c0, #0
    orr     r0,  r0, #0x00000004
    mcr     p15, #0, r0, c1, c0, #0
    bx      lr

.globl Cp15GetCpuId
Cp15GetCpuId:
    mrc     p15, #0, r0, c0, c0, #5         @ read multiprocessor affinity register
    ldr     r1, =0xFFFF03                   @ Affinity mask off, leaving CPU ID field, [0:1]CPU ID, [8:15]Cluster ID Aff1, [16:23]Cluster ID Aff2
    and     r0, r0, r1
    bx      lr

.globl Cp15SetVectorBase
Cp15SetVectorBase:
    mcr     p15, #0, r0, c12, c0, #0
    dsb
    bx      lr