CUR_DIR := $(SDK_ROOT)/bsp

SRC_DIR += $(CUR_DIR)/common \
			$(CUR_DIR)/arch/common
INC_DIR += $(CUR_DIR)/common \
			$(CUR_DIR)/arch/common

ifndef CONFIG_USE_CACHE
	EXCL_SRC += $(CUR_DIR)/common/cache.c
endif

ifndef CONFIG_USE_MMU
	EXCL_SRC += $(CUR_DIR)/common/mmu.c
endif

##########################arch####################################
ifdef CONFIG_TARGET_ARMV8_AARCH64


ifdef CONFIG_TARGET_AARCH64_QEMU
SRC_DIR += $(CUR_DIR)/arch/armv8/aarch64/platform/qemu_aarch64
INC_DIR += $(CUR_DIR)/arch/armv8/aarch64/platform/qemu_aarch64
endif

ifdef CONFIG_TARGET_F2000_4
SRC_DIR += $(CUR_DIR)/arch/armv8/aarch64/platform/ft2004
INC_DIR += $(CUR_DIR)/arch/armv8/aarch64/platform/ft2004
endif

ifdef CONFIG_TARGET_E2000
SRC_DIR += $(CUR_DIR)/arch/armv8/aarch64/platform/e2000
INC_DIR += $(CUR_DIR)/arch/armv8/aarch64/platform/e2000
endif

SRC_DIR += $(CUR_DIR)/arch/armv8/aarch64 \
			$(CUR_DIR)/arch/armv8/aarch64/gcc
INC_DIR += $(CUR_DIR)/arch/armv8/aarch64/gcc \
			$(CUR_DIR)/arch/armv8/aarch64
endif #CONFIG_TARGET_ARMV8_AARCH64

ifdef CONFIG_TARGET_ARMV8_AARCH32
	SRC_DIR += $(CUR_DIR)/arch/armv8/aarch32 \
				$(CUR_DIR)/arch/armv8/aarch32/gcc
	INC_DIR += $(CUR_DIR)/arch/armv8/aarch32/gcc \
				$(CUR_DIR)/arch/armv8/aarch32

	ifdef CONFIG_TARGET_F2000_4
		SRC_DIR += $(CUR_DIR)/arch/armv8/aarch32/platform/ft2004
		INC_DIR += $(CUR_DIR)/arch/armv8/aarch32/platform/ft2004
	endif #CONFIG_TARGET_F2000_4

	ifdef CONFIG_TARGET_E2000
		SRC_DIR += $(CUR_DIR)/arch/armv8/aarch32/platform/e2000
		INC_DIR += $(CUR_DIR)/arch/armv8/aarch32/platform/e2000
	endif #CONFIG_TARGET_E2000

	ifdef CONFIG_TARGET_AARCH32_QEMU
		SRC_DIR += $(CUR_DIR)/arch/armv8/aarch32/platform/qemu
		INC_DIR += $(CUR_DIR)/arch/armv8/aarch32/platform/qemu
	endif #CONFIG_TARGET_AARCH32_QEMU

endif #CONFIG_TARGET_ARMV8_AARCH32

ifdef CONFIG_TARGET_ARMV7
	SRC_DIR += $(CUR_DIR)/arch/armv7/gcc
endif #CONFIG_TARGET_ARMV7

##########################drivers####################################
# gic

ifdef CONFIG_EBABLE_GICV3

ifdef CONFIG_TARGET_ARMV8_AARCH64
	SRC_DIR += $(CUR_DIR)/drivers/gic/gicv3_arrch64
	INC_DIR += $(CUR_DIR)/drivers/gic/gicv3_arrch64
endif 

ifdef CONFIG_TARGET_ARMV8_AARCH32
	SRC_DIR += $(CUR_DIR)/drivers/gic/gicv3_arrch32
	INC_DIR += $(CUR_DIR)/drivers/gic/gicv3_arrch32
endif #CONFIG_TARGET_ARMV8_AARCH32

endif

# timer
INC_DIR += $(CUR_DIR)/drivers/timer
ifdef CONFIG_ENABLE_QEMU_GTIMER
SRC_DIR += $(CUR_DIR)/drivers/timer/qemu_gtimer
endif

# spi
ifdef CONFIG_USE_SPI
SRC_DIR += $(CUR_DIR)/drivers/spi
endif #CONFIG_USE_SPI

# qspi
ifdef CONFIG_USE_QSPI
SRC_DIR += $(CUR_DIR)/drivers/qspi
endif #CONFIG_USE_QSPI

# usart

ifdef CONFIG_ENABLE_Pl011_UART
SRC_DIR += $(CUR_DIR)/drivers/usart/pl011_uart
INC_DIR += $(CUR_DIR)/drivers/usart/pl011_uart
endif #CONFIG_ENABLE_Pl011_UART

ifdef CONFIG_ENABLE_QEMU_UART
	SRC_DIR += $(CUR_DIR)/drivers/usart/qemu_uart
	INC_DIR += $(CUR_DIR)/drivers/usart/qemu_uart
endif #CONFIG_ENABLE_QEMU_UART


# gpio

ifdef ENABLE_F_GPIO_UART
	SRC_DIR += $(CUR_DIR)/drivers/gpio/f_gpio
	INC_DIR += $(CUR_DIR)/drivers/gpio/f_gpio
endif