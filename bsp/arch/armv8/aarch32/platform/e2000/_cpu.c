#include "ft_types.h"
#include "_cpu.h"
#include "parameters.h"

typedef union
{
    u64 slock;
    struct ArchTicket
    {
        u32 owner;
        u32 next;
    } Tickets;
} FCpuLock;

FCpuLock _lock = {0};

u32 GetCpuId(void)
{
    u32 affinity = 0;

    __asm__ volatile(
        "mrc p15, 0, %0, c0, c0, 5"
        : "=r"(affinity));

    switch (affinity & 0xfff)
    {
    case CORE0_AFF:
        return 0;
    case CORE1_AFF:
        return 1;
    case CORE2_AFF:
        return 2;
    case CORE3_AFF:
        return 3;
    default:
        return 0;
    }
    return 0;
}

unsigned long GetCpuCluster(u32 cpu_id)
{
    switch (cpu_id)
    {
    case 0:
        return CORE0_AFF;
    case 1:
        return CORE1_AFF;
    case 2:
        return CORE2_AFF;
    case 3:
        return CORE3_AFF;
    default:
        return 0;
    }
}

void SpinLockInit(void)
{
    _lock.slock = 0;
}

void SpinLock(void)
{
    u64 tmp;
    u64 new_val;
    FCpuLock lock_val;

    __asm__ __volatile__(
        "pld [%0]" ::"r"(&_lock.slock));

    __asm__ __volatile__(
        "1: ldrexd   %0, [%3]\n"
        "   add %1, %0, %4\n"
        "   strexd   %2, %1, [%3]\n"
        "   teq %2, #0\n"
        "   bne 1b"
        : "=&r"(lock_val), "=&r"(new_val), "=&r"(tmp)
        : "r"(&_lock.slock), "I"(1 << 16)
        : "cc");

    while (lock_val.Tickets.next != lock_val.Tickets.owner)
    {
        __asm__ __volatile__("wfe" ::
                                 : "memory");
        lock_val.Tickets.owner = *(volatile unsigned short *)(&_lock.Tickets.owner);
    }

    __asm__ volatile("dmb" ::
                         : "memory");
}

void SpinUnlock(void)
{
    __asm__ volatile("dmb" ::
                         : "memory");
    _lock.Tickets.owner++;
    __asm__ volatile("dsb ishst\nsev" ::
                         : "memory");
}
