#ifndef BSP_COMMON_PRINTF_STDARG_H
#define BSP_COMMON_PRINTF_STDARG_H

#ifdef __cplusplus
extern "C"
{
#endif

    int printf(const char *format, ...);

    int sprintf(char *out, const char *format, ...);

    int snprintf(char *buf, unsigned int count, const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif
