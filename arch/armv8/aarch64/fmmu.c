/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: fmmu.c
 * Created Date: 2022-02-10 14:53:41
 * Last Modified: 2024-08-14 14:25:35
 * Description:  This file provides APIs for enabling/disabling MMU and setting the memory
 * attributes for sections, in the MMU translation table.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe     2021/7/3     first release
 * 1.1   huanghe     2024/06/06   add support for 4K granule size
 * 1.2   huanghe     2024/7/24    add mmu init for secondary cpu
 * 1.3   zhangyan   2024/08/15    fix misra_c_2012_rule_10_5/10_3
 */

#include "faarch.h"
#include "fcache.h"
#include <sys/errno.h>
#include "ftypes.h"
#include "fassert.h"
#include "fmmu.h"
#include "fkernel.h"
#include "fl3cache.h"
#include <stdlib.h>

/**************************** Type Definitions *******************************/
extern const struct ArmMmuConfig code_mmu_config ;
/***************** Macros (Inline Functions) Definitions *********************/

#ifndef CONFIG_MMU_PAGE_SIZE
#define CONFIG_MMU_PAGE_SIZE 0x1000
#endif

#define MT_TYPE_MASK 0x7U
#define MT_TYPE(attr) (attr & MT_TYPE_MASK)

/* memory attributes */
#define MEMORY_ATTRIBUTES ((0x00 << (MT_DEVICE_NGNRNE * 8)) | \
                           (0x04 << (MT_DEVICE_NGNRE * 8)) |  \
                           (0x0c << (MT_DEVICE_GRE * 8)) |    \
                           (0x44 << (MT_NORMAL_NC * 8)) |     \
                           (0xffUL << (MT_NORMAL * 8)) |      \
                           (0xbbUL << (MT_NORMAL_WT * 8)))

/*
 * PTE descriptor can be Block descriptor or Table descriptor
 * or Page descriptor.
 */
#define PTE_DESC_TYPE_MASK 3U
#define PTE_BLOCK_DESC 1U
#define PTE_TABLE_DESC 3U
#define PTE_PAGE_DESC 3U
#define PTE_INVALID_DESC 0U


/*
 * Block and Page descriptor attributes fields
 */
#define PTE_BLOCK_DESC_MEMTYPE(x) (x << 2)
#define PTE_BLOCK_DESC_NS (1ULL << 5)
#define PTE_BLOCK_DESC_AP_ELx (1ULL << 6)
#define PTE_BLOCK_DESC_AP_EL_HIGHER (0ULL << 6)
#define PTE_BLOCK_DESC_AP_RO (1ULL << 7)
#define PTE_BLOCK_DESC_AP_RW (0ULL << 7)
#define PTE_BLOCK_DESC_NON_SHARE (0ULL << 8)
#define PTE_BLOCK_DESC_OUTER_SHARE (2ULL << 8)
#define PTE_BLOCK_DESC_INNER_SHARE (3ULL << 8)
#define PTE_BLOCK_DESC_AF (1ULL << 10)
#define PTE_BLOCK_DESC_NG (1ULL << 11)
#define PTE_BLOCK_DESC_PXN (1ULL << 53)
#define PTE_BLOCK_DESC_UXN (1ULL << 54)

/* KB, MB, GB */
#define KB(x) ((x) << 10)
#define MB(x) (KB(x) << 10)
#define GB(x) (MB(x) << 10)




/*
 * 48-bit address with 4KB granule size:
 *
 * +------------+------------+------------+------------+-----------+
 * | VA [47:39] | VA [38:30] | VA [29:21] | VA [20:12] | VA [11:0] |
 * +---------------------------------------------------------------+
 * |     L0     |     L1     |     L2     |     L3     | block off |
 * +------------+------------+------------+------------+-----------+
 */

/* Only 4K granule is supported */
#define PAGE_SIZE_SHIFT 12U

/* 48-bit VA address */
#define VA_SIZE_SHIFT_MAX 48U

/* Maximum 4 XLAT table levels (L0 - L3) */
#define XLAT_LAST_LEVEL 3U

/* The VA shift of L3 depends on the granule size */
#define L3_XLAT_VA_SIZE_SHIFT PAGE_SIZE_SHIFT

/* Number of VA bits to assign to each table (9 bits) */
#define LN_XLAT_VA_SIZE_SHIFT (PAGE_SIZE_SHIFT - 3)

/* Starting bit in the VA address for each level */
#define L2_XLAT_VA_SIZE_SHIFT (L3_XLAT_VA_SIZE_SHIFT + LN_XLAT_VA_SIZE_SHIFT) /* 21 */
#define L1_XLAT_VA_SIZE_SHIFT (L2_XLAT_VA_SIZE_SHIFT + LN_XLAT_VA_SIZE_SHIFT) /* 30 */
#define L0_XLAT_VA_SIZE_SHIFT (L1_XLAT_VA_SIZE_SHIFT + LN_XLAT_VA_SIZE_SHIFT) /* 39 */

#define LEVEL_TO_VA_SIZE_SHIFT(level)           \
    (PAGE_SIZE_SHIFT + (LN_XLAT_VA_SIZE_SHIFT * \
                        (XLAT_LAST_LEVEL - (level)))) /* 12 + (9*(3-level)) */

/* Number of entries for each table (512) */
#define LN_XLAT_NUM_ENTRIES ((1U << PAGE_SIZE_SHIFT) / 8U)

/* Virtual Address Index within a given translation table level */
#define XLAT_TABLE_VA_IDX(va_addr, level) \
    ((va_addr >> LEVEL_TO_VA_SIZE_SHIFT(level)) & (LN_XLAT_NUM_ENTRIES - 1))

/*
 * Calculate the initial translation table level from CONFIG_ARM64_VA_BITS
 * For a 4 KB page size:
 *
 * (va_bits <= 21)   - base level 3
 * (22 <= va_bits <= 30) - base level 2
 * (31 <= va_bits <= 39) - base level 1
 * (40 <= va_bits <= 48) - base level 0
 */
#define GET_BASE_XLAT_LEVEL(va_bits)          \
    ((va_bits > L0_XLAT_VA_SIZE_SHIFT)   ? 0U \
     : (va_bits > L1_XLAT_VA_SIZE_SHIFT) ? 1U \
     : (va_bits > L2_XLAT_VA_SIZE_SHIFT) ? 2U \
     : 3U)

/* Level for the base XLAT */
#define BASE_XLAT_LEVEL GET_BASE_XLAT_LEVEL(CONFIG_ARM64_VA_BITS)

#if (CONFIG_ARM64_PA_BITS == 48)
    #define TCR_PS_BITS TCR_PS_BITS_256TB
