/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-25 14:31:02
 * @LastEditTime: 2021-10-29 22:09:28
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "trap.h"
#include "interrupt.h"
#include "exception.h"
#include "f_printf.h"
#include <stdio.h>


#define debug_print ft_printf

#ifdef CONFIG_TARGET_ARMV8_AARCH64
#define aarch64_read_sysreg(reg) (          \
    {                                       \
        uint64_t val;                       \
        __asm__ __volatile__("mrs %0," #reg \
                             : "=r"(val));  \
        val;                                \
    })

static void print_EC_cause(uint64_t esr)
{
    uint32_t EC = (uint32_t)esr >> 26;

    switch (EC)
    {
    case 0b000000:
        debug_print("Unknown reason");
        break;
    case 0b000001:
        debug_print("Trapped WFI or WFE instruction execution");
        break;
    case 0b000011:
        debug_print("Trapped MCR or MRC access with (coproc==0b1111) that "
               "is not reported using EC 0b000000");
        break;
    case 0b000100:
        debug_print("Trapped MCRR or MRRC access with (coproc==0b1111) "
               "that is not reported using EC 0b000000");
        break;
    case 0b000101:
        debug_print("Trapped MCR or MRC access with (coproc==0b1110)");
        break;
    case 0b000110:
        debug_print("Trapped LDC or STC access");
        break;
    case 0b000111:
        debug_print("Trapped access to SVE, Advanced SIMD, or "
               "floating-point functionality");
        break;
    case 0b001100:
        debug_print("Trapped MRRC access with (coproc==0b1110)");
        break;
    case 0b001101:
        debug_print("Branch Target Exception");
        break;
    case 0b001110:
        debug_print("Illegal Execution state");
        break;
    case 0b010001:
        debug_print("SVC instruction execution in AArch32 state");
        break;
    case 0b011000:
        debug_print("Trapped MSR, MRS or System instruction execution in "
               "AArch64 state, that is not reported using EC "
               "0b000000, 0b000001 or 0b000111");
        break;
    case 0b011001:
        debug_print("Trapped access to SVE functionality");
        break;
    case 0b100000:
        debug_print("Instruction Abort from a lower Exception level, that "
               "might be using AArch32 or AArch64");
        break;
    case 0b100001:
        debug_print("Instruction Abort taken without a change in Exception "
               "level.");
        break;
    case 0b100010:
        debug_print("PC alignment fault exception.");
        break;
    case 0b100100:
        debug_print("Data Abort from a lower Exception level, that might "
               "be using AArch32 or AArch64");
        break;
    case 0b100101:
        debug_print("Data Abort taken without a change in Exception level");
        break;
    case 0b100110:
        debug_print("SP alignment fault exception");
        break;
    case 0b101000:
        debug_print("Trapped floating-point exception taken from AArch32 "
               "state");
        break;
    case 0b101100:
        debug_print("Trapped floating-point exception taken from AArch64 "
               "state.");
        break;
    case 0b101111:
        debug_print("SError interrupt");
        break;
    case 0b110000:
        debug_print("Breakpoint exception from a lower Exception level, "
               "that might be using AArch32 or AArch64");
        break;
    case 0b110001:
        debug_print("Breakpoint exception taken without a change in "
               "Exception level");
        break;
    case 0b110010:
        debug_print("Software Step exception from a lower Exception level, "
               "that might be using AArch32 or AArch64");
        break;
    case 0b110011:
        debug_print("Software Step exception taken without a change in "
               "Exception level");
        break;
    case 0b110100:
        debug_print("Watchpoint exception from a lower Exception level, "
               "that might be using AArch32 or AArch64");
        break;
    case 0b110101:
        debug_print("Watchpoint exception taken without a change in "
               "Exception level.");
        break;
    case 0b111000:
        debug_print("BKPT instruction execution in AArch32 state");
        break;
    case 0b111100:
        debug_print("BRK instruction execution in AArch64 state.");
        break;
    }
    debug_print("\n");
}

void ShowRegister(exception_frame *regs)
{
    debug_print("Execption:\r\n");
    debug_print("x00:0x%x x01:0x%x x02:0x%x x03:0x%x\r\n", regs->x0, regs->x1, regs->x2, regs->x3);
    debug_print("x04:0x%x x05:0x%x x06:0x%x x07:0x%x\r\n", regs->x4, regs->x5, regs->x6, regs->x7);
    debug_print("x08:0x%x r09:0x%x x10:0x%x x11:0x%x\r\n", regs->x8, regs->x9, regs->x10, regs->x11);
    debug_print("x12:0x%x x13:0x%x x14:0x%x x15:0x%x\r\n", regs->x12, regs->x13, regs->x14, regs->x15);
    debug_print("x16:0x%x x17:0x%x x18:0x%x x19:0x%x\r\n", regs->x16, regs->x17, regs->x18, regs->x19);
    debug_print("x20:0x%x x21:0x%x x22:0x%x x23:0x%x\r\n", regs->x20, regs->x21, regs->x22, regs->x23);
    debug_print("x24:0x%x x25:0x%x x26:0x%x x27:0x%x\r\n", regs->x24, regs->x25, regs->x26, regs->x27);
    debug_print("x28:0x%x x29:0x%x x30:0x%x\r\n", regs->x28, regs->x29, regs->x30);
    debug_print("exc_type 0x%x\r\n", regs->exc_type);
    debug_print("exc_esr 0x%x\r\n", regs->exc_esr);
    debug_print("exc_sp 0x%x\r\n", regs->exc_sp);
    debug_print("exc_spsr 0x%x\r\n", regs->exc_spsr);
    debug_print("exc_elr 0x%x\r\n", regs->exc_elr);
}

