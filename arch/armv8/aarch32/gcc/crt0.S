#include "sdkconfig.h"
.set FPEXC_EN,		0x40000000		/* FPU enable bit, (1 << 30) */
    .file "crt0.S"
    .section ".got2","aw"
    .align 2

    .text
.LsbssStart:
    .long __sbss_start__

.LsbssEnd:
    .long __sbss_end__


.LbssStart:
    .long __bss_start__

.LbssEnd:
    .long __bss_end__


.LdataStart:
    .long __data_start__

.LdataEnd:
    .long  __data_end__

.LRomEnd:
    .long __rom_end__

    .globl _startup
_startup:
    mov r0,#0

/* clear sbss  */
ldr r1,.LsbssStart
ldr r2,.LsbssEnd

.LloopsBss:
	cmp	r1,r2
	bge	.LenclsBss		    /* If no SBSS, no clearing required */
	str	r0, [r1], #4
	b	.LloopsBss

.LenclsBss:
    /* clear bss */
	ldr	r1,.LbssStart		/* calculate beginning of the BSS */
	ldr	r2,.LbssEnd		    /* calculate end of the BSS */

.LloopBss:
	cmp	r1,r2
	bge	.LenclBss		/* If no BSS, no clearing required */
	str	r0, [r1], #8
	b	.LloopBss

.LenclBss:

    ldr r0,.LRomEnd
    ldr r1,.LdataStart
    ldr r2,.LdataEnd

.LdataCopy:
    cmp r1,r2
    ldrlt r3, [r0], #4 /* t load 4 bytes of data from ROM into R3 */
    strlt r3, [r1], #4
    blt .LdataCopy
    
    /* Enable access to FP registers. */
    mov r1, #0xfffffff
    mcr p15, 0, r1, c1, c0, 2 /* CPACR full access to cp11 and cp10. */

	/* enable MMU and cache */
    bl InitMMUTable
    bl InitCache

    /* enable vfp */
    vmrs	r1, FPEXC			/* read the exception register */
	orr	r1,r1, #FPEXC_EN		/* set VFP enable bit, leave the others in orig state */
	vmsr	FPEXC, r1			/* write back the exception register */

    bl InterruptEarlyInit
    cpsie   i                   /* enable irq */
    /* make sure argc and argv are valid */
	mov	r0, #0
	mov	r1, #0
    
    bl main

.Lexit:	/* should never get here */
	b .Lexit
