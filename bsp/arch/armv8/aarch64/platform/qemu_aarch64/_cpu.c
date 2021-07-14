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
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
    return 0;
}