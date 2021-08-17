/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 08:52:17
 * @LastEditTime: 2021-08-17 09:22:50
 * @Description:  This files is for 
 * 
 * clean: 将cache中尚未写入到主存储器中的数据回写到主存储器中
 * flush/invalidate: 将cache中的invalid标志位设置为1/0，使本cache中的内容无效
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "ft_types.h"
#include "cache.h"
#include "aarch32.h"
#include "cp15.h"

/* FLUSH L3 CASHE */
#ifdef CONFIG_USE_L3CACHE
#define HNF_BASE (unsigned long)(0x3A200000)
#define HNF_COUNT 0x8
#define HNF_PSTATE_REQ (HNF_BASE + 0x10)
#define HNF_PSTATE_STAT (HNF_BASE + 0x18)
#define HNF_PSTATE_OFF 0x0
#define HNF_PSTATE_SFONLY 0x1
#define HNF_PSTATE_HALF 0x2
#define HNF_PSTATE_FULL 0x3
#define HNF_STRIDE 0x10000
#endif

int AsmFlushL3Dcache(void)
{

#ifdef CONFIG_USE_L3CACHE
    int i, pstate;

    for (i = 0; i < HNF_COUNT; i++)
        FtOut64(HNF_PSTATE_REQ + i * HNF_STRIDE, HNF_PSTATE_SFONLY);
    for (i = 0; i < HNF_COUNT; i++)
    {
        do
        {
            pstate = FtIn64(HNF_PSTATE_STAT + i * HNF_STRIDE);
        } while ((pstate & 0xf) != (HNF_PSTATE_SFONLY << 2));
    }

    for (i = 0; i < HNF_COUNT; i++)
        FtOut64(HNF_PSTATE_REQ + i * HNF_STRIDE, HNF_PSTATE_FULL);

#endif
    return 0;
}

int AsmInvaliDateL3dcache(void)
{
#ifdef CONFIG_USE_L3CACHE
    int i, pstate;

    for (i = 0; i < HNF_COUNT; i++)
        FtOut64(HNF_PSTATE_REQ + i * HNF_STRIDE, HNF_PSTATE_SFONLY);

    for (i = 0; i < HNF_COUNT; i++)
    {
        do
        {
            pstate = FtIn64(HNF_PSTATE_STAT + i * HNF_STRIDE);
        } while ((pstate & 0xf) != (HNF_PSTATE_SFONLY << 2));
    }

    for (i = 0; i < HNF_COUNT; i++)
        FtOut64(HNF_PSTATE_REQ + i * HNF_STRIDE, HNF_PSTATE_FULL);
#endif
    return 0;
}

static inline u32 GetIcacheLineSize(void)
{
    u32 ctr;
    asm volatile("mrc p15, 0, %0, c0, c0, 1"
                 : "=r"(ctr));
    return 4 << (ctr & 0xF);
}

static inline u32 GetDcacheLineSize(void)
{
    u32 ctr;
    asm volatile("mrc p15, 0, %0, c0, c0, 1"
                 : "=r"(ctr));
    return 4 << ((ctr >> 16) & 0xF);
}

static void IcacheRangeInvalidate(void *addr, int size)
{
    u32 line_size = GetIcacheLineSize();
    u32 start_addr = (u32)addr;
    u32 end_addr = (u32)addr + size + line_size - 1;

    asm volatile("dmb" ::
                     : "memory");
    start_addr &= ~(line_size - 1);
    end_addr &= ~(line_size - 1);
    while (start_addr < end_addr)
    {
        asm volatile("mcr p15, 0, %0, c7, c5, 1" ::"r"(start_addr)); /* icimvau */
        start_addr += line_size;
    }
    asm volatile("dsb\n\tisb" ::
                     : "memory");
}

static void DcacheRangeInvalidate(intptr addr, intptr size)
{
    u32 line_size = GetDcacheLineSize();
    u32 start_addr = (u32)addr;
    u32 end_addr = (u32)addr + size + line_size - 1;

    asm volatile("dmb" ::
                     : "memory");
    start_addr &= ~(line_size - 1);
    end_addr &= ~(line_size - 1);
    while (start_addr < end_addr)
    {
        asm volatile("mcr p15, 0, %0, c7, c6, 1" ::"r"(start_addr)); /* dcimvac */
        start_addr += line_size;
    }
    asm volatile("dsb" ::
                     : "memory");

    AsmInvaliDateL3dcache();
}

static void DcacheRangeClean(intptr addr, intptr size)
{
    u32 line_size = GetDcacheLineSize();
    u32 start_addr = (u32)addr;
    u32 end_addr = (u32)addr + size + line_size - 1;

    asm volatile("dmb" ::
                     : "memory");
    start_addr &= ~(line_size - 1);
    end_addr &= ~(line_size - 1);
    while (start_addr < end_addr)
    {
        asm volatile("mcr p15, 0, %0, c7, c10, 1" ::"r"(start_addr)); /* dccmvac */
        start_addr += line_size;
    }
    asm volatile("dsb" ::
                     : "memory");
    AsmFlushL3Dcache();
}

void IcacheInvalidate(void)
{
    INTERRUPT_DISABLE();
    cpu_icache_flush();
    INTERRUPT_ENABLE();
}

void DcacheInvalidateRange(intptr adr, intptr len)
{
    INTERRUPT_DISABLE();
    DcacheRangeInvalidate(adr, len);
    INTERRUPT_ENABLE();
}

void DcacheFlush(void)
{
    INTERRUPT_DISABLE();
    cpu_dcache_clean_flush();
    INTERRUPT_ENABLE();
}

void DcacheFlushRange(intptr adr, intptr len)
{
    INTERRUPT_DISABLE();
    DcacheRangeClean(adr, len);
    INTERRUPT_ENABLE();
}

void DcacheInvalidate(void)
{
    INTERRUPT_DISABLE();
    cpu_dcache_clean_flush();
    AsmInvaliDateL3dcache();
    INTERRUPT_ENABLE();
}

void IcacheEnable(void)
{
    cpu_icache_enable();
}

void IcacheDisable(void)
{
    cpu_icache_disable();
}

void DcacheEnable(void)
{
    cpu_dcache_enable();
}

void DcacheDisable(void)
{
    cpu_dcache_disable();
}