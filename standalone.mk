CUR_DIR := $(STANDALONE_DIR)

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

ifndef CONFIG_USE_TLSF
	EXCL_SRC += $(CUR_DIR)/common/ft_memory_pool.c
endif

##########################arch####################################
ifdef CONFIG_TARGET_ARMV8_AARCH64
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
endif #CONFIG_TARGET_ARMV8_AARCH32

ifdef CONFIG_TARGET_ARMV7
	SRC_DIR += $(CUR_DIR)/arch/armv7/gcc
endif #CONFIG_TARGET_ARMV7

##########################board####################################
SRC_DIR += $(CUR_DIR)/board/common
INC_DIR += $(CUR_DIR)/board/common

ifdef CONFIG_TARGET_F2000_4
	SRC_DIR += $(CUR_DIR)/board/ft2004
	INC_DIR += $(CUR_DIR)/board/ft2004
endif

ifdef CONFIG_TARGET_E2000Q
	SRC_DIR += $(CUR_DIR)/board/e2000q
	INC_DIR += $(CUR_DIR)/board/e2000q
endif

ifdef CONFIG_TARGET_E2000D
	SRC_DIR += $(CUR_DIR)/board/e2000d
	INC_DIR += $(CUR_DIR)/board/e2000d
endif

ifdef CONFIG_TARGET_E2000S
	SRC_DIR += $(CUR_DIR)/board/e2000s
	INC_DIR += $(CUR_DIR)/board/e2000s
endif

ifdef CONFIG_TARGET_D2000
	SRC_DIR += $(CUR_DIR)/board/d2000
	INC_DIR += $(CUR_DIR)/board/d2000
endif

##########################drivers####################################
# gic
ifdef CONFIG_ENABLE_GICV3
	SRC_DIR += $(CUR_DIR)/drivers/gic/gicv3
	INC_DIR += $(CUR_DIR)/drivers/gic/gicv3
endif

# timer
ifdef CONFIG_ENABLE_TIMER_TACHO
	SRC_DIR += $(CUR_DIR)/drivers/timer/hw_timer_tacho
	INC_DIR += $(CUR_DIR)/drivers/timer/hw_timer_tacho
endif

# qspi
ifdef CONFIG_USE_NOR_QSPI
	SRC_DIR += $(CUR_DIR)/drivers/qspi/fqspi
	INC_DIR += $(CUR_DIR)/drivers/qspi/fqspi
endif #CONFIG_USE_NOR_QSPI

# usart
ifdef CONFIG_ENABLE_Pl011_UART
	SRC_DIR += $(CUR_DIR)/drivers/serial/fpl011
	INC_DIR += $(CUR_DIR)/drivers/serial/fpl011
endif #CONFIG_ENABLE_Pl011_UART

# gpio
ifdef CONFIG_ENABLE_F_GPIO
	SRC_DIR += $(CUR_DIR)/drivers/gpio/f_gpio
	INC_DIR += $(CUR_DIR)/drivers/gpio/f_gpio
endif

# spi
ifdef CONFIG_USE_FSPIM
	SRC_DIR += $(CUR_DIR)/drivers/spi/fspim
	INC_DIR += $(CUR_DIR)/drivers/spi/fspim
endif

# iomux 
ifdef CONFIG_ENABLE_FIOMUX
	SRC_DIR += $(CUR_DIR)/drivers/iomux/f_iomux
	INC_DIR += $(CUR_DIR)/drivers/iomux/f_iomux
endif

# eth
ifdef CONFIG_ENABLE_FXMAC
	SRC_DIR += $(CUR_DIR)/drivers/eth/fxmac 
	INC_DIR += $(CUR_DIR)/drivers/eth/fxmac 
endif

ifdef CONFIG_ENABLE_FGMAC
	SRC_DIR += $(CUR_DIR)/drivers/eth/fgmac \
				$(CUR_DIR)/drivers/eth/fgmac/phy
	INC_DIR += $(CUR_DIR)/drivers/eth/fgmac \
				$(CUR_DIR)/drivers/eth/fgmac/phy

	ifdef CONFIG_FGMAC_PHY_AR803X
		SRC_DIR += $(CUR_DIR)/drivers/eth/fgmac/phy/ar803x
		INC_DIR += $(CUR_DIR)/drivers/eth/fgmac/phy/ar803x
	endif #CONFIG_FGMAC_PHY_AR803X	
endif #CONFIG_ENABLE_FGMAC

# can
ifdef CONFIG_ENABLE_F_CAN
	SRC_DIR += $(CUR_DIR)/drivers/can/ft_can
	INC_DIR += $(CUR_DIR)/drivers/can/ft_can
endif

# pcie
ifdef CONFIG_ENABLE_F_PCIE
	SRC_DIR += $(CUR_DIR)/drivers/pcie/fpcie
	INC_DIR += $(CUR_DIR)/drivers/pcie/fpcie
endif

# i2c
ifdef CONFIG_USE_FI2C
	SRC_DIR += $(CUR_DIR)/drivers/i2c/fi2c
	INC_DIR += $(CUR_DIR)/drivers/i2c/fi2c
endif

# fsdio
ifdef CONFIG_ENABLE_FSDIO
	SRC_DIR += $(CUR_DIR)/drivers/mmc/fsdio
	INC_DIR += $(CUR_DIR)/drivers/mmc/fsdio
endif

# fsdmmc
ifdef CONFIG_ENABLE_FSDMMC
	SRC_DIR += $(CUR_DIR)/drivers/mmc/fsdmmc
	INC_DIR += $(CUR_DIR)/drivers/mmc/fsdmmc
endif

#wdt
ifdef CONFIG_ENABLE_FWDT
	SRC_DIR += $(CUR_DIR)/drivers/watchdog/fwdt
	INC_DIR += $(CUR_DIR)/drivers/watchdog/fwdt
endif

# dma
ifdef CONFIG_ENABLE_F_GDMA 
	SRC_DIR += $(CUR_DIR)/drivers/dma/gdma
	INC_DIR += $(CUR_DIR)/drivers/dma/gdma
endif

#nand
ifdef CONFIG_ENABLE_FNAND
	SRC_DIR += $(CUR_DIR)/drivers/nand/fnand
	INC_DIR += $(CUR_DIR)/drivers/nand/fnand
endif

#rtc
ifdef CONFIG_ENABLE_FRTC
	SRC_DIR += $(CUR_DIR)/drivers/rtc/frtc
	INC_DIR += $(CUR_DIR)/drivers/rtc/frtc
endif

#sata
ifdef CONFIG_ENABLE_FSATA
	SRC_DIR += $(CUR_DIR)/drivers/sata/fsata
	INC_DIR += $(CUR_DIR)/drivers/sata/fsata
endif
#usb
ifdef CONFIG_USE_USB

SRC_DIR += $(CUR_DIR)/drivers/usb
INC_DIR += $(CUR_DIR)/drivers/usb

ifdef CONFIG_ENABLE_USB_FXHCI
	SRC_DIR += $(CUR_DIR)/drivers/usb/fxhci
	INC_DIR += $(CUR_DIR)/drivers/usb/fxhci
endif
endif