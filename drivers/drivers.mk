DRV_CUR_DIR := $(STANDALONE_DIR)/drivers

##########################drivers####################################
# gic
ifdef CONFIG_ENABLE_GICV3
	SRC_DIR += $(DRV_CUR_DIR)/gic/fgic
	INC_DIR += $(DRV_CUR_DIR)/gic/fgic
endif

# timer
ifdef CONFIG_ENABLE_TIMER_TACHO
	SRC_DIR += $(DRV_CUR_DIR)/timer/ftimer_tacho
	INC_DIR += $(DRV_CUR_DIR)/timer/ftimer_tacho
endif

# mio
ifdef CONFIG_ENABLE_MIO
	SRC_DIR += $(DRV_CUR_DIR)/mio/fmio
	INC_DIR += $(DRV_CUR_DIR)/mio/fmio
endif

# qspi
ifdef CONFIG_USE_FQSPI
	SRC_DIR += $(DRV_CUR_DIR)/qspi/fqspi
	INC_DIR += $(DRV_CUR_DIR)/qspi/fqspi
endif #CONFIG_USE_NOR_QSPI

# usart
ifdef CONFIG_ENABLE_Pl011_UART
	SRC_DIR += $(DRV_CUR_DIR)/serial/fpl011
	INC_DIR += $(DRV_CUR_DIR)/serial/fpl011
endif #CONFIG_ENABLE_Pl011_UART

# gpio
ifdef CONFIG_USE_GPIO
	ifdef CONFIG_ENABLE_FGPIO
		SRC_DIR += $(DRV_CUR_DIR)/pin/fgpio
		INC_DIR += $(DRV_CUR_DIR)/pin/fgpio
	endif
endif

# spi
ifdef CONFIG_USE_FSPIM
	SRC_DIR += $(DRV_CUR_DIR)/spi/fspim
	INC_DIR += $(DRV_CUR_DIR)/spi/fspim
endif


ifdef CONFIG_ENABLE_FGMAC
	SRC_DIR += $(DRV_CUR_DIR)/eth/fgmac \
				$(DRV_CUR_DIR)/eth/fgmac/phy
	INC_DIR += $(DRV_CUR_DIR)/eth/fgmac \
				$(DRV_CUR_DIR)/eth/fgmac/phy

	ifdef CONFIG_FGMAC_PHY_AR803X
		SRC_DIR += $(DRV_CUR_DIR)/eth/fgmac/phy/ar803x
		INC_DIR += $(DRV_CUR_DIR)/eth/fgmac/phy/ar803x
	endif #CONFIG_FGMAC_PHY_AR803X	
endif #CONFIG_ENABLE_FGMAC


ifdef CONFIG_ENABLE_FXMAC
	SRC_DIR += $(DRV_CUR_DIR)/eth/fxmac \
				$(DRV_CUR_DIR)/eth/fxmac/phy
	INC_DIR += $(DRV_CUR_DIR)/eth/fxmac \
				$(DRV_CUR_DIR)/eth/fxmac/phy

	ifdef CONFIG_FXMAC_PHY_YT
		SRC_DIR += $(DRV_CUR_DIR)/eth/fxmac/phy/yt
		INC_DIR += $(DRV_CUR_DIR)/eth/fxmac/phy/yt
	endif
endif

# can
ifdef CONFIG_USE_FCAN
	SRC_DIR += $(DRV_CUR_DIR)/can/fcan
	INC_DIR += $(DRV_CUR_DIR)/can/fcan
endif

# pcie
ifdef CONFIG_ENABLE_F_PCIE
	SRC_DIR += $(DRV_CUR_DIR)/pcie/fpcie
	INC_DIR += $(DRV_CUR_DIR)/pcie/fpcie
endif

# i2c
ifdef CONFIG_USE_FI2C
	SRC_DIR += $(DRV_CUR_DIR)/i2c/fi2c
	INC_DIR += $(DRV_CUR_DIR)/i2c/fi2c
endif

# fsdio
ifdef CONFIG_ENABLE_FSDIO
	SRC_DIR += $(DRV_CUR_DIR)/mmc/fsdio
	INC_DIR += $(DRV_CUR_DIR)/mmc/fsdio
endif

