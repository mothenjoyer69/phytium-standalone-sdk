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
 * FilePath: faarch64.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:32:00
 * Description:  This file is for c definition functions associated with system registers
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Huanghe     2021/7/3     init
 */

/*
 * Reference: ARM® Architecture Reference Manual ARMv8, for ARMv8-A architecture profile
 */
#include <stdint.h>
#include "faarch64.h"

/* CurrentEL, Current Exception Level
    EL, bits [3:2]
        Current exception level. Possible values of this field are:
        00 EL0
        01 EL1
        10 EL2
        11 EL3
*/
u32 raw_read_current_el(void)
{
    u32 current_el;

    __asm__ __volatile__("mrs %0, CurrentEL\n\t"
                         : "=r"(current_el)
                         :
                         : "memory");
    return current_el;
}

u32 get_current_el(void)
{
    u32 current_el = raw_read_current_el();
    return ((current_el >> CURRENT_EL_SHIFT) & CURRENT_EL_MASK);
}

u64 get_hcr_el2(void)
{
    u64 hcr_el2;
    __asm__ __volatile__("mrs %0, hcr_el2\n\t"
                         : "=r"(hcr_el2)
                         :
                         : "memory");
    return hcr_el2;
}

u32 get_esr_el1(void)
{
    u32 esr_el1;
    __asm__ __volatile__("mrs %0, ESR_EL1\n\t"
                         : "=r"(esr_el1)
                         :
                         : "memory");
    return esr_el1;
}

/* DAIF, Interrupt Mask Bits
    Allows access to the interrupt mask bits.

    D, bit [9]: Debug exceptions.
    A, bit [8]: SError (System Error) mask bit.
    I, bit [7]: IRQ mask bit.
    F, bit [6]: FIQ mask bit.
    value:
        0 Exception not masked.
        1 Exception masked.
*/
u32 raw_read_daif(void)
{
    u32 daif;

    __asm__ __volatile__("mrs %0, DAIF\n\t"
                         : "=r"(daif)
                         :
                         : "memory");
    return daif;
}

void raw_write_daif(u32 daif)
{
    __asm__ __volatile__("msr DAIF, %0\n\t"
                         :
                         : "r"(daif)
                         : "memory");
}

void enable_debug_exceptions(void)
{
    __asm__ __volatile__("msr DAIFClr, %0\n\t"
                         :
                         : "i"(DAIF_DBG_BIT)
                         : "memory");
}

void enable_serror_exceptions(void)
{
    __asm__ __volatile__("msr DAIFClr, %0\n\t"
                         :
                         : "i"(DAIF_ABT_BIT)
                         : "memory");
}

void disable_debug_exceptions(void)
{
    __asm__ __volatile__("msr DAIFSet, %0\n\t"
                         :
                         : "i"(DAIF_DBG_BIT)
                         : "memory");
}

void disable_serror_exceptions(void)
{
    __asm__ __volatile__("msr DAIFSet, %0\n\t"
                         :
                         : "i"(DAIF_ABT_BIT)
                         : "memory");
}

void disable_irq(void)
{
    __asm__ __volatile__("msr DAIFSet, %0\n\t"
                         :
                         : "i"(DAIF_IRQ_BIT)
                         : "memory");
}

void disable_fiq(void)
{
    __asm__ __volatile__("msr DAIFSet, %0\n\t"
                         :
                         : "i"(DAIF_FIQ_BIT)
                         : "memory");
}

/* SPSR_EL1, Saved Program Status Register (EL1)
    Holds the saved processor state when an exception is taken to EL1.
*/
u32 raw_read_spsr_el1(void)
{
    u32 spsr_el1;
    __asm__ __volatile__("mrs %0, SPSR_EL1\n\t"
                         : "=r"(spsr_el1)
                         :
                         : "memory");
    return spsr_el1;
}

void raw_write_spsr_el1(u32 spsr_el1)
{
    __asm__ __volatile__("msr SPSR_EL1, %0\n\t"
                         :
                         : "r"(spsr_el1)
                         : "memory");
}

/*
ISR_EL1, Interrupt Status Register
    Shows whether an IRQ, FIQ, or SError interrupt is pending.
*/
u32 raw_read_isr_el1(void)
{
    u32 isr_el1;

    __asm__ __volatile__("mrs %0, ISR_EL1\n\t"
                         : "=r"(isr_el1)
                         :
                         : "memory");
    return isr_el1;
}

