/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-17 14:51:38
 * @LastEditTime: 2021-06-22 15:23:59
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_ARMV8_AARCH32_CP15
#define BSP_ARCH_ARMV8_AARCH32_CP15

#define __get_cp(cp, op1, Rt, CRn, CRm, op2) __asm__ volatile("MRC p" #cp ", " #op1 ", %0, c" #CRn ", c" #CRm ", " #op2 \
                                                              : "=r"(Rt)                                                \
                                                              :                                                         \
                                                              : "memory")
#define __set_cp(cp, op1, Rt, CRn, CRm, op2) __asm__ volatile("MCR p" #cp ", " #op1 ", %0, c" #CRn ", c" #CRm ", " #op2 \
                                                              :                                                         \
                                                              : "r"(Rt)                                                 \
                                                              : "memory")
#define __get_cp64(cp, op1, Rt, CRm) __asm__ volatile("MRRC p" #cp ", " #op1 ", %Q0, %R0, c" #CRm \
                                                      : "=r"(Rt)                                  \
                                                      :                                           \
                                                      : "memory")
#define __set_cp64(cp, op1, Rt, CRm) __asm__ volatile("MCRR p" #cp ", " #op1 ", %Q0, %R0, c" #CRm \
                                                      :                                           \
                                                      : "r"(Rt)                                   \
                                                      : "memory")

unsigned long cpu_get_smp_id(void);
void cpu_mmu_disable(void);
void cpu_mmu_enable(void);
void cpu_tlb_set(volatile unsigned long *);
void cpu_dcache_clean_flush(void);
void cpu_icache_flush(void);
void cpu_vector_set_base(unsigned int addr);

void cpu_dcache_disable();
void cpu_icache_disable();
void cpu_icache_enable();
void cpu_dcache_enable();

s32 cp15_get_cpu_id();
void cp15_set_vector_base(unsigned int addr);
s32 DisableInterrupt();
void EnableInterrupt(s32 level);

#endif /* BSP_ARCH_ARMV8_AARCH32_CP15 */