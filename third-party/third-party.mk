THIRDP_CUR_DIR := $(STANDALONE_DIR)/third-party

ifdef CONFIG_USE_LWIP

$(shell export PATH=$(THIRDP_CUR_DIR)/lwip-2.1.2:$PATH)

# src code of lwip
SRC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/api \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/core \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/core/ipv4 \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/core/ipv6 \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/netif

INC_DIR += 	$(THIRDP_CUR_DIR)/lwip-2.1.2/include \
		    $(THIRDP_CUR_DIR)/lwip-2.1.2/include/compat \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/include/lwip \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/include/lwip/apps \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/include/lwip/priv \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/include/lwip/prot \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/include/netif

	ifdef CONFIG_LWIP_FGMAC # src code of ports
		INC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac/arch \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports

		SRC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac/arch \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports
	endif #CONFIG_LWIP_FGMAC

	ifdef CONFIG_LWIP_FXMAC
		INC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fxmac \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fxmac/arch \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports

		SRC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fxmac \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fxmac/arch \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports

	endif
	
	ifdef CONFIG_USE_LWIP_APP_TFTP # src code of tftp app
		SRC_DIR += $(THIRDP_CUR_DIR)/lwip-2.1.2/apps/tftp
		INC_DIR += $(THIRDP_CUR_DIR)/lwip-2.1.2/apps/tftp 
	endif #CONFIG_USE_LWIP_APP_TFTP

	ifdef CONFIG_USE_LWIP_APP_PING # src code of ping app
		SRC_DIR += $(THIRDP_CUR_DIR)/lwip-2.1.2/apps/ping
		INC_DIR += $(THIRDP_CUR_DIR)/lwip-2.1.2/apps/ping
	endif #CONFIG_USE_LWIP_APP_TFTP

endif #CONFIG_USE_LWIP


ifdef CONFIG_USE_LETTER_SHELL
# src files
INC_DIR +=  $(THIRDP_CUR_DIR)/letter-shell-3.1/port \
			$(THIRDP_CUR_DIR)/letter-shell-3.1/src

# inc files
SRC_DIR +=  $(THIRDP_CUR_DIR)/letter-shell-3.1/port \
			$(THIRDP_CUR_DIR)/letter-shell-3.1/port/cmd \
			$(THIRDP_CUR_DIR)/letter-shell-3.1/src

ifdef CONFIG_LS_PL011_UART
	SRC_DIR += $(THIRDP_CUR_DIR)/letter-shell-3.1/port/pl011
endif

endif #CONFIG_USE_LETTER_SHELL



ifdef CONFIG_USE_LIBMETAL

$(shell export PATH=$(THIRDP_CUR_DIR)/libmetal:$PATH)

	INC_DIR +=  $(THIRDP_CUR_DIR)/libmetal \
				$(THIRDP_CUR_DIR)/libmetal/metal/compiler/gcc \
				$(THIRDP_CUR_DIR)/libmetal/metal/system/generic/ft_platform

	SRC_DIR +=  $(THIRDP_CUR_DIR)/libmetal/metal \
				$(THIRDP_CUR_DIR)/libmetal/metal/system/generic/ft_platform


ifdef CONFIG_TARGET_ARMV8_AARCH32
	INC_DIR +=  $(THIRDP_CUR_DIR)/libmetal/metal/processor/arm 
	SRC_DIR +=  $(THIRDP_CUR_DIR)/libmetal/metal/system/generic
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64
	INC_DIR +=  $(THIRDP_CUR_DIR)/libmetal/metal/processor/aarch64 
	SRC_DIR +=  $(THIRDP_CUR_DIR)/libmetal/metal/system/generic
endif

endif #CONFIG_USE_LIBMETAL

ifdef CONFIG_USE_SDMMC_CMD

$(shell export PATH=$(THIRDP_CUR_DIR)/sdmmc:$PATH)

	INC_DIR +=  $(THIRDP_CUR_DIR)/sdmmc \
				$(THIRDP_CUR_DIR)/sdmmc/include \
				$(THIRDP_CUR_DIR)/sdmmc/ports
	SRC_DIR +=  $(THIRDP_CUR_DIR)/sdmmc \
				$(THIRDP_CUR_DIR)/sdmmc/ports

	ifdef CONFIG_SDMMC_CMD_FSDMMC
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdmmc
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdmmc
	endif #CONFIG_SDMMC_CMD_FSDMMC

	ifdef CONFIG_SDMMC_CMD_FSDIO
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdio
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdio
	endif
