

ARCH_CSRCS += common/fcpp_setup.c common/fpsci.c common/fgic_v3.c common/fpmu_perf.c common/fgic_its.c common/fboot_core.c

ifeq ($(CONFIG_SOC_NAME),"d2000")
ARCH_CSRCS += common/fl3cache.c
endif

ifeq ($(CONFIG_SOC_NAME),"ft2004")
ARCH_CSRCS += common/fl3cache.c
endif