/**
 * When comes across an instruction which it cannot handle,
 * it takes the undefined instruction trap.
 *
 * @param regs system registers
 *
 * @note never invoke this function in application
 */
void SerrHandle(exception_frame *regs)
{
    uint64_t esr, far;
    uint64_t ec, iss;

    debug_print("error exception:\r\n");
    esr = aarch64_read_sysreg(esr_el1);
    far = aarch64_read_sysreg(far_el1);
    ec = (esr >> 26) & 0x3f;
    iss = (esr >> 0) & 0x1ffffff;
    debug_print("\r\n SError exception detected, ec:0x%x iss:0x%x far:0x%x\r\n", ec, iss, far);
    print_EC_cause(esr);
    ShowRegister(regs);
    while (1)
    {
        /* code */
    }
}



#endif

#ifdef CONFIG_TARGET_ARMV8_AARCH32



/**
 * this function will show registers of CPU
 *
 * @param regs the registers point
 */
void ShowExceptionRegisters(struct ExceptionStack *regs)
{
    debug_print("Execption:\r\n");
    debug_print("r00:0x%x r01:0x%x r02:0x%x r03:0x%x\r\n", regs->r0, regs->r1, regs->r2, regs->r3);
    debug_print("r04:0x%x r05:0x%x r06:0x%x r07:0x%x\r\n", regs->r4, regs->r5, regs->r6, regs->r7);
    debug_print("r08:0x%x r09:0x%x r10:0x%x\r\n", regs->r8, regs->r9, regs->r10);
    debug_print("fp :0x%x ip :0x%x\r\n", regs->fp, regs->ip);
    debug_print("sp :0x%x lr :0x%x pc :0x%x\r\n", regs->sp, regs->lr, regs->pc);
    debug_print("cpsr:0x%x\r\n", regs->cpsr);
}

void HwTrapUndef(struct ExceptionStack *regs)
{
    {
        u32 val;
        u32 addr;

        if (regs->cpsr & (1 << 5))
        {
            /* thumb mode */
            addr = regs->pc - 2;
        }
        else
        {
            addr = regs->pc - 4;
        }
        asm volatile ("vmrs %0, fpexc" : "=r"(val)::"memory");

        if (!(val & 0x40000000))
        {
            /* float ins */
            val = (1U << 30);

            asm volatile ("vmsr fpexc, %0"::"r"(val):"memory");
            regs->pc = addr;
            return;
        }
    }

    debug_print("undefined instruction:\n");
    ShowExceptionRegisters(regs);
    while(1);
}

void HwTrapFiq(struct ExceptionStack *regs)
{
    debug_print("software interrupt:\n");
    ShowExceptionRegisters(regs);
    while(1);
}


void HwTrapSwi(struct ExceptionStack *regs)
{
    debug_print("software interrupt:\n");
    ShowExceptionRegisters(regs);
    while(1);
}

void HwTrapPabt(struct ExceptionStack *regs)
{
    debug_print("prefetch abort:\n");
    ShowExceptionRegisters(regs);
    while(1);
}

void HwTrapDabt(struct ExceptionStack *regs)
{
    debug_print("data abort:\n");
    ShowExceptionRegisters(regs);
    while(1);
}



/**
 * An abort indicates that the current memory access cannot be completed,
 * which occurs during an instruction prefetch.
 *
 * @param regs system registers
 *
 * @note never invoke this function in application
 */
void PrfTrap(struct ExceptionStack *regs)
{
    debug_print("prefetch abort:\r\n");
    ShowExceptionRegisters(regs);
}
#endif

#define GIC_ACK_INTID_MASK 0x000003ff

int InterruptGetIrq(void);
void InterruptAck(int fiq_irq);

void SystemIrqHandler(int ir)
{
    void *param;
    IrqHandler isr_func;
    extern struct IrqDesc isr_table[];

    /* get interrupt service routine */
    isr_func = isr_table[ir].handler;
    if (isr_func)
    {
        /* Interrupt for myself. */
        param = isr_table[ir].param;
        /* turn to interrupt service routine */
        isr_func(ir, param);
    }
    /* end of interrupt */
    InterruptAck(ir);
}

void IrqHandleException(void *value)
{
    void *param;
    int ir;
    IrqHandler isr_func;
    extern struct IrqDesc isr_table[];
    (void)value;
    ir = InterruptGetIrq();
    if (ir == 1023)
    {
        /* Spurious interrupt */
        return;
    }

    /* get interrupt service routine */
    isr_func = isr_table[ir].handler;
    if (isr_func)
    {
        /* Interrupt for myself. */
        param = isr_table[ir].param;
        /* turn to interrupt service routine */
        isr_func(ir, param);
    }
    
    /* end of interrupt */
    InterruptAck(ir);
}
