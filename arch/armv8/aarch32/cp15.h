/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: cp15.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:29:36
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef BSP_ARCH_ARMV8_AARCH32_CP15
#define BSP_ARCH_ARMV8_AARCH32_CP15

#include "ft_types.h"

#define GETCP(cp, op1, Rt, CRn, CRm, op2) __asm__ volatile("MRC p" #cp ", " #op1 ", %0, c" #CRn ", c" #CRm ", " #op2 \
                                                              : "=r"(Rt)                                                \
                                                              :                                                         \
                                                              : "memory")
#define SETCP(cp, op1, Rt, CRn, CRm, op2) __asm__ volatile("MCR p" #cp ", " #op1 ", %0, c" #CRn ", c" #CRm ", " #op2 \
                                                              :                                                         \
                                                              : "r"(Rt)                                                 \
                                                              : "memory")
#define GETCP64(cp, op1, Rt, CRm) __asm__ volatile("MRRC p" #cp ", " #op1 ", %Q0, %R0, c" #CRm \
                                                      : "=r"(Rt)                                  \
                                                      :                                           \
                                                      : "memory")
#define SETCP64(cp, op1, Rt, CRm) __asm__ volatile("MCRR p" #cp ", " #op1 ", %Q0, %R0, c" #CRm \
                                                      :                                           \
                                                      : "r"(Rt)                                   \
                                                      : "memory")

/* Instruction Synchronization Barrier */
#define ISB() __asm__ __volatile__("isb" \
                                   :     \
                                   :     \
                                   : "memory")

/* Data Synchronization Barrier */
#define DSB() __asm__ __volatile__("dsb" \
                                   :     \
                                   :     \
                                   : "memory")

/* Data Memory Barrier */
#define DMB() __asm__ __volatile__("dmb" \
                                   :     \
                                   :     \
                                   : "memory")

#define WMB		    DSB

/* CP15 operations */
#define MTCP(rn, v) __asm__ __volatile__( \
    "mcr " rn "\n"                        \
    :                                     \
    : "r"(v));

#define MFCP(rn) (            \
    {                         \
        u32 rval = 0U;        \
        __asm__ __volatile__( \
            "mrc " rn "\n"    \
            : "=r"(rval));    \
        rval;                 \
    })

#define MFCPSR() (            \
    {                         \
        u32 rval = 0U;        \
        __asm__ __volatile__( \
            "mrs	%0, cpsr\n"  \
            : "=r"(rval));    \
        rval;                 \
    })

#define MTCPSR(v) __asm__ __volatile__( \
    "msr	cpsr,%0\n"                     \
    :                                   \
    : "r"(v)                            \
    : "cc")

/* The next two CP15 register accesses below have been deprecated in favor
 * of the new dsb and dmb instructions in Cortex A53.
 */
#define FREG_CP15_DATA_SYNC_BARRIER "p15, 0, %0,  c7, c10, 4"
#define FREG_CP15_DATA_MEMORY_BARRIER "p15, 0, %0,  c7, c10, 5"

#define FREG_CP15_CLEAN_DC_LINE_MVA_POU "p15, 0, %0,  c7, c11, 1"

#define FREG_CP15_NOP2 "p15, 0, %0,  c7, c13, 1"

#define FREG_CP15_CLEAN_INVAL_DC_LINE_MVA_POC "p15, 0, %0,  c7, c14, 1" /* DCCIMVAC */
#define FREG_CP15_CLEAN_INVAL_DC_LINE_SW "p15, 0, %0,  c7, c14, 2"


/* The CP15 register access below has been deprecated in favor of the new
 * isb instruction in Cortex A53.
 */
#define FREG_CP15_INST_SYNC_BARRIER "p15, 0, %0,  c7,  c5, 4"
#define FREG_CP15_INVAL_BRANCH_ARRAY "p15, 0, %0,  c7,  c5, 6"

#define FREG_CP15_INVAL_DC_LINE_MVA_POC "p15, 0, %0,  c7,  c6, 1" /* DCIMVAC ---  DC IVAC. Invalidate data or unified cache line by virtual address to PoC*/
#define FREG_CP15_INVAL_DC_LINE_SW "p15, 0, %0,  c7,  c6, 2"      /* DCISW */

