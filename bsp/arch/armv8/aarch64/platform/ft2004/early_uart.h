#ifndef BSP_ARCH_ARMV8_AARCH64_PLATFORM_UART_H
#define BSP_ARCH_ARMV8_AARCH64_PLATFORM_UART_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_io.h"

    void OutByte(s8 byte);
    char GetByte(void);
#ifdef __cplusplus
}
#endif

#endif // !