#elif (CONFIG_ARM64_PA_BITS == 44)
    #define TCR_PS_BITS TCR_PS_BITS_16TB
#elif (CONFIG_ARM64_PA_BITS == 42)
    #define TCR_PS_BITS TCR_PS_BITS_4TB
#elif (CONFIG_ARM64_PA_BITS == 40)
    #define TCR_PS_BITS TCR_PS_BITS_1TB
#elif (CONFIG_ARM64_PA_BITS == 36)
    #define TCR_PS_BITS TCR_PS_BITS_64GB
#else
    #define TCR_PS_BITS TCR_PS_BITS_4GB
#endif

/* Upper and lower attributes mask for page/block descriptor */
#define DESC_ATTRS_UPPER_MASK GENMASK_ULL(63, 51)
#define DESC_ATTRS_LOWER_MASK GENMASK_ULL(11, 2)

#define DESC_ATTRS_MASK (DESC_ATTRS_UPPER_MASK | DESC_ATTRS_LOWER_MASK)

#define SCTLR_M_BIT BIT(0)
#define SCTLR_A_BIT BIT(1)
#define SCTLR_C_BIT BIT(2)
#define SCTLR_SA_BIT BIT(3)
#define SCTLR_I_BIT BIT(12)

/*
 * TCR definitions.
 */
#define TCR_EL1_IPS_SHIFT 32U
#define TCR_EL2_PS_SHIFT 16U
#define TCR_EL3_PS_SHIFT 16U

#define TCR_T0SZ_SHIFT 0U
#define TCR_T0SZ(x) ((64 - (x)) << TCR_T0SZ_SHIFT)

#define TCR_IRGN_NC (0ULL << 8)
#define TCR_IRGN_WBWA (1ULL << 8)
#define TCR_IRGN_WT (2ULL << 8)
#define TCR_IRGN_WBNWA (3ULL << 8)
#define TCR_IRGN_MASK (3ULL << 8)
#define TCR_ORGN_NC (0ULL << 10)
#define TCR_ORGN_WBWA (1ULL << 10)
#define TCR_ORGN_WT (2ULL << 10)
#define TCR_ORGN_WBNWA (3ULL << 10)
#define TCR_ORGN_MASK (3ULL << 10)
#define TCR_SHARED_NON (0ULL << 12)
#define TCR_SHARED_OUTER (2ULL << 12)
#define TCR_SHARED_INNER (3ULL << 12)
#define TCR_TG0_4K (0ULL << 14)
#define TCR_TG0_64K (1ULL << 14)
#define TCR_TG0_16K (2ULL << 14)
#define TCR_EPD1_DISABLE (1ULL << 23)

#define TCR_PS_BITS_4GB 0x0ULL
#define TCR_PS_BITS_64GB 0x1ULL
#define TCR_PS_BITS_1TB 0x2ULL
#define TCR_PS_BITS_4TB 0x3ULL
#define TCR_PS_BITS_16TB 0x4ULL
#define TCR_PS_BITS_256TB 0x5ULL

/*
 * Caching mode definitions. These are mutually exclusive.
 */

/** No caching. Most drivers want this. */
#define K_MEM_CACHE_NONE 2

/** Write-through caching. Used by certain drivers. */
#define K_MEM_CACHE_WT 1

/** Full write-back caching. Any RAM mapped wants this. */
#define K_MEM_CACHE_WB 0

/** Reserved bits for cache modes in k_map() flags argument */
#define K_MEM_CACHE_MASK (BIT(3) - 1)

/*
 * Region permission attributes. Default is read-only, no user, no exec
 */

/** Region will have read/write access (and not read-only) */
#define K_MEM_PERM_RW BIT(3)

/** Region will be executable (normally forbidden) */
#define K_MEM_PERM_EXEC BIT(4)

/** Region will be accessible to user mode (normally supervisor-only) */
#define K_MEM_PERM_USER BIT(5)

/************************** Constant Definitions *****************************/

/************************** Variable Definitions *****************************/
struct MappingInfo {
    uintptr start_virt;
    uintptr end_virt;
    uintptr start_phys;
    uintptr end_phys;
    fsize_t size;
    u64 attrs;
    fsize_t count;
};

static char formatted_attr_str[300] ;
static struct MappingInfo all_mappings[CONFIG_MAX_XLAT_TABLES * LN_XLAT_NUM_ENTRIES];
static fsize_t map_num = 0 ;

static u64 xlat_tables[CONFIG_MAX_XLAT_TABLES * LN_XLAT_NUM_ENTRIES] __aligned(LN_XLAT_NUM_ENTRIES *sizeof(u64));
static u16 xlat_use_count[CONFIG_MAX_XLAT_TABLES];
static struct MappingInfo compressed_mappings[1000];

/************************** Function Prototypes ******************************/
extern void AsmInvalidateTlbAll();
/* Returns a reference to a free table */
static u64 *NewTable(void)
{
    u32 i;

    /* Look for a free table. */
    for (i = 0U; i < CONFIG_MAX_XLAT_TABLES; i++)
    {
        if (xlat_use_count[i] == 0U)
        {
            xlat_use_count[i] = 1U;
            return &xlat_tables[i * LN_XLAT_NUM_ENTRIES];
        }
    }

    MMU_DEBUG("CONFIG_MAX_XLAT_TABLES, too small");
    return NULL;
}

static inline u32 TableIndex(u64 *pte)
{
    u32 i = (pte - xlat_tables) / LN_XLAT_NUM_ENTRIES;

    FASSERT_MSG(i < CONFIG_MAX_XLAT_TABLES, "table %p out of range", pte);
    return i;
}

/* Makes a table free for reuse. */
static void FreeTable(u64 *table)
{
    u32 i = TableIndex(table);

    MMU_DEBUG("freeing table [%d]%x\r\n", i, table);
    FASSERT_MSG(xlat_use_count[i] == 2U, "table still in use");
    xlat_use_count[i] = 0U;
}


static inline boolean FMmuBlcokAligned(u64 desc, u32 level_size)
{
	u64 mask = GENMASK_ULL(47, PAGE_SIZE_SHIFT);
	boolean aligned = (((desc & mask) & (level_size - 1)) == 0) ? TRUE : FALSE;

	if (!aligned) {
		MMU_DEBUG("misaligned desc 0x%016llx for block size 0x%x\n",
			  desc, level_size);
	}

	return aligned;
}


/* Adjusts usage count and returns current count. */
static int TableUsage(u64 *table, int adjustment)
{
    u32 i = TableIndex(table);
    
    xlat_use_count[i] += adjustment;

    FASSERT_MSG(xlat_use_count[i] > 0, "usage count underflow");
    return xlat_use_count[i];
}