endif #CONFIG_USE_SDMMC_CMD

ifdef CONFIG_USE_BACKTRACE
	INC_DIR += $(THIRDP_CUR_DIR)/backtrace
	SRC_DIR += $(THIRDP_CUR_DIR)/backtrace
endif #CONFIG_USE_BACKTRACE

ifdef CONFIG_USE_SFUD

$(shell export PATH=$(THIRDP_CUR_DIR)/sfud:$PATH)


	INC_DIR +=  $(THIRDP_CUR_DIR)/sfud-1.1.0 \
				$(THIRDP_CUR_DIR)/sfud-1.1.0/inc \
				$(THIRDP_CUR_DIR)/sfud-1.1.0/ports
	SRC_DIR +=  $(THIRDP_CUR_DIR)/sfud-1.1.0 \
				$(THIRDP_CUR_DIR)/sfud-1.1.0/src \
				$(THIRDP_CUR_DIR)/sfud-1.1.0/ports

	ifdef CONFIG_SFUD_CTRL_FSPIM
		INC_DIR += $(THIRDP_CUR_DIR)/sfud-1.1.0/ports/fspim
		SRC_DIR += $(THIRDP_CUR_DIR)/sfud-1.1.0/ports/fspim	
	endif

	ifdef CONFIG_SFUD_CTRL_FQSPI
		INC_DIR += $(THIRDP_CUR_DIR)/sfud-1.1.0/ports/fqspi
		SRC_DIR += $(THIRDP_CUR_DIR)/sfud-1.1.0/ports/fqspi	
	endif

endif #CONFIG_USE_SFUD

ifdef CONFIG_USE_FATFS

	INC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3
	SRC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3

	ifdef CONFIG_SELECT_FATFS_RAM_DISK
		INC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/ramdisk
		SRC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/ramdisk
	endif

	ifdef CONFIG_SELECT_FATFS_FSDMMC
		INC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fsdmmc
		SRC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fsdmmc
	endif

	ifdef CONFIG_SELECT_FATFS_FSATA_PCIE
		INC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fsata_pcie
		SRC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fsata_pcie
	endif

	ifdef CONFIG_SELECT_FATFS_FSATA_CONTROLLER
		INC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fsata_controller
		SRC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fsata_controller
	endif

	ifdef CONFIG_SELECT_FATFS_USB
		INC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fusb_pcie
		SRC_DIR += $(THIRDP_CUR_DIR)/fatfs-0.1.3/port/fusb_pcie
	endif
endif #CONFIG_USE_FATFS

ifdef CONFIG_USE_TLSF
	INC_DIR += $(THIRDP_CUR_DIR)/tlsf-3.1.0
	SRC_DIR += $(THIRDP_CUR_DIR)/tlsf-3.1.0
endif

ifdef CONFIG_USE_YMODEM
	INC_DIR += $(THIRDP_CUR_DIR)/ymodem
	SRC_DIR += $(THIRDP_CUR_DIR)/ymodem
endif #CONFIG_USE_YMODEM

EX_CUR_DIR := $(STANDALONE_DIR)/baremetal/example
ifdef CONFIG_ENABLE_USB_DEVICE_DRIVER
	INC_DIR += $(EX_CUR_DIR)/peripheral/usb/fusb_dev
	SRC_DIR += $(EX_CUR_DIR)/peripheral/usb/fusb_dev
endif #CONFIG_ENABLE_USB_DEVICE_DRIVER

ifdef CONFIG_USE_OPENAMP

INC_DIR +=  $(THIRDP_CUR_DIR)/openamp/lib \
			$(THIRDP_CUR_DIR)/openamp/lib/include \
			$(THIRDP_CUR_DIR)/openamp/lib/rpmsg \
			$(THIRDP_CUR_DIR)/openamp/ports


SRC_DIR +=  $(THIRDP_CUR_DIR)/openamp/lib \
			$(THIRDP_CUR_DIR)/openamp/lib/remoteproc \
			$(THIRDP_CUR_DIR)/openamp/lib/rpmsg \
			$(THIRDP_CUR_DIR)/openamp/lib/service/rpmsg/rpc \
			$(THIRDP_CUR_DIR)/openamp/lib/virtio \
			$(THIRDP_CUR_DIR)/openamp/ports
			 

