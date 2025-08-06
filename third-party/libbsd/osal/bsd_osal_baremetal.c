/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.
 *
 * SPDX-License-Identifier: BSD 3-Clause
 */
#include <bsd_osal.h>
#include <bsd_errno.h>

#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

#include "sdkconfig.h"
#include "fassert.h"
#include "fio.h"
#include "fmmu.h"
#include "fmemory_pool.h"
#include "fsleep.h"

#define BSD_MEM_BUF_SIZE SZ_1M

#ifdef CONFIG_LOG_VERBOS
#define LOG_LOCAL_LEVEL LIBBSD_PRINT_VERBOSE
#elif defined(CONFIG_LOG_ERROR)
#define LOG_LOCAL_LEVEL LIBBSD_PRINT_ERROR
#elif defined(CONFIG_LOG_WARN)
#define LOG_LOCAL_LEVEL LIBBSD_PRINT_NAIVE
#elif defined(CONFIG_LOG_INFO)
#define LOG_LOCAL_LEVEL LIBBSD_PRINT_NAIVE
#elif defined(CONFIG_LOG_DEBUG)
#define LOG_LOCAL_LEVEL LIBBSD_PRINT_DEBUG
#else
#define LOG_LOCAL_LEVEL LIBBSD_PRINT_NORAML
#endif

#if defined(CONFIG_USE_FREEBSD_ACPI)
extern const uintptr_t rsdp_addr;
#endif
#if defined(CONFIG_USE_FREEBSD_FDT)
extern unsigned char phytium_dtb[];
#endif

static uint8_t bsd_buf[BSD_MEM_BUF_SIZE] __attribute__((aligned(8U))) = {0};
static FMemp bsd_mem_pool;
static int cur_print_level = LOG_LOCAL_LEVEL;

int bsd_osal_init(void)
{
#if defined(CONFIG_USE_FREEBSD_ACPI)
    if (rsdp_addr == 0U)
    {
        printf("NULL rsdp_addr\n");
        return -EPERM;
    }

    uintptr_t acpi_page_start_addr = (rsdp_addr) & (0xFFFF0000U);
    uintptr_t acpi_page_size = (rsdp_addr - acpi_page_start_addr + 0x10000) & (0xFFFF0000U);

    FMmuMap(acpi_page_start_addr, acpi_page_start_addr, acpi_page_size, MT_NORMAL | MT_P_RO_U_RX | MT_NS);
    printf("mapping <0x%lx ~ 0x%lx> where rsdp_addr=0x%lx\n",
           acpi_page_start_addr, acpi_page_start_addr + acpi_page_size,
           rsdp_addr);
#endif

    memset(&bsd_mem_pool, 0, sizeof(bsd_mem_pool));

    FError result = FMempInit(&bsd_mem_pool, bsd_buf, bsd_buf + BSD_MEM_BUF_SIZE); /* init memory pool */
    return (result == FMEMP_SUCCESS) ? 0 : -ENOMEM;
}

void *bsd_osal_malloc(size_t size)
{
    FASSERT(FT_COMPONENT_IS_READY == bsd_mem_pool.is_ready);
    void *p = FMempMalloc(&bsd_mem_pool, size);
    if (p != NULL)
    {
        memset(p, 0U, size);
    }
    return p;
}

void *bsd_osal_realloc(void *ptr, size_t size)
{
    FASSERT(FT_COMPONENT_IS_READY == bsd_mem_pool.is_ready);
    void *p = FMempRealloc(&bsd_mem_pool, ptr, size);
    if (p != NULL)
    {
        memset(p, 0U, size);
    }
    return p;
}

char *bsd_osal_strdup(const char *str, size_t *lenp)
{
    size_t len = strlen(str) + 1;
    char *ptr = bsd_osal_malloc(len);
    if (ptr == NULL)
        return NULL;

    if (lenp)
        *lenp = len;
    memcpy(ptr, str, len);
    return ptr;
}

void bsd_osal_free(void *ptr)
{
    FASSERT(FT_COMPONENT_IS_READY == bsd_mem_pool.is_ready);
    FMempFree(&bsd_mem_pool, ptr);
}

void bsd_osal_callout_init(bsd_osal_callout_t c)
{
}

void bsd_osal_callout_destory(bsd_osal_callout_t c)
{
}

int bsd_osal_callout_reset(bsd_osal_callout_t c, int timeout, bsd_callout_func_t ftn, void *arg)
{
    return 0;
}

void bsd_osal_callout_stop(bsd_osal_callout_t c)
{
}

void bsd_osal_callout_drain(bsd_osal_callout_t c)
{
}