static inline int IsTableUnused(u64 *table)
{
    return TableUsage(table, 0) == 2;
}

static inline int IsFreeDesc(u64 desc)
{
    return (desc & PTE_DESC_TYPE_MASK) == PTE_INVALID_DESC;
}

static inline int IsTableDesc(u64 desc, u32 level)
{
    return (level != XLAT_LAST_LEVEL) &&
           (desc & PTE_DESC_TYPE_MASK) == PTE_TABLE_DESC;
}

static inline int IsBlockDesc(u64 desc)
{
    return (desc & PTE_DESC_TYPE_MASK) == PTE_BLOCK_DESC;
}

static inline u64 *PteDescTable(u64 desc)
{
    u64 address = desc & GENMASK_ULL(47, PAGE_SIZE_SHIFT);

    return (u64 *)address;
}

static inline int IsDescSuperset(u64 desc1, u64 desc2,
                                 u32 level)
{
    u64 mask = DESC_ATTRS_MASK | GENMASK_ULL(47, LEVEL_TO_VA_SIZE_SHIFT(level));

    return (desc1 & mask) == (desc2 & mask);
}


static void DebugShowPte(u64 *pte, u32 level)
{
#if defined(DUMP_PTE)
    MMU_DEBUG("%d ", level);
    MMU_DEBUG("%.*s", level * 2U, ". . . ");
    MMU_DEBUG("[%d]%x: ", TableIndex(pte), pte);

    if (IsFreeDesc(*pte))
    {
        MMU_DEBUG("---\r\n");
        return;
    }

    if (IsTableDesc(*pte, level))
    {
        u64 *table = PteDescTable(*pte);

        MMU_DEBUG("[Table] [%d]%x\r\n", TableIndex(table), table);
        return;
    }

    if (IsBlockDesc(*pte))
    {
        MMU_DEBUG("[Block] ");
    }
    else
    {
        MMU_DEBUG("[Page] ");
    }

    uint8_t mem_type = (*pte >> 2) & MT_TYPE_MASK;

    MMU_DEBUG((mem_type == MT_NORMAL) ? "MEM" : ((mem_type == MT_NORMAL_NC) ? "NC" : "DEV"));
    MMU_DEBUG((*pte & PTE_BLOCK_DESC_AP_RO) ? "-RO" : "-RW");
    MMU_DEBUG((*pte & PTE_BLOCK_DESC_NS) ? "-NS" : "-S");
    MMU_DEBUG((*pte & PTE_BLOCK_DESC_AP_ELx) ? "-ELx" : "-ELh");
    MMU_DEBUG((*pte & PTE_BLOCK_DESC_PXN) ? "-PXN" : "-PX");
    MMU_DEBUG((*pte & PTE_BLOCK_DESC_UXN) ? "-UXN" : "-UX");
    MMU_DEBUG("\r\n");
#endif
    return;
}

static void SetPteTableDesc(u64 *pte, u64 *table, u32 level)
{
    /* Point pte to new table */
    *pte = PTE_TABLE_DESC | (u64)table;
    DebugShowPte(pte, level);
}

static void SetPteBlockDesc(u64 *pte, u64 desc, u32 level)
{
    if (desc)
    {
        desc |= (level == XLAT_LAST_LEVEL) ? PTE_PAGE_DESC : PTE_BLOCK_DESC;
    }
    *pte = desc;
    DebugShowPte(pte, level);
}

static u64 *ExpandToTable(u64 *pte, u32 level)
{
    u64 *table;

    FASSERT_MSG(level < XLAT_LAST_LEVEL, "can't expand last level");

    table = NewTable();
    if (!table)
    {
        return NULL;
    }

    if (!IsFreeDesc(*pte))
    {
        /*
         * If entry at current level was already populated
         * then we need to reflect that in the new table.
         */
        u64 desc = *pte;
        u32 i, stride_shift;

        MMU_DEBUG("expanding PTE 0x%016llx into table [%d]%x\r\n",
                  desc, TableIndex(table), table);
        FASSERT_MSG(IsBlockDesc(desc), "desc is not vaild for expansion");

        if (level + 1 == XLAT_LAST_LEVEL)
        {
            desc |= PTE_PAGE_DESC;
        }

        stride_shift = LEVEL_TO_VA_SIZE_SHIFT(level + 1);
        for (i = 0U; i < LN_XLAT_NUM_ENTRIES; i++)
        {
            table[i] = desc | (i << stride_shift);
        }
        TableUsage(table, LN_XLAT_NUM_ENTRIES);
    }
    else
    {
        /*
         * Adjust usage count for parent table's entry
         * that will no longer be free.
         */
        TableUsage(pte, 1);
    }

    /* Link the new table in place of the pte it replaces */
    SetPteTableDesc(pte, table, level);
    TableUsage(table, 1);

    return table;
}


static int SetMapping(struct ArmMmuPtables *ptables,
                      uintptr virt, fsize_t size,
                      u64 desc, boolean may_overwrite)
{
    u64 *pte, *ptes[XLAT_LAST_LEVEL + 1];
    u64 level_size;
    u64 *table = ptables->base_xlat_table;
    u32 level = BASE_XLAT_LEVEL;
    int ret = 0;

    while (size)
    {
        FASSERT_MSG(level <= XLAT_LAST_LEVEL,
                    "max translation table level exceeded\r\n");

        /* Locate PTE for given virtual address and page table level */
        pte = &table[XLAT_TABLE_VA_IDX(virt, level)];
        ptes[level] = pte;
        
        if (IsTableDesc(*pte, level))
        {
            /* Move to the next translation table level */
            level ++ ;
            table = PteDescTable(*pte);
            continue;
        }
        
        if (!may_overwrite && !IsFreeDesc(*pte))
        {
            /* the entry is already allocated */
            MMU_DEBUG("entry already in use: "
                      "level %d pte %x *pte 0x%016llx",
                      level, pte, *pte);
            ret = -EBUSY;
            break;
        }

        level_size = 1ULL << LEVEL_TO_VA_SIZE_SHIFT(level);

        if (IsDescSuperset(*pte, desc, level))
        {
            /* This block already covers our range */
            level_size -= (virt & (level_size - 1));
            if (level_size > size)
            {
                level_size = size;
            }
            goto move_on;
        }

        if ((size < level_size) || (virt & (level_size - 1)) ||
        !FMmuBlcokAligned(desc, level_size)) /* Block table must be aligned */
        {

            /* Range doesn't fit, create subtable */
            table = ExpandToTable(pte, level);
            if (!table)
            {
                ret = -ENOMEM;
                break;
            }
            level++;
            continue;
        }

        /* Adjust usage count for corresponding table */
        if (IsFreeDesc(*pte))
        {
            TableUsage(pte, 1);
        }

        if (!desc)
        {
            TableUsage(pte, -1);
        }

        /* Create (or erase) block/page descriptor */
        SetPteBlockDesc(pte, desc, level);

        /* recursively free unused tables if any */
        while (level != BASE_XLAT_LEVEL &&
               IsTableUnused(pte))
        {
            FreeTable(pte);
            pte = ptes[--level];
            SetPteBlockDesc(pte, 0, level);
            TableUsage(pte, -1);
        }
        
move_on:
        virt += level_size;
        desc += desc ? level_size : 0;
        size -= level_size;

        /* Range is mapped, start again for next range */
        table = ptables->base_xlat_table;
        level = BASE_XLAT_LEVEL;
        MMU_DEBUG("virt %p \r\n", virt);
    }

    return ret;
}

