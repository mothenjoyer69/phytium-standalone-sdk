.section .text, "ax"

.globl DisableInterrupt
DisableInterrupt:
    mrs r0, cpsr
    cpsid i
    bx  lr

.globl EnableInterrupt
EnableInterrupt:
    msr cpsr, r0
    bx  lr