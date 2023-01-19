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
 * FilePath: fcrt0.S
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:31:05
 * Description:  This file is for 64bit C run-time code
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  huanghe   2021/11/13       initialization
 *  1.1  zhugengyu	2022/06/05	add debugging information
 */
#include "sdkconfig.h"
    .file "fcrt0.S"
    .section ".got2","aw"
    .align 2

    .text

    .align 4	
.LsbssStart:
    .quad __sbss_start__

.LsbssEnd:
    .quad __sbss_end__


.LbssStart:
    .quad __bss_start__

.LbssEnd:
    .quad __bss_end__


.LdataStart:
    .quad __data_start__

.LdataEnd:
    .quad  __data_end__

.LRomEnd:
    .quad __rom_end__




    .globl _startup
_startup:
    mov x0,#0

/* clear sbss */

ldr x1,.LsbssStart
ldr x2,.LsbssEnd

.LloopsBss:
	cmp	x1,x2
	bge	.LenclsBss		    /* If no SBSS, no clearing required */
	str	x0, [x1], #8
	b	.LloopsBss

.LenclsBss:
    /* clear bss */
	ldr	x1,.LbssStart		/* calculate beginning of the BSS */
	ldr	x2,.LbssEnd		    /* calculate end of the BSS */


.LloopBss:
	cmp	x1,x2
	bge	.LenclBss		/* If no BSS, no clearing required */
	str	x0, [x1], #8
	b	.LloopBss

.LenclBss:

    ldr x0,.LRomEnd
    ldr x1,.LdataStart
    ldr x2,.LdataEnd

.LdataCopy:
    cmp x1,x2
    ldp x10,x11,[x0],#16 /* copy from source address [x1] */
    stp x10,x11,[x1],#16 /* copy from source address [x1] */
    blt .LdataCopy

.LendataCopy:

	/* Disable MMU first */
	mov	x1,#0x0
	msr     SCTLR_EL1, x1
	isb

    
    TLBI    VMALLE1
    ic      IALLU                  	//; Invalidate I cache to PoU
	bl 	InvalidateDcaches
	dsb	 sy
	isb

	bl MmuInit

    /* Enable SError Exception for asynchronous abort */
	mrs 	x1,DAIF
    bic	x1,x1,#(0x1<<8) /* clear SError interrupt mask bit */
	bic	x1,x1,#(0x1<<7)	/* clear IRQ mask bit */
    msr	DAIF,x1

    /*Enable MMU */ 
	mov	x1,#0x0
	orr     x1, x1, #(1 << 18)     /* Set WFE non trapping */
	orr     x1, x1, #(1 << 17)     /* Set WFI non trapping */
	orr     x1, x1, #(1 << 5)      /* Set CP15 barrier enabled */
	orr     x1, x1, #(1 << 14)     /* This control does not cause any instructions to be trapped. */
	orr     x1, x1, #(1 << 12)     /* Set I bit */
	orr     x1, x1, #(1 << 2)      /* Set C bit */
	orr     x1, x1, #(1 << 0)      /* Set M bit */
	msr     SCTLR_EL1, x1
	isb

#ifdef CONFIG_USE_AMP    
    bl SpinDeinit               /* init spin lock init */
#endif

	bl InterruptEarlyInit

	bl FTraceCEntry
	
    /* make sure argc and argv are valid */
	mov	x0, #0
	mov	x1, #0
	
    bl main


.Lexit:	/* should never get here */
	b .Lexit

InvalidateDcaches:

	dmb     ISH
	mrs     x0, CLIDR_EL1          /* x0 = CLIDR */
	ubfx    w2, w0, #24, #3        /* w2 = CLIDR.LoC */
	cmp     w2, #0                 /* LoC is 0? */
	b.eq    InvalidateCachesEnd   /* No cleaning required and enable MMU */
	mov     w1, #0                 /* w1 = level iterator */

InvalidateCachesFlushLevel:
	add     w3, w1, w1, lsl #1     /* w3 = w1 * 3 (right-shift for cache type) */
	lsr     w3, w0, w3             /* w3 = w0 >> w3 */
	ubfx    w3, w3, #0, #3         /* w3 = cache type of this level */
	cmp     w3, #2                 /* No cache at this level? */
	b.lt    InvalidateCachesNextLevel

	lsl     w4, w1, #1
	msr     CSSELR_EL1, x4         /* Select current cache level in CSSELR */
	isb                            /* ISB required to reflect new CSIDR */
	mrs     x4, CCSIDR_EL1         /* w4 = CSIDR */

	ubfx    w3, w4, #0, #3
	add    	w3, w3, #2             /* w3 = log2(line size) */
	ubfx    w5, w4, #13, #15
	ubfx    w4, w4, #3, #10        /* w4 = Way number */
	clz     w6, w4                 /* w6 = 32 - log2(number of ways) */

InvalidateCachesFlushSet:
	mov     w8, w4                 /* w8 = Way number */
InvalidateCachesFlushWay:
	lsl     w7, w1, #1             /* Fill level field */
	lsl     w9, w5, w3
	orr     w7, w7, w9             /* Fill index field */
	lsl     w9, w8, w6
	orr     w7, w7, w9             /* Fill way field */
	dc      CISW, x7               /* Invalidate by set/way to point of coherency */
	subs    w8, w8, #1             /* Decrement way */
	b.ge    InvalidateCachesFlushWay
	subs    w5, w5, #1             /* Descrement set */
	b.ge    InvalidateCachesFlushSet

InvalidateCachesNextLevel:
	add     w1, w1, #1             /* Next level */
	cmp     w2, w1
	b.gt    InvalidateCachesFlushLevel
	
InvalidateCachesEnd:
	ret



.Lstart:
	.size	_startup,.Lstart-_startup




