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