static u64 GetRegionDesc(u32 attrs)
{
    u32 mem_type;
    u64 desc = 0U;

    /* NS bit for security memory access from secure state */
    desc |= (attrs & MT_NS) ? PTE_BLOCK_DESC_NS : 0;

    /*
     * AP bits for EL0 / ELh Data access permission
     *
     *   AP[2:1]   ELh  EL0
     * +--------------------+
     *     00      RW   NA
     *     01      RW   RW
     *     10      RO   NA
     *     11      RO   RO
     */

    /* AP bits for Data access permission */
    desc |= (attrs & MT_RW) ? PTE_BLOCK_DESC_AP_RW : PTE_BLOCK_DESC_AP_RO;

    /* Mirror permissions to EL0 */
    desc |= (attrs & MT_RW_AP_ELX) ? PTE_BLOCK_DESC_AP_ELx : PTE_BLOCK_DESC_AP_EL_HIGHER;

    /* the access flag */
    desc |= PTE_BLOCK_DESC_AF;

    /* memory attribute index field */
    mem_type = MT_TYPE(attrs);
    desc |= PTE_BLOCK_DESC_MEMTYPE(mem_type);

    switch (mem_type)
    {
        case MT_DEVICE_NGNRNE:
        case MT_DEVICE_NGNRE:
        case MT_DEVICE_GRE:
            /* Access to Device memory and non-cacheable memory are coherent
             * for all observers in the system and are treated as
             * Outer shareable, so, for these 2 types of memory,
             * it is not strictly needed to set shareability field
             */
            desc |= PTE_BLOCK_DESC_OUTER_SHARE;
            /* Map device memory as execute-never */
            desc |= PTE_BLOCK_DESC_PXN;
            desc |= PTE_BLOCK_DESC_UXN;
            break;
        case MT_NORMAL_NC:
        case MT_NORMAL:
            /* Make Normal RW memory as execute never */
            if ((attrs & MT_RW) && (attrs & MT_P_EXECUTE_NEVER))
            {
                desc |= PTE_BLOCK_DESC_PXN;
            }

            if (((attrs & MT_RW) && (attrs & MT_RW_AP_ELX)) ||
                (attrs & MT_U_EXECUTE_NEVER))
            {
                desc |= PTE_BLOCK_DESC_UXN;
            }

            if (mem_type == MT_NORMAL)
            {
                desc |= PTE_BLOCK_DESC_INNER_SHARE;
            }
            else
            {
                desc |= PTE_BLOCK_DESC_OUTER_SHARE;
            }
    }

    return desc;
}



static int AddMap(struct ArmMmuPtables *ptables, const char *name,
                  uintptr phys, uintptr virt, fsize_t size, u32 attrs)
{
    u64 desc = GetRegionDesc(attrs);
    boolean may_overwrite = ((attrs & MT_NO_OVERWRITE) == 0) ? TRUE : FALSE;

    MMU_DEBUG("mmap [%s]: virt %p phys %p size %p attr %p\r\n",
              name, virt, phys, size, desc);
    FASSERT_MSG(((virt | phys | size) & (CONFIG_MMU_PAGE_SIZE - 1)) == 0,
                "address/size are not page aligned\r\n");
    desc |= phys;
    return SetMapping(ptables, virt, size, desc, may_overwrite);
}


static int RemoveMap(struct ArmMmuPtables *ptables, const char *name,
                     uintptr virt, fsize_t size)
{
    int ret;

    MMU_DEBUG("unmmap [%s]: virt %p size %p\r\n", name, virt, size);
    FASSERT_MSG(((virt | size) & (CONFIG_MMU_PAGE_SIZE - 1)) == 0,
                "address/size are not page aligned\r\n");

    ret = SetMapping(ptables, virt, size, 0, 1);
    return ret;
}

static inline void AddArmMmuRegion(struct ArmMmuPtables *ptables,
                                   const struct ArmMmuRegion *region,
                                   u32 extra_flags)
{
    if (region->size || region->attrs)
    {
        /* MMU not yet active: must use unlocked version */
        AddMap(ptables, region->name, region->base_pa, region->base_va,
               region->size, region->attrs | extra_flags);
    }
}

static void SetupPageTables(struct ArmMmuPtables *ptables)
{
    u32 index;
    const struct ArmMmuRegion *region;
    uintptr max_va = 0, max_pa = 0;

    MMU_DEBUG("xlat tables:\r\n");
    for (index = 0U; index < CONFIG_MAX_XLAT_TABLES; index++)
    {
        MMU_DEBUG("%d: %x\r\n", index, xlat_tables + index * LN_XLAT_NUM_ENTRIES);
    }

    /* 从不同的board 中获取，内存映射表中地址范围 */
    for (index = 0U; index < mmu_config.num_regions; index++)
    {
        region = &mmu_config.mmu_regions[index];
        max_va = max(max_va, region->base_va + region->size);
        max_pa = max(max_pa, region->base_pa + region->size);
    }

    FASSERT_MSG(max_va <= (1ULL << CONFIG_ARM64_VA_BITS),
                "Maximum VA not supported\r\n");
    FASSERT_MSG(max_pa <= (1ULL << CONFIG_ARM64_PA_BITS),
                "Maximum PA not supported\r\n");

    /* setup translation table for execution regions */
    for (index = 0U; index < mmu_config.num_regions; index++)
    {
        region = &mmu_config.mmu_regions[index];
        AddArmMmuRegion(ptables, region, 0);
    }

    /* setup translation table for kernel regions */
    for(index = 0U ;index < code_mmu_config.num_regions ;index++)
    {
        region = &code_mmu_config.mmu_regions[index];
        AddArmMmuRegion(ptables, region, 0);
    }

    AsmInvalidateTlbAll();
}