int bsd_osal_callout_schedule(bsd_osal_callout_t c, int to_ticks)
{
    return 0;
}

void bsd_osal_mtx_init(bsd_osal_mutex_t m)
{
}

void bsd_osal_mtx_destroy(bsd_osal_mutex_t m)
{
}

void bsd_osal_mtx_lock(bsd_osal_mutex_t m)
{
}

void bsd_osal_mtx_unlock(bsd_osal_mutex_t m)
{
}

bool bsd_osal_mtx_own(bsd_osal_mutex_t m)
{
    return true;
}

void bsd_osal_mtx_assert(bsd_osal_mutex_t m)
{
}

int bsd_osal_mtx_sleep(bsd_osal_mutex_t m, int timeout)
{
    return 0;
}

void bsd_osal_cv_init(bsd_osal_condvar_t c)
{
}

void bsd_osal_cv_destory(bsd_osal_condvar_t c)
{
}

void bsd_osal_cv_signal(bsd_osal_condvar_t c)
{
}

void bsd_osal_cv_broadcast(bsd_osal_condvar_t c)
{
}

int bsd_osal_cv_wait(bsd_osal_condvar_t c, uint32_t timeout)
{
    return 0;
}

void bsd_osal_sx_init(bsd_osal_rwlock_t sx)
{
}

void bsd_osal_sx_slock(bsd_osal_rwlock_t sx)
{
}

void bsd_osal_sx_sunlock(bsd_osal_rwlock_t sx)
{
}

void bsd_osal_sx_xlock(bsd_osal_rwlock_t sx)
{
}

void bsd_osal_sx_xunlock(bsd_osal_rwlock_t sx)
{
}

void bsd_osal_sx_assert(bsd_osal_rwlock_t sx, int what)
{
}

void bsd_osal_sleep(int micro_seconds)
{
    fsleep_microsec(micro_seconds);
}

uint32_t bsd_osal_get_tick_rate(void)
{
    /* OS tick rate is not valid */
    return 1;
}

uint64_t bsd_osal_get_current_tick(void)
{
    /* OS current tick is not valid */
    return 1;
}

int bsd_osal_intr_disable(void)
{
    return 0;
}

void bsd_osal_intr_restore(int flag)
{
}

uint8_t bsd_osal_read_uint8(uintptr_t base, size_t offset)
{
    return FtIn8(base + offset);
}

uint16_t bsd_osal_read_uint16(uintptr_t base, size_t offset)
{
    return FtIn16(base + offset);
}

uint32_t bsd_osal_read_uint32(uintptr_t base, size_t offset)
{
    return FtIn32(base + offset);
}

uint64_t bsd_osal_read_uint64(uintptr_t base, size_t offset)
{
    return FtIn64(base + offset);
}

void bsd_osal_write_uint8(uintptr_t base, size_t offset, uint8_t data)
{
    FtOut8(base + offset, data);
}

void bsd_osal_write_uint16(uintptr_t base, size_t offset, uint16_t data)
{
    FtOut16(base + offset, data);
}

void bsd_osal_write_uint32(uintptr_t base, size_t offset, uint32_t data)
{
    FtOut32(base + offset, data);
}

void bsd_osal_write_uint64(uintptr_t base, size_t offset, uint64_t data)
{
    FtOut64(base + offset, data);
}

void bsd_osal_panic(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);

    FASSERT(0);
}

void bsd_osal_assert(bool expr, const char *func, int line)
{
    if (!expr)
    {
        bsd_osal_printf(LIBBSD_PRINT_ERROR, "Assert at %s:%d\n", func, line);
    }
    FASSERT(expr);
}

int bsd_osal_printf(int level, const char *fmt, ...)
{
    if (cur_print_level < level)
    {
        return 0;
    }

    int ret;
    va_list ap;
    va_start(ap, fmt);
    ret = vprintf(fmt, ap);
    va_end(ap);

    return ret;
}

int bsd_osal_dev_printf(int level, const char *dev_name, const char *fmt, ...)
{
    if (cur_print_level < level)
    {
        return 0;
    }

    int ret;

    FASSERT(dev_name);
    bsd_osal_printf(level, "%s: ", dev_name);

    va_list ap;
    va_start(ap, fmt);
    ret = vprintf(fmt, ap);
    va_end(ap);

    return ret;
}

#if defined(CONFIG_USE_FREEBSD_FDT)
void *bsd_osal_get_fdt(void)
{
    return (void *)phytium_dtb;
}
#endif

#if defined(CONFIG_USE_FREEBSD_ACPI)
void *bsd_osal_get_acpi(void)
{
    return (void *)rsdp_addr;
}
#endif