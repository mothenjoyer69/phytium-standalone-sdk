THIRDP_CUR_DIR := $(STANDALONE_DIR)/third-party

ifdef CONFIG_USE_COREMARK 
	SRC_DIR += $(THIRDP_CUR_DIR)/coremark-1.01 \
			   $(THIRDP_CUR_DIR)/coremark-1.01/barebones
	INC_DIR += $(THIRDP_CUR_DIR)/coremark-1.01 \
			   $(THIRDP_CUR_DIR)/coremark-1.01/barebones
endif #CONFIG_USE_COREMARK

ifdef CONFIG_USE_LWIP

$(shell export PATH=$(THIRDP_CUR_DIR)/lwip-2.1.2:$PATH)

# src code of lwip
SRC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/api \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/core \
			$(THIRDP_CUR_DIR)/lwip-2.1.2/core/ipv4 \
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
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac/arch

		SRC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac \
					$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/fgmac/arch
	endif #CONFIG_LWIP_FGMAC

	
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

ifdef CONFIG_USE_YAFFS2

	INC_DIR +=  $(THIRDP_CUR_DIR)/yaffs2
	SRC_DIR +=  $(THIRDP_CUR_DIR)/yaffs2

	EXCL_SRC += $(THIRDP_CUR_DIR)/yaffs2/yaffs_mtdif_single.c \
			$(THIRDP_CUR_DIR)/yaffs2/yaffs_mtdif_multi.c \
			$(THIRDP_CUR_DIR)/yaffs2/yaffs_vfs_multi.c \
			$(THIRDP_CUR_DIR)/yaffs2/yaffs_vfs_single.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/yaffs_attribs.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/yaffscfg2k.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/ynorsim.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/yaffs_nor_drv.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/yaffs_m18_drv.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/yaffs_flexible_file_sim.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/yaffs_fileem.c \
			$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework/yaffs_fileem2k.c
						
	ifdef CONFIG_USE_SIM
		INC_DIR +=  $(THIRDP_CUR_DIR)/yaffs2/direct \
					$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework
		
		SRC_DIR +=  $(THIRDP_CUR_DIR)/yaffs2/direct \
					$(THIRDP_CUR_DIR)/yaffs2/direct/test-framework
					
	else

	endif
endif

ifdef CONFIG_USE_SDMMC_CMD

$(shell export PATH=$(THIRDP_CUR_DIR)/sdmmc:$PATH)

	INC_DIR +=  $(THIRDP_CUR_DIR)/sdmmc \
				$(THIRDP_CUR_DIR)/sdmmc/include \
				$(THIRDP_CUR_DIR)/sdmmc/ports
	SRC_DIR +=  $(THIRDP_CUR_DIR)/sdmmc \
				$(THIRDP_CUR_DIR)/sdmmc/ports




	ifdef CONFIG_SDMMC_CMD_FSDMMC_POLL
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdmmc_poll
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdmmc_poll
	endif #CONFIG_SDMMC_CMD_FSDMMC_POLL

	ifdef CONFIG_SDMMC_CMD_FSDMMC_IRQ
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdmmc_irq
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/fsdmmc_irq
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
endif #CONFIG_USE_FATFS

ifdef CONFIG_USE_LLCBENCH

	INC_DIR += $(THIRDP_CUR_DIR)/llcbench
	SRC_DIR += $(THIRDP_CUR_DIR)/llcbench

	ifdef CONFIG_USE_LLCBENCH_CACHE_BENCH
		INC_DIR += $(THIRDP_CUR_DIR)/llcbench/cachebench
		SRC_DIR += $(THIRDP_CUR_DIR)/llcbench/cachebench
	endif #CONFIG_USE_LLCBENCH_CACHE_BENCH
endif #CONFIG_USE_LLCBENCH

ifdef CONFIG_USE_MEMPREF

	INC_DIR += $(THIRDP_CUR_DIR)/memperf
	SRC_DIR += $(THIRDP_CUR_DIR)/memperf

endif #CONFIG_USE_MEMPREF

ifdef CONFIG_USE_TLSF
	INC_DIR += $(THIRDP_CUR_DIR)/tlsf-3.1.0
	SRC_DIR += $(THIRDP_CUR_DIR)/tlsf-3.1.0
endif

ifdef CONFIG_USE_CUNIT
	INC_DIR += $(THIRDP_CUR_DIR)/cunit/include
	SRC_DIR += $(THIRDP_CUR_DIR)/cunit/src
endif #CONFIG_USE_CUNIT

ifdef CONFIG_USE_YMODEM
	INC_DIR += $(THIRDP_CUR_DIR)/ymodem
	SRC_DIR += $(THIRDP_CUR_DIR)/ymodem
endif #CONFIG_USE_YMODEM