THIRDP_CUR_DIR := $(STANDALONE_DIR)/third-party

ifdef CONFIG_USE_COREMARK 
	SRC_DIR += $(THIRDP_CUR_DIR)/coremark
	INC_DIR += $(THIRDP_CUR_DIR)/coremark
endif #CONFIG_USE_COREMARK

ifdef CONFIG_USE_LWIP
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

# src code of ports
ifdef CONFIG_ENABLE_F_GMAC
	INC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/f_gmac \
				$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/f_gmac/arch

	SRC_DIR +=  $(THIRDP_CUR_DIR)/lwip-2.1.2/ports/f_gmac \
				$(THIRDP_CUR_DIR)/lwip-2.1.2/ports/f_gmac/arch
endif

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
	SRC_DIR +=  $(THIRDP_CUR_DIR)/sdmmc 

	ifdef CONFIG_SDMMC_CMD_F_SDMMC
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/f_sdmmc
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/f_sdmmc
	endif #CONFIG_SDMMC_CMD_F_SDMMC

	ifdef CONFIG_SDMMC_CMD_F_SDIO
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/f_sdio
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/f_sdio
	endif #CONFIG_SDMMC_CMD_F_SDIO

	ifdef CONFIG_SDMMC_CMD_F_SDIO_POLL
		INC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/f_sdio_poll
		SRC_DIR += $(THIRDP_CUR_DIR)/sdmmc/ports/f_sdio_poll
	endif #CONFIG_SDMMC_CMD_F_SDIO_POLL

endif #CONFIG_USE_SDMMC_CMD

ifdef CONFIG_USE_SFUD

$(shell export PATH=$(THIRDP_CUR_DIR)/sfud:$PATH)

	INC_DIR +=  $(THIRDP_CUR_DIR)/sfud-1.1.0 \
				$(THIRDP_CUR_DIR)/sfud-1.1.0/inc
	SRC_DIR +=  $(THIRDP_CUR_DIR)/sfud-1.1.0 \
				$(THIRDP_CUR_DIR)/sfud-1.1.0/src

	ifdef CONFIG_SFUD_CTRL_F_SPIM
		INC_DIR += $(THIRDP_CUR_DIR)/sfud-1.1.0/ports/f_spim
		SRC_DIR += $(THIRDP_CUR_DIR)/sfud-1.1.0/ports/f_spim		
	endif

endif #CONFIG_USE_SFUD












