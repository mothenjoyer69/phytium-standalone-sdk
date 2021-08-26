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