#define FREG_CP15_VA_TO_PA_CURRENT_0 "p15, 0, %0,  c7,  c8, 0"
#define FREG_CP15_VA_TO_PA_CURRENT_1 "p15, 0, %0,  c7,  c8, 1"
#define FREG_CP15_VA_TO_PA_CURRENT_2 "p15, 0, %0,  c7,  c8, 2"
#define FREG_CP15_VA_TO_PA_CURRENT_3 "p15, 0, %0,  c7,  c8, 3"

#define FREG_CP15_VA_TO_PA_OTHER_0 "p15, 0, %0,  c7,  c8, 4"
#define FREG_CP15_VA_TO_PA_OTHER_1 "p15, 0, %0,  c7,  c8, 5"
#define FREG_CP15_VA_TO_PA_OTHER_2 "p15, 0, %0,  c7,  c8, 6"
#define FREG_CP15_VA_TO_PA_OTHER_3 "p15, 0, %0,  c7,  c8, 7"

#define FREG_CP15_CLEAN_DC_LINE_MVA_POC "p15, 0, %0,  c7, c10, 1" /* DCCMVAC --- DC CVAC. Clean data or unified cache line by virtual address to PoC */
#define FREG_CP15_CLEAN_DC_LINE_SW "p15, 0, %0,  c7, c10, 2"

/* C0 Register defines */
#define FREG_CP15_MAIN_ID "p15, 0, %0,  c0,  c0, 0"
#define FREG_CP15_CACHE_TYPE "p15, 0, %0,  c0,  c0, 1"
#define FREG_CP15_TCM_TYPE "p15, 0, %0,  c0,  c0, 2"
#define FREG_CP15_TLB_TYPE "p15, 0, %0,  c0,  c0, 3"
#define FREG_CP15_MULTI_PROC_AFFINITY "p15, 0, %0,  c0,  c0, 5"

#define FREG_CP15_PROC_FEATURE_0 "p15, 0, %0,  c0,  c1, 0"
#define FREG_CP15_PROC_FEATURE_1 "p15, 0, %0,  c0,  c1, 1"
#define FREG_CP15_DEBUG_FEATURE_0 "p15, 0, %0,  c0,  c1, 2"
#define FREG_CP15_MEMORY_FEATURE_0 "p15, 0, %0,  c0,  c1, 4"
#define FREG_CP15_MEMORY_FEATURE_1 "p15, 0, %0,  c0,  c1, 5"
#define FREG_CP15_MEMORY_FEATURE_2 "p15, 0, %0,  c0,  c1, 6"
#define FREG_CP15_MEMORY_FEATURE_3 "p15, 0, %0,  c0,  c1, 7"

#define FREG_CP15_INST_FEATURE_0 "p15, 0, %0,  c0,  c2, 0"
#define FREG_CP15_INST_FEATURE_1 "p15, 0, %0,  c0,  c2, 1"
#define FREG_CP15_INST_FEATURE_2 "p15, 0, %0,  c0,  c2, 2"
#define FREG_CP15_INST_FEATURE_3 "p15, 0, %0,  c0,  c2, 3"
#define FREG_CP15_INST_FEATURE_4 "p15, 0, %0,  c0,  c2, 4"

#define FREG_CP15_CACHE_SIZE_ID "p15, 1, %0,  c0,  c0, 0"
#define FREG_CP15_CACHE_LEVEL_ID "p15, 1, %0,  c0,  c0, 1"
#define FREG_CP15_AUXILARY_ID "p15, 1, %0,  c0,  c0, 7"

#define FREG_CP15_CACHE_SIZE_SEL "p15, 2, %0,  c0,  c0, 0" /* CSSELR Selects the current Cache Size ID Register, CCSIDR, by specifying the required cache level and the 
cache type (either instruction or data cache). */

/* C1 Register Defines */
#define FREG_CP15_SYS_CONTROL "p15, 0, %0,  c1,  c0, 0"
#define FREG_CP15_AUX_CONTROL "p15, 0, %0,  c1,  c0, 1"
#define FREG_CP15_CP_ACCESS_CONTROL "p15, 0, %0,  c1,  c0, 2"