/*
RVBAR_EL1, Reset Vector Base Address Register (if EL2 and EL3 not implemented)
    If EL1 is the highest exception level implemented, contains the
    IMPLEMENTATION DEFINED address that execution starts from after reset when
    executing in AArch64 state.
*/
uint64_t raw_read_rvbar_el1(void)
{
    uint64_t rvbar_el1;

    __asm__ __volatile__("mrs %0, RVBAR_EL1\n\t"
                         : "=r"(rvbar_el1)
                         :
                         : "memory");
    return rvbar_el1;
}

/* VBAR_EL1, Vector Base Address Register (EL1)
    Holds the exception base address for any exception that is taken to EL1.
*/
uint64_t raw_read_vbar_el1(void)
{
    uint64_t vbar_el1;

    __asm__ __volatile__("mrs %0, VBAR_EL1\n\t"
                         : "=r"(vbar_el1)
                         :
                         : "memory");
    return vbar_el1;
}

void raw_write_vbar_el1(uint64_t vbar_el1)
{
    __asm__ __volatile__("msr VBAR_EL1, %0\n\t"
                         :
                         : "r"(vbar_el1)
                         : "memory");
}

/* CNTV_CTL_EL0, Counter-timer Virtual Timer Control register
    Control register for the virtual timer.

    ISTATUS, bit [2]:   The status of the timer interrupt.
    IMASK, bit [1]:     Timer interrupt mask bit.
    ENABLE, bit [0]:    Enables the timer.
*/
u32 raw_read_cntv_ctl(void)
{
    u32 cntv_ctl;

    __asm__ __volatile__("mrs %0, CNTV_CTL_EL0\n\t"
                         : "=r"(cntv_ctl)
                         :
                         : "memory");
    return cntv_ctl;
}

void disable_cntv(void)
{
    u32 cntv_ctl;

    cntv_ctl = raw_read_cntv_ctl();
    cntv_ctl &= ~CNTV_CTL_ENABLE;
    __asm__ __volatile__("msr CNTV_CTL_EL0, %0\n\t"
                         :
                         : "r"(cntv_ctl)
                         : "memory");
}

void enable_cntv(void)
{
    u32 cntv_ctl;

    cntv_ctl = raw_read_cntv_ctl();
    cntv_ctl |= CNTV_CTL_ENABLE;
    __asm__ __volatile__("msr CNTV_CTL_EL0, %0\n\t"
                         :
                         : "r"(cntv_ctl)
                         : "memory");
}

/*
CNTFRQ_EL0, Counter-timer Frequency register
    Holds the clock frequency of the system counter.
*/
u32 raw_read_cntfrq_el0(void)
{
    u32 cntfrq_el0;

    __asm__ __volatile__("mrs %0, CNTFRQ_EL0\n\t"
                         : "=r"(cntfrq_el0)
                         :
                         : "memory");
    return cntfrq_el0;
}

void raw_write_cntfrq_el0(u32 cntfrq_el0)
{
    __asm__ __volatile__("msr CNTFRQ_EL0, %0\n\t"
                         :
                         : "r"(cntfrq_el0)
                         : "memory");
}

/* CNTVCT_EL0, Counter-timer Virtual Count register
    Holds the 64-bit virtual count value.
*/
uint64_t raw_read_cntvct_el0(void)
{
    uint64_t cntvct_el0;

    __asm__ __volatile__("mrs %0, CNTVCT_EL0\n\t"
                         : "=r"(cntvct_el0)
                         :
                         : "memory");
    return cntvct_el0;
}

/* CNTV_CVAL_EL0, Counter-timer Virtual Timer CompareValue register
    Holds the compare value for the virtual timer.
*/
uint64_t raw_read_cntv_cval_el0(void)
{
    uint64_t cntv_cval_el0;

    __asm__ __volatile__("mrs %0, CNTV_CVAL_EL0\n\t"
                         : "=r"(cntv_cval_el0)
                         :
                         : "memory");
    return cntv_cval_el0;
}

void raw_write_cntv_cval_el0(uint64_t cntv_cval_el0)
{
    __asm__ __volatile__("msr CNTV_CVAL_EL0, %0\n\t"
                         :
                         : "r"(cntv_cval_el0)
                         : "memory");
}
