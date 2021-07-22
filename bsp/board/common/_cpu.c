#include "_cpu.h"
#include "parameters.h"

u32 GetCpuId(void)
{
    u32 affinity = GetAffinity();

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
