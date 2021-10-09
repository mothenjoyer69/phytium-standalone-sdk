.file	"crt0.S"
.align	2
.text
.globl	c_startup
c_startup:
    @bl  initialise_monitor_handles /* not support for aarch64-aarch32 cross compiler */
    bl InterruptEarlyInit
    bl main /* continue running in case the main function */
    b Abort_Exception /* indicate an error, never execute when main contains infinite loop */