/* Translation table control register settings */
u64 GetTcr(int el)
{
    u64 tcr;
    u64 va_bits = CONFIG_ARM64_VA_BITS;
    u64 tcr_ps_bits;

    tcr_ps_bits = TCR_PS_BITS;

    if (el == 1)
    {
        tcr = (tcr_ps_bits << TCR_EL1_IPS_SHIFT);
        /*
         * TCR_EL1.EPD1: Disable translation table walk for addresses
         * that are translated using TTBR1_EL1.
         */
        tcr |= TCR_EPD1_DISABLE;
    }
    else
    {
        tcr = (tcr_ps_bits << TCR_EL3_PS_SHIFT);
    }

    tcr |= TCR_T0SZ(va_bits);
    /*
     * Translation table walk is cacheable, inner/outer WBWA and
     * inner shareable
     */
    tcr |= TCR_TG0_4K | TCR_SHARED_INNER | TCR_ORGN_WBWA | TCR_IRGN_WBWA;

    return tcr;
}

static void EnableMmuEl1(struct ArmMmuPtables *ptables, u32 flags)
{

    /* Set MAIR, TCR and TBBR registers */
    __asm__ volatile("msr mair_el1, %0"
                     :
                     : "r"(MEMORY_ATTRIBUTES)
                     : "memory", "cc");
    __asm__ volatile("msr tcr_el1, %0"
                     :
                     : "r"(GetTcr(1))
                     : "memory", "cc");
    __asm__ volatile("msr ttbr0_el1, %0"
                     :
                     : "r"((u64)ptables->base_xlat_table)
                     : "memory", "cc");

    /* Ensure these changes are seen before MMU is enabled */
    ISB();

    /* Invalidate all data caches before enable them */
    FCacheDCacheInvalidate();

    /* Ensure the MMU enable takes effect immediately */
    ISB();

    MMU_DEBUG("MMU enabled with dcache\r\n");
}

/* ARM MMU Driver Initial Setup */

struct ArmMmuPtables kernel_ptables;

_WEAK void FCacheL3CacheFlush(void)
{
    return;
}
_WEAK void FCacheL3CacheDisable(void)
{
    return;
}
/**
 * @name: MmuInit
 * @msg:  This function provides the default configuration mechanism for the Memory
 * Management Unit (MMU)
 * @return {*}
 */
void MmuInit(void)
{
    u32 flags = 0U;
    u64 val = 0U;

    /* 增加粒度判断 */
    val = AARCH64_READ_SYSREG(ID_AA64MMFR0_EL1);


    FASSERT_MSG((CONFIG_MMU_PAGE_SIZE == KB(4)) && (!(val & ID_AA64MMFR0_EL1_4K_NO_SURPOORT)),
                "Only 4K page size is supported\r\n");

    /* Current MMU code supports only EL1 */
    val = AARCH64_READ_SYSREG(CurrentEL);

    FASSERT_MSG(GET_EL(val) == MODE_EL1, "Exception level not EL1, MMU not enabled!\n");

    /* Ensure that MMU is already not enabled */
    val = AARCH64_READ_SYSREG(sctlr_el1);
    FASSERT_MSG((val & SCTLR_ELx_M) == 0, "MMU is already enabled\n");
    
    kernel_ptables.base_xlat_table = NewTable();
    SetupPageTables(&kernel_ptables);

#ifdef CONFIG_DISABLE_L3CACHE
    FCacheL3CacheDisable();
#else
    FCacheL3CacheFlush() ;
#endif

    /* Enable MMU */
    /* currently only EL1 is supported */
    EnableMmuEl1(&kernel_ptables, flags);
}

static int ArchMemMap(uintptr virt, uintptr phys, fsize_t size, u32 flags)
{
    int ret = AddMap(&kernel_ptables, "dynamic", phys, virt, size, flags);
    if (ret)
    {
        return ret;
    }
    else
    {
        AsmInvalidateTlbAll();
    }

    return 0 ;
}

static fsize_t MemRegionAlign(uintptr *aligned_addr, fsize_t *aligned_size,
                              uintptr addr, fsize_t size, fsize_t align)
{
    fsize_t addr_offset;

    *aligned_addr = rounddown(addr, align) ;
    addr_offset   = addr - *aligned_addr  ;
    *aligned_size = roundup(size +, align);

    return addr_offset;
}

/**
 * @name: FSetTlbAttributes
 * @msg:  This function sets the memory attributes for a section
 * @param {uintptr} addr is 32-bit address for which the attributes need to be set.
 * @param {fsize_t} size of the mapped memory region in bytes
 * @param {u32} attrib or the specified memory region. fmmu.h contains commonly used memory attributes definitions which can be
 *          utilized for this function.
 * @return {*}
 */
void FSetTlbAttributes(uintptr addr, fsize_t size, u32 attrib)
{
    uintptr_t aligned_phys;
    fsize_t aligned_size;
    MemRegionAlign(&aligned_phys, &aligned_size,
                   addr, size, CONFIG_MMU_PAGE_SIZE);

    FASSERT_MSG(aligned_size != 0U, "0-length mapping at 0x%lx", aligned_phys);
    FASSERT_MSG(aligned_phys < (aligned_phys + (aligned_size - 1)),
                "wraparound for physical address 0x%lx (size %zu)",
                aligned_phys, aligned_size);

    MMU_DEBUG("addr %p,size %d,aligned_phys %p,aligned_size %d \r\n", addr, size, aligned_phys, aligned_size);

    ArchMemMap(aligned_phys, aligned_phys, aligned_size, attrib);
}


/**
 * @name: FMemMap
 * @msg: 映射虚拟地址到物理地址，设置内存属性。
 * @return {int}: 成功返回 0；失败返回错误代码。
 * @note:
 * 此函数负责将指定的虚拟地址范围映射到物理地址范围，并根据传入的标志设置内存属性。
 * 该函数会检查地址和大小是否对齐，确保它们满足页面大小的要求。
 * 
 * @param {uintptr} virt: 要映射的虚拟地址起始位置。
 * @param {uintptr} phys: 要映射的物理地址起始位置。
 * @param {fsize_t} size: 要映射的内存区域大小，单位为字节。
 * @param {u32} flags: 用于设置内存属性的标志。
 * 
 * 详细描述:
 * - 该函数首先检查虚拟地址、物理地址和大小是否都按照页面大小对齐。如果不对齐，会触发断言失败。
 * - 确保映射大小大于零，且虚拟地址和物理地址在合法范围内。
 * - 调用 `ArchMemMap` 函数执行实际的内存映射操作。
 * 
 * 例外:
 * - 如果任何参数不满足对齐要求，会触发断言失败，终止程序执行。
 * - 如果内存映射操作失败，`ArchMemMap` 函数会返回相应的错误代码。
 */
