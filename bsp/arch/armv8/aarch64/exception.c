#include "exception.h"
#include "ft_types.h"
#include <stdio.h>

_WEAK void SystemIrqHandler(exception_frame *exc)
{
}

_WEAK void SerrHandle(exception_frame *exc)
{
    while (1)
    {
    }
}

_WEAK void common_trap_handler(exception_frame *exc)
{
    printf("exc_type %x \r\n ", exc->exc_type);
    if ((exc->exc_type & 0xff) == AARCH64_EXC_SYNC_SPX)
    {
        printf("AARCH64_EXC_SYNC_SPX)\r\n");
        SerrHandle(exc);
    }

    if ((exc->exc_type & 0xff) == AARCH64_EXC_IRQ_SPX)
    {
        printf("AARCH64_EXC_IRQ_SPX)\r\n");
        SystemIrqHandler(exc);
    }

    return;
}
