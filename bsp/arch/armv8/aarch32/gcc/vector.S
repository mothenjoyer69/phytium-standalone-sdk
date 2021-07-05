#include "sdkconfig.h"

/* allocatable and executable */
.section .vector_table, "ax"

.balign 2048
.global system_vectors
system_vectors:
    b Reset_Handler
    b Undef_Handler   /* 0x4  Undefined Instruction */
    b SWI_Handler     /* 0x8  Software Interrupt */
    b Pref_Handler    /* 0xC  Prefetch Abort */
    b Databt_Handler  /* 0x10 Data Abort */
    b .               /* 0x14 Reserved */
    b IRQ_Handler     /* 0x18 IRQ */
    b FIQ_Handler     /* 0x1C FIQ */    

.global Abort_Exception
Abort_Exception:
    swi 0xFF

.align 4
.arm
.weak IRQ_Handler
.type IRQ_Handler, %function
@.global IRQ_Handler
IRQ_Handler: /* 0x18 IRQ */
    push    {lr}                         /* Save return address+4                                */
    push    {r0-r3, r12}                 /* Push caller save registers                           */

    mrs     r0, spsr                     /* Save SPRS to allow interrupt reentry                 */
    push    {r0}
    
    /* Get GIC base address  MRC   P15, 4, r1, C15, C0, 0  */
    //<! get iar 
    mrc p15, 0, r0, c12, c12, 0
    isb

    push    {r0, r1}

    cps     #0x13                        /* Change to Supervisor mode to allow interrupt reentry */
    
    push    {lr}                         /* Save Supervisor lr                                   */
   
    ldr     r2, =SystemIrqHandler
    blx     r2                           /*  b irq_debug Call SystemIrqHandler with param GCC                 */

    pop     {lr}

    cps     #0x12                        /* Back to IRQ mode                                     */

    pop     {r0, r1}

    pop     {r0}
    msr     spsr_cxsf, r0

    pop     {r0-r3, r12}
    pop     {lr}
    subs    pc, lr, #4    
    .size IRQ_Handler, . - IRQ_Handler

.align 2
.arm
.weak FIQ_Handler
.type FIQ_Handler, %function
.global FIQ_Handler
FIQ_Handler: /* 0x18 IRQ */
    b Abort_Exception

.global Undef_Handler
Undef_Handler: /* 0x4  Undefined Instruction */
    b Abort_Exception

.align 2
.arm
.weak SWI_Handler
.type SWI_Handler, %function
.global SWI_Handler
SWI_Handler: /* 0x8  Software Interrupt */
    b Abort_Exception

.global Pref_Handler
Pref_Handler:  /* 0xC  Prefetch Abort */
    b Abort_Exception

.global Databt_Handler
Databt_Handler: /* 0x10 Data Abort */
    b Abort_Exception