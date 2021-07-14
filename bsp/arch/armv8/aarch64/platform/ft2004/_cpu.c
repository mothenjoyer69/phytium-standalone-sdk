#include "_cpu.h"

u32 GetCpuId(void)
{
    u32 affinity = GetAffinity();

    switch (affinity & 0xfff)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 0x100:
        return 2;
    case 0x101:
        return 3;
    default:
        return 0;
    }
    return 0;
}

u64 GetCpuCluster(u32 cpu_id)
{
    switch (cpu_id)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 0x100;
    case 3:
        return 0x101;
    default:
        return 0;
    }
}
