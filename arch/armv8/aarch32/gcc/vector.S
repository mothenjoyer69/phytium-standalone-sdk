/*
 * @[H]: Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-22 18:27:37
 * @LastEditTime: 2021-11-23 17:38:33
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */


.globl _boot
.globl _vector_table

.globl FiqInterruptHandler
.globl IrqInterruptHandler
.globl SwInterruptHandler
.globl DataAbortInterruptHandler
.globl PrefetchAbortInterruptHandler
.globl UndefineInterruptHandler


.set EXCEPTION_FRAME_SIZE, (17*4)
.set EXCEPTION_PC_OFFSET, (15*4)
.set EXCEPTION_CPSR_OFFSET, (16*4)
.set EXCEPTION_SP_OFFSET, (13*4)
.set EXCEPTION_PC_OFFSET, (14*4)

/* allocatable and executable */
.section .vectors, "a"

_vector_table:
    B	_boot
	B	Undefined
	B	SVCHandler
	B	PrefetchAbortHandler
	B	DataAbortHandler
	NOP	/* Placeholder for address exception vector*/
	B	IrqHandler
	B	FiqHandler

IrqHandler: /* 0x18 IRQ */
    stmdb	sp!,{r0-r3,r12,lr}		/* state save from compiled code*/
    vpush {d0-d7}
	vpush {d16-d31}
	vmrs r1, FPSCR
	push {r1}
	vmrs r1, FPEXC
	push {r1}

	bl	IrqInterruptHandler			/* IRQ vector */    
	pop 	{r1}
	vmsr    FPEXC, r1
	pop 	{r1}
	vmsr    FPSCR, r1
	vpop    {d16-d31}
	vpop    {d0-d7}

	ldmia	sp!,{r0-r3,r12,lr}		/* state restore from compiled code */

	subs	pc, lr, #4			/* adjust return */




.macro PushExceptionReg
    sub     sp, sp, #EXCEPTION_FRAME_SIZE         /* Sizeof(ExceptionFrame)  */
    stmia   sp, {r0 - r12}          /* Calling r0-r12                  */
    mov     r0, sp
    mrs     r6, spsr                /* Save CPSR                       */
    str     lr, [r0, #15*4]         /* Push PC                         */
    str     r6, [r0, #16*4]         /* Push CPSR                       */
    cps     #0x13                   /* C运行环境所运行的模式             */
    str     sp, [r0, #13*4]         /* Save calling SP                 */
    str     lr, [r0, #14*4]         /* Save calling PC                 */
.endm


Undefined:  /* Undefined handler */
    PushExceptionReg
    cps #0x1B
    bl UndefineInterruptHandler
    bl .

SVCHandler:
    PushExceptionReg
    bl SwInterruptHandler
    bl .

PrefetchAbortHandler:
    PushExceptionReg
    bl PrefetchAbortInterruptHandler
    bl .

DataAbortHandler:
    PushExceptionReg
    bl DataAbortInterruptHandler
    bl .

FiqHandler:					/* FIQ vector handler */
    PushExceptionReg
    bl FiqInterruptHandler
    bl .