int FMmuMap(uintptr virt ,uintptr phys, fsize_t size, u32 flags)
{
    /* 检查地址对齐 */
    FASSERT((virt & (CONFIG_MMU_PAGE_SIZE - 1)) == 0) ;
    FASSERT((phys & (CONFIG_MMU_PAGE_SIZE - 1)) == 0) ;
    FASSERT((size & (CONFIG_MMU_PAGE_SIZE - 1)) == 0) ;
    FASSERT(size > 0) ;
    FASSERT(virt < (1ULL << CONFIG_ARM64_VA_BITS)) ;
    FASSERT(phys < (1ULL << CONFIG_ARM64_PA_BITS)) ;
    
    return ArchMemMap(virt, phys, size, flags) ;
}


/**
 * @name: 
 * @msg: 
 * @return {*}
 * @note: 
 * @param {uintptr} virt
 * @param {uintptr} phys
 * @param {fsize_t} size
 */
int FMmuUnMap(uintptr virt , fsize_t size)
{
    int ret ;
    /* 检查地址对齐 */
    FASSERT((virt & (CONFIG_MMU_PAGE_SIZE - 1)) == 0) ;
    FASSERT((size & (CONFIG_MMU_PAGE_SIZE - 1)) == 0) ;
    FASSERT(size > 0) ;
    FASSERT(virt < (1ULL << CONFIG_ARM64_VA_BITS)) ;

    ret = RemoveMap(&kernel_ptables, "dynamic", (uintptr)virt, size);

    if (ret)
    {
        MMU_WRNING("RemoveMap() returned %d", ret);
        return ret;
    }
    else
    {
        AsmInvalidateTlbAll();
    }
    return 0 ;
}



int ArchPagePhysGet(uintptr virt, uintptr *phys)
{
    u64 par;

    __asm__ volatile("at S1E1R, %0"
                     :
                     : "r"(virt));
    ISB();
    par = AARCH64_READ_SYSREG(PAR_EL1);

    if (par & BIT(0))
    {
        return -EFAULT;
    }

    if (phys)
    {
        *phys = par & GENMASK_ULL(47, 12);
    }
    return 0;
}





static fsize_t FMmuCompressMappingInfo(struct MappingInfo *mappings, fsize_t count, struct MappingInfo *compressed) 
{
    fsize_t compressed_count = 0;

    for (fsize_t i = 0; i < count; i++) {
        if (compressed_count == 0 || 
            mappings[i].attrs != compressed[compressed_count - 1].attrs || 
            mappings[i].size != compressed[compressed_count - 1].size ||
            mappings[i].start_phys != compressed[compressed_count - 1].end_phys + 1 ||
            mappings[i].start_virt != compressed[compressed_count - 1].end_virt + 1) {
            
            compressed[compressed_count] = mappings[i];
            compressed[compressed_count].end_virt = mappings[i].start_virt + mappings[i].size - 1;
            compressed[compressed_count].end_phys = mappings[i].start_phys + mappings[i].size - 1;
            compressed[compressed_count].count = 1;
            compressed_count++;
        } else {
            compressed[compressed_count - 1].end_virt = mappings[i].start_virt + mappings[i].size - 1;
            compressed[compressed_count - 1].end_phys = mappings[i].start_phys + mappings[i].size - 1;
            compressed[compressed_count - 1].count++;
        }
    }

    return compressed_count;
}


static void FMmuCollectMappingInfo(u64 *table, u32 level, uintptr_t va_start, struct MappingInfo *info, fsize_t *count) {
    for (fsize_t i = 0; i < LN_XLAT_NUM_ENTRIES; i++) 
    {
        u64 *pte = &table[i];
        if ((*pte & PTE_DESC_TYPE_MASK) == PTE_INVALID_DESC) 
        {
            continue;
        }

        uintptr_t va = va_start + (i << LEVEL_TO_VA_SIZE_SHIFT(level));
        if (level == XLAT_LAST_LEVEL || (*pte & PTE_DESC_TYPE_MASK) == PTE_BLOCK_DESC) 
        {
            info[*count].start_virt = va;
            info[*count].start_phys = *pte & GENMASK_ULL(47, 12);
            info[*count].size = 1ULL << LEVEL_TO_VA_SIZE_SHIFT(level);
            info[*count].attrs = *pte & ~GENMASK_ULL(47, 12); // Simplified attributes extraction
            info[*count].end_virt = va + info[*count].size - 1;
            info[*count].end_phys = info[*count].start_phys + info[*count].size - 1;
            info[*count].count = 1;
            (*count)++;
        } else if ((*pte & PTE_DESC_TYPE_MASK) == PTE_TABLE_DESC) {
            u64 *next_table = (u64 *)(*pte & GENMASK_ULL(47, 12));
            FMmuCollectMappingInfo(next_table, level + 1, va, info, count);
        }
    }
}



static void FMmuReverseSetMapping(struct MappingInfo *info, fsize_t *count) 
{
    *count = 0;
    FMmuCollectMappingInfo(xlat_tables, 0, 0, info, count);
}



static const char* FMmuFormatAttributes(u64 attrs) 
{
    const char *mem_type, *shareability, *priv_rw, *user_rw, *priv_exec, *user_exec;

    switch ((attrs >> 2) & MT_TYPE_MASK) {
        case 0: mem_type = "device nGnRnE"; break;
        case 1: mem_type = "device nGnRE"; break;
        case 2: mem_type = "device GRE"; break;
        case 3: mem_type = "normal NC"; break;
        case 4:
            if ((attrs & PTE_BLOCK_DESC_INNER_SHARE) && (attrs & PTE_BLOCK_DESC_OUTER_SHARE))
                mem_type = "write-back/read-write-allocate";
            else if (attrs & PTE_BLOCK_DESC_INNER_SHARE)
                mem_type = "write-back/no-write-allocate";
            else if (attrs & PTE_BLOCK_DESC_OUTER_SHARE)
                mem_type = "write-through/read-write-allocate";
            else
                mem_type = "write-through/no-write-allocate";
            break;
        case 5: mem_type = "normal WT"; break;
        default: mem_type = "Unknown";
    }

    // Determine shareability
    if ((attrs & (3ULL << 8)) == (2ULL << 8))
        shareability = "out";
    else if ((attrs & (3ULL << 8)) == (3ULL << 8))
        shareability = "inner";
    else
        shareability = "none";

    // Determine permissions
    priv_exec = (attrs & PTE_BLOCK_DESC_PXN) ? "xn" : "exec";
    user_exec = (attrs & PTE_BLOCK_DESC_UXN) ? "xn" : "exec";
    if ((PTE_BLOCK_DESC_AP_RO & attrs) == PTE_BLOCK_DESC_AP_RO) {
        priv_rw = "readonly";
        user_rw = "readonly";
    } else {
        priv_rw = "readwrite";
        user_rw = "readwrite";
    }
    if ((PTE_BLOCK_DESC_AP_ELx & attrs) == 0) {
        user_rw = "noaccess";
    }

    snprintf(formatted_attr_str, sizeof(formatted_attr_str),
             "P:%s U:%s P:%s U:%s no %s  %s",
             priv_rw, user_rw, priv_exec, user_exec, shareability, mem_type);

    return formatted_attr_str;
}




