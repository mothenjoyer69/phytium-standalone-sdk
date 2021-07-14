/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-21 14:11:09
 * @LastEditTime: 2021-06-24 13:41:24
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "parameters.h"
#include "generic_timer.h"
#include "aarch32.h"
#include "sdkconfig.h"
#include "ft_debug.h"

//#define ENABLE_A32GT_DEBUG
#define A32GT_DEBUG_TAG "A32GT"
#ifdef ENABLE_A32GT_DEBUG
#define A32GT_ERROR(format, ...) FT_DEBUG_PRINT_E(A32GT_DEBUG_TAG, format, ##__VA_ARGS__)
#define A32GT_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(A32GT_DEBUG_TAG, format, ##__VA_ARGS__)
#define A32GT_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(A32GT_DEBUG_TAG, format, ##__VA_ARGS__)
#else
#define A32GT_ERROR(format, ...)
#define A32GT_DEBUG_I(format, ...)
#define A32GT_DEBUG_W(format, ...)
#endif

#define AARCH32_CNTP_CTL_ENABLE_MASK (1ul << 0)
#define AARCH32_CNTP_CTL_INTERRUPT_MASK (1ul << 1)

void GenericTimerStart(void)
{
    u32 ctrl = aarch32_cntp_ctl_get();

    if (!(ctrl & AARCH32_CNTP_CTL_ENABLE_MASK))
    {
        ctrl |= AARCH32_CNTP_CTL_ENABLE_MASK;
        aarch32_cntp_ctl_set(ctrl);
    }

    A32GT_DEBUG_I("ctrl: 0x%x", aarch32_cntp_ctl_get());
}

void GenericTimerStop(void)
{
    u32 ctrl = aarch32_cntp_ctl_get();
    if ((ctrl & AARCH32_CNTP_CTL_ENABLE_MASK))
    {
        ctrl &= ~AARCH32_CNTP_CTL_ENABLE_MASK;
        aarch32_cntp_ctl_set(ctrl);
    }
}

void GenericTimerInterruptEnable(void)
{
    u32 ctrl = aarch32_cntp_ctl_get();
    if (ctrl & AARCH32_CNTP_CTL_INTERRUPT_MASK)
    {
        ctrl &= ~AARCH32_CNTP_CTL_INTERRUPT_MASK;
        aarch32_cntp_ctl_set(ctrl);
    }
    A32GT_DEBUG_I("i mask: 0x%x", aarch32_cntp_ctl_get());
}

void GenericTimerInterruptDisable(void)
{
    u64 ctrl = aarch32_cntp_ctl_get();
    if (!(ctrl & AARCH32_CNTP_CTL_INTERRUPT_MASK))
    {
        ctrl |= AARCH32_CNTP_CTL_INTERRUPT_MASK;
        aarch32_cntp_ctl_set(ctrl);
    }
}

u32 GenericTimerFrequecy(void)
{
    u32 rate = aarch32_cntfrq_get();
    return (rate != 0) ? rate : 1000000;
}

u64 GenericTimerRead(void)
{
    return aarch32_cntpct_get();
}

void GenericTimerCompare(u32 interval)
{
    aarch32_cntp_tval_set(interval);
}

void Aarch32Delay(u32 ms)
{
    u64 current = GenericTimerRead();
    u64 condition = current + GENERIC_TIMER_CLK_FREQ_KHZ * ms;

    while (condition > current)
    {
        current = GenericTimerRead();
    }
}

void Aarch32Udelay(u32 us)
{
    u64 current = GenericTimerRead();
    u64 condition = current + GENERIC_TIMER_CLK_FREQ_MHZ * us;

    while (condition > current)
    {
        current = GenericTimerRead();
    }
}