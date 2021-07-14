#ifndef BSP_ARCH_ARMV8_ARRCH64_PLATFORM_FT2004_CPU_H
#define BSP_ARCH_ARMV8_ARRCH64_PLATFORM_FT2004_CPU_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

    u32 GetAffinity(void);
    u32 GetCpuId(void);
    unsigned long GetCpuCluster(u32 cpu_id);

    void SpinLockInit(void);
    void SpinLock(void);
    void SpinUnlock(void);

#ifdef __cplusplus
}
#endif

#endif // !