/**
 * @name: FMmuPrintReconstructedTables
 * @msg: 打印重构的内存映射表信息。根据 print_detailed 参数的值，此函数可以打印简略或详细的映射信息。
 * @return {void}: 此函数不返回任何值。
 * @note: 打印的信息包括虚拟地址范围、物理地址范围、安全性、尺寸、权限等。
 * @param {int} print_detailed: 控制打印的详细程度。如果为0，打印压缩后的映射信息；如果非0，打印所有映射的详细信息。
 *
 * 该函数首先调用 FMmuReverseSetMapping 以填充映射信息到全局变量 all_mappings 中。
 * 根据 print_detailed 参数的值，函数决定打印的详细级别：
 * - 如果 print_detailed == 0，调用 FMmuCompressMappingInfo 压缩映射信息，并打印压缩后的结果。
 * - 如果 print_detailed != 0，直接遍历 all_mappings 并打印每个映射的详细信息。
 * 打印的格式包括地址范围、尺寸和权限等，可用于调试或监控内存映射状态。
 */
int FMmuPrintReconstructedTables(int print_detailed)
{
    fsize_t count = 0;
    FMmuReverseSetMapping(all_mappings, &count);
    printf("address                              physical                               sec  d   size        permissions                              glb  shr  pageflags (remapped)\n\n");
    if (print_detailed == 0) {
        fsize_t compressed_count = FMmuCompressMappingInfo(all_mappings, count, compressed_mappings);

        for (fsize_t i = 0; i < compressed_count; i++) 
        {

            printf("N:%016lx--%016lx  AN:%016lx--%016lx  ns   yes  %08lx   %s (%zu entries)\n",
                compressed_mappings[i].start_virt, compressed_mappings[i].end_virt,
                compressed_mappings[i].start_phys, compressed_mappings[i].end_phys,
                compressed_mappings[i].size, FMmuFormatAttributes(compressed_mappings[i].attrs),
                compressed_mappings[i].count);
        }
    } else {
        for (fsize_t i = 0; i < count; i++) {
            printf("N:%016lx--%016lx  AN:%016lx--%016lx  ns   yes  %08lx   %s (%zu entries)\n",
                all_mappings[i].start_virt, all_mappings[i].end_virt,
                all_mappings[i].start_phys, all_mappings[i].end_phys,
                all_mappings[i].size, FMmuFormatAttributes(all_mappings[i].attrs),
                all_mappings[i].count);
        }
    }
    return 0;
}


static void FMmuMapping2Region(struct MappingInfo *mappings,struct ArmMmuRegion *mmu_region_out)
{
    mmu_region_out->attrs = 0 ;

    if(mappings->attrs & PTE_BLOCK_DESC_PXN)
    {  
        mmu_region_out->attrs |= MT_P_EXECUTE_NEVER ;
    }
    
    if( mappings->attrs & PTE_BLOCK_DESC_NS)
    {
        mmu_region_out->attrs |= MT_NS ;
    }


    if(mappings->attrs & PTE_BLOCK_DESC_UXN)
    { 
        mmu_region_out->attrs |=  MT_U_EXECUTE_NEVER ;
    }
    
    if((PTE_BLOCK_DESC_AP_RO & mappings->attrs) == PTE_BLOCK_DESC_AP_RO)
    {
        mmu_region_out->attrs |=  (MT_RO ) ;
    }
    else
    {
        mmu_region_out->attrs |=  (MT_RW ) ;
    }


    if((PTE_BLOCK_DESC_AP_ELx & mappings->attrs) == 0)
    {
        mmu_region_out->attrs |=  MT_RW_AP_EL_HIGHER ;
    }
    else
    {
        mmu_region_out->attrs |= MT_RW_AP_ELX ;
    }

    /* Region Base Physical Address */
     mmu_region_out->base_pa = mappings->start_phys;
    /* Region Base Virtual Address */
     mmu_region_out->base_va = mappings->start_virt;
    /* Region size */
     mmu_region_out->size = mappings->size;


    switch ((mappings->attrs >> 2) & MT_TYPE_MASK) {
        case 0: 
        {
            mmu_region_out->attrs |= MT_DEVICE_NGNRNE;
            break;
        }
        case 1: 
        {
            mmu_region_out->attrs |= MT_DEVICE_NGNRE;
            break;
        }
        case 2: 
        {
            mmu_region_out->attrs |= MT_DEVICE_GRE;
            break;
        }
        case 3: 
        {
            mmu_region_out->attrs |= MT_NORMAL_NC;
            break;
        }
        case 4: 
            mmu_region_out->attrs |= MT_NORMAL;
            break;
        case 5: 
        {
            mmu_region_out->attrs |= MT_NORMAL_WT;
        }
            break;
        default: ;
    }
    
}


/**
 * @name: FMmuGetMappingsByPA
 * @msg: 根据物理地址查找所有对应的内存映射，并将它们的信息输出到一个数组中。
 * @return {fsize_t}: 返回找到的映射数量。
 * @note: 此函数检索的映射数量可能受到 max_mappings 参数的限制。当找到的映射数量超过 max_mappings 时，
 *        不会继续保存更多的映射信息，但函数会继续计算总映射数量并返回。
 * @param {uintptr_t} pa: 要查询的物理地址。
 * @param {struct ArmMmuRegion*} mmu_region_out: 输出参数，一个数组，用于存储找到的映射的区域信息。
 * @param {fsize_t} max_mappings: mmu_region_out 数组可以容纳的最大映射数。
 *
 * 此函数遍历预先设定的所有映射(all_mappings)，查找所有包含指定物理地址的映射区域。
 * 对于每一个符合条件的映射，如果已经找到的映射数量少于 max_mappings，它会调用 FMmuMapping2Region
 * 函数将映射信息转换为区域信息并保存到 mmu_region_out 数组中。最终，函数返回所有符合条件的映射数量。
 */

