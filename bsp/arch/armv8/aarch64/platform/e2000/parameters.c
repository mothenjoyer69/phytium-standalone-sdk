#include "mmu.h"
#include "ft_types.h"

const struct arm_mmu_region mmu_regions[] = {
    MMU_REGION_FLAT_ENTRY("DEVICE_REGION",
                          0X00, 0x40000000,
                          MT_DEVICE_nGnRE | MT_RW | MT_NS),

    MMU_REGION_FLAT_ENTRY("PCIE_CONFIG_REGION",
                          0x40000000, 0x10000000,
                          MT_DEVICE_nGnRnE | MT_RW | MT_NS),

    MMU_REGION_FLAT_ENTRY("PCIE_REGION",
                          0x50000000, 0x30000000,
                          MT_DEVICE_nGnRE | MT_RW | MT_NS),

    MMU_REGION_FLAT_ENTRY("DDR_REGION",
                          0x80000000, 0x80000000,
                          MT_NORMAL | MT_RW | MT_NS),

    MMU_REGION_FLAT_ENTRY("PCIE_REGION",
                          0X1000000000, 0X1000000000,
                          MT_DEVICE_nGnRE | MT_RW | MT_NS),

    MMU_REGION_FLAT_ENTRY("DDR_REGION",
                          0X2000000000, 0X2000000000,
                          MT_NORMAL | MT_RW | MT_NS),
};

const uint32_t mmu_regions_size = ARRAY_SIZE(mmu_regions);

const struct arm_mmu_config mmu_config = {
    .num_regions = mmu_regions_size,
    .mmu_regions = mmu_regions,
};