#define FREG_CP15_SECURE_CONFIG "p15, 0, %0,  c1,  c1, 0"
#define FREG_CP15_SECURE_DEBUG_ENABLE "p15, 0, %0,  c1,  c1, 1"
#define FREG_CP15_NS_ACCESS_CONTROL "p15, 0, %0,  c1,  c1, 2"
#define FREG_CP15_VIRTUAL_CONTROL "p15, 0, %0,  c1,  c1, 3"

/* C7 Register Defines */

#define FREG_CP15_BPIALL          "p15, 0, %0,  c7,  c5, 6"
#define FREG_CP15_INVAL_IC_POU_IS "p15, 0, %0,  c7,  c1, 0"
#define FREG_CP15_INVAL_BRANCH_ARRAY_IS "p15, 0, %0,  c7,  c1, 6"

#define FREG_CP15_PHYS_ADDR "p15, 0, %0,  c7,  c4, 0"

#define FREG_CP15_INVAL_IC_POU "p15, 0, %0,  c7,  c5, 0"
#define FREG_CP15_INVAL_IC_LINE_MVA_POU "p15, 0, %0,  c7,  c5, 1" /* ICIMVAU --- IC IVAU. --- Invalidate instruction cache line by virtual address to PoU  */

#define FREG_CONTROL_DCACHE_BIT (0x00000001U << 2U)
#define FREG_CONTROL_ICACHE_BIT (0x00000001U << 12U)


/* C8 Register Defines */
#define FREG_CP15_TLBIALL   "p15, 0, %0,  c8,  c7, 0"  


/* DBGDSCR Register Definitions */
#define DBGDSCR_MOE_Pos			(2U)
#define DBGDSCR_MOE_Msk			(0xFUL << DBGDSCR_MOE_Pos)

#define DBGDSCR_MOE_HALT_REQUEST	(0)
#define DBGDSCR_MOE_BREAKPOINT		(1)
#define DBGDSCR_MOE_ASYNC_WATCHPOINT	(2)
#define DBGDSCR_MOE_BKPT_INSTRUCTION	(3)
#define DBGDSCR_MOE_EXT_DEBUG_REQUEST	(4)
#define DBGDSCR_MOE_VECTOR_CATCH	(5)
#define DBGDSCR_MOE_OS_UNLOCK_CATCH	(8)
#define DBGDSCR_MOE_SYNC_WATCHPOINT	(10)

/* FSR Register Definitions */
#define FSR_FS_BACKGROUND_FAULT		(0)
#define FSR_FS_ALIGNMENT_FAULT		(1)
#define FSR_FS_DEBUG_EVENT		    (2)
#define FSR_FS_ACCESS_FLAG_FAULT_1ST (3) /* 0b00011 */
#define FSR_FS_ACCESS_FLAG_FAULT_2ND (4) /* 0b00110 */
#define FSR_FS_TRANSLATION_FAULT_1ST (5) /* 0b00101 */
#define FSR_FS_TRANSLATION_FAULT_2ND (7) /* 0b00111 */
#define FSR_FS_SYNC_EXTERNAL_ABORT	(8)
#define FSR_FS_PERMISSION_FAULT		(13)
#define FSR_FS_ASYNC_EXTERNAL_ABORT	(22)
#define FSR_FS_ASYNC_PARITY_ERROR	(24)
#define FSR_FS_SYNC_PARITY_ERROR	(25)

unsigned long CpuGetSmpId(void);
void CpuMmuDisable(void);
void CpuMmuEnable(void);
void CpuTlbSet(volatile unsigned long *);
void CpuDcacheCleanFlush(void);
void CpuIcacheFlush(void);
void CpuVectorSetBase(unsigned int addr);

void CpuDcacheDisable();
void CpuIcacheDisable();
void CpuIcacheEnable();
void CpuDcacheEnable();

s32 Cp15GetCpuId();
void Cp15SetVectorBase(unsigned int addr);


#endif /* BSP_ARCH_ARMV8_AARCH32_CP15 */