fsize_t FMmuGetMappingsByPA(uintptr_t pa, struct ArmMmuRegion *mmu_region_out,fsize_t max_mappings) 
{
    fsize_t mapping_count = 0;

    for (fsize_t i = 0; i < map_num ; i++) 
    {
        if (pa >= all_mappings[i].start_phys && pa <= all_mappings[i].end_phys) 
        {
            if(mapping_count < max_mappings)
            {
                FMmuMapping2Region(&all_mappings[i],&mmu_region_out[mapping_count]) ;
            }
            mapping_count ++ ;
        }
    }

    return mapping_count;
}

void FMmuMapRetopology(void)
{
    FMmuReverseSetMapping(all_mappings, &map_num);
}




static int CompareMappings(const void *a, const void *b) 
{
    struct MappingInfo *infoa = (struct MappingInfo *)a;
    struct MappingInfo *infob = (struct MappingInfo *)b;
    if (infoa->start_virt < infob->start_virt) {
        return -1;
    } else if (infoa->start_virt > infob->start_virt) {
        return 1;
    } else {
        return 0;
    }
}

/**
 * @name: FMmuGetMappingByVA
 * @msg: 查找给定虚拟地址对应的内存映射区域。
 * @return {fsize_t}: 如果找到对应的映射区域，返回1；如果没有找到，返回0。
 * @note: 此函数依赖于`all_mappings`数组和`FMmuReverseSetMapping`函数来预先填充所有可能的映射。
 * @param {uintptr_t} va: 要查询的虚拟地址。
 * @param {struct ArmMmuRegion*} mmu_region_out: 指针，用于输出找到的映射区域的详细信息。
 *
 * 此函数遍历所有的映射，查找包含指定虚拟地址的映射。如果找到，使用`FMmuMappingfo2Region`函数将映射信息转换为更详细的区域信息，然后存储在`mmu_region_out`中。
 */ 


fsize_t FMmuGetMappingByVA(uintptr_t va, struct ArmMmuRegion *mmu_region_out) 
{    
    // Ensure all_mappings is sorted by start_virt
    static int is_sorted = 0;
    if (!is_sorted) {
        qsort(all_mappings, map_num, sizeof(struct MappingInfo), CompareMappings);
        is_sorted = 1;
    }

    // Perform binary search to find the mapping
    int left = 0, right = (int)(map_num - 1);
    while (left <= right) 
    {
        int mid = left + (right - left) / 2;
        struct MappingInfo *midMapping = &all_mappings[mid];
        
        if (va >= midMapping->start_virt && va <= midMapping->end_virt) {
            FMmuMapping2Region(midMapping, mmu_region_out);
            return 1;
        } else if (va < midMapping->start_virt) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    return 0;
}



static void FMmuCalculateRemainingMemorySpace(u64 *remaining_tables, u64 *remaining_space_bytes) 
{
    u64 free_entries = 0;

    for (u32 i = 0; i < CONFIG_MAX_XLAT_TABLES; i++) 
    {
        free_entries += (LN_XLAT_NUM_ENTRIES + 2 - xlat_use_count[i]); /* 此处+2 的原因为：NewTable 调用时xlat_use_count 的默认值为1 ，分配NewTable （ExpandToTable）的时候还会再次+1 */
    }

    *remaining_space_bytes = free_entries * (1ULL << PAGE_SIZE_SHIFT);
    *remaining_tables = free_entries;
}


/* mmu table usage */
/**
 * @name: DisplayMmuUsage
 * @msg: 打印当前系统内存管理单元(MMU)剩余的表和剩余的内存空间。
 * @return {void}: 此函数不返回任何值。
 * @note: 此函数依赖于`FMmuCalculateRemainingMemorySpace`来获取剩余的表和内存空间信息。
 *        输出是以控制台的形式显示，其中内存空间还被转换为兆字节(MB)单位以便阅读。
 *
 * 该函数首先调用`FMmuCalculateRemainingMemorySpace`以获取剩余的表格数量和剩余的内存空间大小，
 * 然后将这些信息打印到控制台。这可以帮助管理员或开发者快速了解系统的内存使用情况。
 */
void DisplayMmuUsage(void) 
{
    u64 remaining_tables = 0;
    u64 remaining_memory_space = 0;
    FMmuCalculateRemainingMemorySpace(&remaining_tables, &remaining_memory_space);
    printf("Remaining tables: %lu\n", remaining_tables);
    printf("Remaining memory space: %lu bytes (%lu MB)\n", remaining_memory_space, remaining_memory_space / 1024 / 1024);
}


/**
 * @name: FMmuGetAllVaByPA
 * @msg: 获取给定物理地址的所有对应虚拟地址。
 * @return {fsize_t}: 返回找到的虚拟地址数量。
 * @note: 
 * 此函数会遍历所有映射表，查找包含指定物理地址的所有映射区域，
 * 并计算每个映射区域对应的虚拟地址，返回找到的虚拟地址数量。
 * 
 * @param {uintptr_t} pa: 要查询的物理地址。
 * @param {uintptr_t} *va_out: 输出参数，存储找到的虚拟地址的数组。
 * @param {fsize_t} max_va: va_out 数组的最大容量。
 */
fsize_t FMmuGetAllVaByPA(uintptr_t pa, uintptr_t *va_out, fsize_t max_va) 
{

    fsize_t mapping_count = 0;
    for (fsize_t i = 0; i < map_num ; i++) 
    {
        if (pa >= all_mappings[i].start_phys && pa <= all_mappings[i].end_phys) 
        {
            if(mapping_count<max_va)
            {
                va_out[mapping_count] = all_mappings[i].start_virt + (pa - all_mappings[i].start_phys);
            }

            mapping_count ++ ;
        }
    }

    return mapping_count;
}



/**
 * @name: FMmuGetPAByVA
 * @msg: 获取给定虚拟地址对应的物理地址。
 * @return {fsize_t}: 成功返回 1；失败返回 0。
 * @note: 
 * 此函数会遍历所有映射表，查找包含指定虚拟地址的映射区域，
 * 并计算对应的物理地址，返回成功或失败状态。
 * 
 * @param {uintptr_t} va: 要查询的虚拟地址。
 * @param {uintptr_t} *pa_out: 输出参数，存储找到的物理地址。
 */
fsize_t FMmuGetPAByVA(uintptr_t va, uintptr_t *pa_out)
{
    struct ArmMmuRegion mmu_region;

    if (FMmuGetMappingByVA(va, &mmu_region) == 1) 
    {
        *pa_out = mmu_region.base_pa + (va - mmu_region.base_va);
        return 1; // 成功
    }

    return 0; // 没有找到对应的物理地址
}

