#include "generic_timer.h"
#include "aarch64.h"

void GenericTimerStart(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);

    if (!(ctrl & (1 << 0)))
    {
        ctrl |= (1 << 0);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
        // printf("GenericTimerStart \r\n");
    }
}

void GenericTimerStop(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);
    if ((ctrl & (1 << 0)))
    {
        ctrl &= ~(1 << 0);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
    }
}

void GenericTimerInterruptEnable(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);
    // printf(" TimerInterruptEnable ctrl is %x  \r\n", ctrl);
    if (ctrl & (1 << 1))
    {
        ctrl &= ~(1 << 1);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
    }
}

void GenericTimerInterruptDisable(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);
    if (!(ctrl & (1 << 1)))
    {
        ctrl |= (1 << 1);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
    }
}

u64 GenericTimerFrequecy(void)
{
    u64 rate = AARCH64_READ_SYSREG(cntfrq_el0);
    return (rate != 0) ? rate : 1000000;
}

u64 GenericTimerRead(void)
{
    return AARCH64_READ_SYSREG(cntpct_el0);
}

void GenericTimerCompare(u64 interval)
{
    AARCH64_WRITE_SYSREG(cntp_tval_el0, interval);
}