endif #CONFIG_USE_OPENAMP

# spiffs
ifdef CONFIG_USE_SPIFFS

INC_DIR += $(THIRDP_CUR_DIR)/spiffs-0.3.7/inc \
			$(THIRDP_CUR_DIR)/spiffs-0.3.7/ports
SRC_DIR += $(THIRDP_CUR_DIR)/spiffs-0.3.7/src \
			$(THIRDP_CUR_DIR)/spiffs-0.3.7/ports

ifdef CONFIG_SPIFFS_ON_FSPIM_SFUD
	INC_DIR += $(THIRDP_CUR_DIR)/spiffs-0.3.7/ports/fspim
	SRC_DIR += $(THIRDP_CUR_DIR)/spiffs-0.3.7/ports/fspim
endif #CONFIG_SPIFFS_ON_FSPIM_SFUD

ifdef CONFIG_SPIFFS_ON_FQSPI_SFUD
	INC_DIR += $(THIRDP_CUR_DIR)/spiffs-0.3.7/ports/fqspi
	SRC_DIR += $(THIRDP_CUR_DIR)/spiffs-0.3.7/ports/fqspi
endif #CONFIG_SPIFFS_ON_FSPIM_SFUD

endif #CONFIG_USE_SPIFFS

# little-fs
ifdef CONFIG_USE_LITTLE_FS
INC_DIR += $(THIRDP_CUR_DIR)/littlefs-2.4.2/inc \
		   $(THIRDP_CUR_DIR)/littlefs-2.4.2/ports
SRC_DIR += $(THIRDP_CUR_DIR)/littlefs-2.4.2/src \
		   $(THIRDP_CUR_DIR)/littlefs-2.4.2/ports

# real block device
ifdef CONFIG_LITTLE_FS_ON_FSPIM_SFUD
	INC_DIR += $(THIRDP_CUR_DIR)/littlefs-2.4.2/ports/fspim
	SRC_DIR += $(THIRDP_CUR_DIR)/littlefs-2.4.2/ports/fspim
endif #CONFIG_LITTLE_FS_ON_FSPIM_SFUD

# emulated block device (BD)
ifdef CONFIG_LITTLE_FS_DRY_RUN
	INC_DIR += $(THIRDP_CUR_DIR)/littlefs-2.4.2/dry_run \
			   $(THIRDP_CUR_DIR)/littlefs-2.4.2/dry_run/ram \
			   $(THIRDP_CUR_DIR)/littlefs-2.4.2/dry_run/file \
			   $(THIRDP_CUR_DIR)/littlefs-2.4.2/ports/dry_run
	SRC_DIR += $(THIRDP_CUR_DIR)/littlefs-2.4.2/dry_run \
			   $(THIRDP_CUR_DIR)/littlefs-2.4.2/dry_run/ram \
			   $(THIRDP_CUR_DIR)/littlefs-2.4.2/dry_run/file \
			   $(THIRDP_CUR_DIR)/littlefs-2.4.2/ports/dry_run
endif #CONFIG_LITTLE_FS_DRY_RUN

endif #CONFIG_USE_LITTLE_FS

ifdef CONFIG_USE_CHERRY_USB
	INC_DIR += $(THIRDP_CUR_DIR)/cherryusb-0.5.1/core \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/core/hc \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/common \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/common/hc \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/osal
			   
	SRC_DIR += $(THIRDP_CUR_DIR)/cherryusb-0.5.1/core \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/core/hc \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/common \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/common/hc \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/osal

	INC_DIR += $(THIRDP_CUR_DIR)/cherryusb-0.5.1/class/hub \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/class/hub/hc

	SRC_DIR += $(THIRDP_CUR_DIR)/cherryusb-0.5.1/class/hub \
			   $(THIRDP_CUR_DIR)/cherryusb-0.5.1/class/hub/hc

	ifdef CONFIG_CHERRY_USB_PORT_XHCI
		INC_DIR += $(THIRDP_CUR_DIR)/cherryusb-0.5.1/port/xhci
		SRC_DIR += $(THIRDP_CUR_DIR)/cherryusb-0.5.1/port/xhci
	endif
endif #CONFIG_USE_CHERRY_USB