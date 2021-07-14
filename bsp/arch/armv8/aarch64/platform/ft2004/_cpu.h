#ifndef BSP_ARCH_ARMV8_ARRCH64_PLATFORM_FT2004_CPU_H
#define BSP_ARCH_ARMV8_ARRCH64_PLATFORM_FT2004_CPU_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

    u32 GetAffinity(void);
    u32 GetCpuId(void);
    u64 GetCpuCluster(u32 cpu_id);
#ifdef __cplusplus
}
#endif

#endif // !