# fsdmmc
ifdef CONFIG_ENABLE_FSDMMC
	SRC_DIR += $(DRV_CUR_DIR)/mmc/fsdmmc
	INC_DIR += $(DRV_CUR_DIR)/mmc/fsdmmc
endif

#wdt
ifdef CONFIG_USE_FWDT
	SRC_DIR += $(DRV_CUR_DIR)/watchdog/fwdt
	INC_DIR += $(DRV_CUR_DIR)/watchdog/fwdt
endif

# dma
ifdef CONFIG_ENABLE_FGDMA
	SRC_DIR += $(DRV_CUR_DIR)/dma/fgdma
	INC_DIR += $(DRV_CUR_DIR)/dma/fgdma
endif

ifdef CONFIG_ENABLE_FDDMA
	SRC_DIR += $(DRV_CUR_DIR)/dma/fddma
	INC_DIR += $(DRV_CUR_DIR)/dma/fddma
endif

#nand
ifdef CONFIG_ENABLE_FNAND
	SRC_DIR += $(DRV_CUR_DIR)/nand/fnand
	SRC_DIR += $(DRV_CUR_DIR)/nand/fnand/manufacturer
	INC_DIR += $(DRV_CUR_DIR)/nand/fnand
	INC_DIR += $(DRV_CUR_DIR)/nand/fnand/manufacturer
endif


#rtc
ifdef CONFIG_ENABLE_FRTC
	SRC_DIR += $(DRV_CUR_DIR)/rtc/frtc
	INC_DIR += $(DRV_CUR_DIR)/rtc/frtc
endif

#sata
ifdef CONFIG_ENABLE_FSATA
	SRC_DIR += $(DRV_CUR_DIR)/sata/fsata
	INC_DIR += $(DRV_CUR_DIR)/sata/fsata
endif

#usb
ifdef CONFIG_USE_USB

SRC_DIR += $(DRV_CUR_DIR)/usb
INC_DIR += $(DRV_CUR_DIR)/usb

ifdef CONFIG_ENABLE_USB_FXHCI
	SRC_DIR += $(DRV_CUR_DIR)/usb/fxhci
	INC_DIR += $(DRV_CUR_DIR)/usb/fxhci
endif
endif

#adc
ifdef CONFIG_USE_FADC
	SRC_DIR += $(DRV_CUR_DIR)/adc/fadc
	INC_DIR += $(DRV_CUR_DIR)/adc/fadc
endif

#pwm
ifdef CONFIG_USE_FPWM
	SRC_DIR += $(DRV_CUR_DIR)/pwm/fpwm
	INC_DIR += $(DRV_CUR_DIR)/pwm/fpwm
endif

#semaphore
ifdef CONFIG_ENABLE_FSEMAPHORE
	SRC_DIR += $(DRV_CUR_DIR)/ipc/fsemaphore
	INC_DIR += $(DRV_CUR_DIR)/ipc/fsemaphore
endif

#scmi_mhu
ifdef CONFIG_ENABLE_SCMI_MHU
	SRC_DIR += $(DRV_CUR_DIR)/scmi/fscmi_mhu
	INC_DIR += $(DRV_CUR_DIR)/scmi/fscmi_mhu
endif

ifdef CONFIG_USE_MEDIA

	ifdef CONFIG_ENABLE_FDC_DP
		SRC_DIR += $(DRV_CUR_DIR)/media/fdcdp/Dc \
					$(DRV_CUR_DIR)/media/fdcdp/Dp \
					$(DRV_CUR_DIR)/media/fdcdp
		
		INC_DIR += $(DRV_CUR_DIR)/media/fdcdp/Dc \
					$(DRV_CUR_DIR)/media/fdcdp/Dp \
					$(DRV_CUR_DIR)/media/fdcdp
	else
	    ifdef CONFIG_TARGET_ARMV8_AARCH64
			LIB_OBJ_FILES += $(DRV_CUR_DIR)/media/fdcdp_lib/fdcdp_standalone_a64.a
			INC_DIR += $(DRV_CUR_DIR)/media/fdcdp_lib/inc 
		else
			LIB_OBJ_FILES += $(DRV_CUR_DIR)/media/fdcdp_lib/fdcdp_standalone_a32.a
			INC_DIR += $(DRV_CUR_DIR)/media/fdcdp_lib/inc 
		endif
		
	endif

endif
