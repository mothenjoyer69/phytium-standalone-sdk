/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2022-02-14 09:13:47
 * LastEditTime: 2022-03-11 17:25:14
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <metal/compiler.h>
#include <metal/io.h>
#include <metal/sys.h>
#include <stdint.h>
#ifndef __aarch64__
#include "fcp15.h"
#endif
#include "fmmu.h"
#include "fcache.h"

#define _DISABLE_INTERRUPTS()           \
	__asm volatile("MSR DAIFSET, #2" :: \
					   : "memory");     \
	__asm volatile("DSB SY");           \
	__asm volatile("ISB SY");

#define _ENABLE_INTERRUPTS()            \
	__asm volatile("MSR DAIFCLR, #2" :: \
					   : "memory");     \
	__asm volatile("DSB SY");           \
	__asm volatile("ISB SY");

void sys_irq_restore_enable(unsigned int flags)
{
#ifdef __aarch64__
	_ENABLE_INTERRUPTS();
#else
	MTCPSR(flags);
#endif
}

unsigned int sys_irq_save_disable(void)
{
	unsigned int state = 0;

#ifdef __aarch64__
	_DISABLE_INTERRUPTS();
#else
	state = MFCPSR();
	MTCPSR(state | 0xc0);
#endif

	return state;
}

void metal_machine_cache_flush(void *addr, unsigned int len)
{

	if (!addr && !len)
		FCacheDCacheFlush();
	else
		FCacheDCacheFlushRange((uintptr_t)addr, len);
	
}

void metal_machine_cache_invalidate(void *addr, unsigned int len)
{
	if (!addr && !len)
		FCacheDCacheInvalidate();
	else
		FCacheDCacheInvalidateRange((uintptr_t)addr, len);
}

/**
 * @brief poll function until some event happens
 */
void metal_weak metal_generic_default_poll(void)
{
	metal_asm volatile("wfi");
}



void *metal_machine_io_mem_map(void *va, metal_phys_addr_t pa,
							   size_t size, unsigned int flags)
{	
	if (!flags)
		return va;
		
	FSetTlbAttributes(pa, size, flags);

	return va;
}

