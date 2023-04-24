LWIP_CUR_DIR := $(STANDALONE_DIR)/third-party

ifdef CONFIG_USE_LWIP

$(shell export PATH=$(LWIP_CUR_DIR)/lwip-2.1.2:$PATH)

# src code of lwip
SRC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/api \
			$(LWIP_CUR_DIR)/lwip-2.1.2/core \
			$(LWIP_CUR_DIR)/lwip-2.1.2/core/ipv4 \
			$(LWIP_CUR_DIR)/lwip-2.1.2/core/ipv6 \
			$(LWIP_CUR_DIR)/lwip-2.1.2/netif \
			$(LWIP_CUR_DIR)/lwip-2.1.2/apps/if 

INC_DIR += 	$(LWIP_CUR_DIR)/lwip-2.1.2/include \
		    $(LWIP_CUR_DIR)/lwip-2.1.2/include/compat \
			$(LWIP_CUR_DIR)/lwip-2.1.2/include/lwip \
			$(LWIP_CUR_DIR)/lwip-2.1.2/include/lwip/apps \
			$(LWIP_CUR_DIR)/lwip-2.1.2/include/lwip/priv \
			$(LWIP_CUR_DIR)/lwip-2.1.2/include/lwip/prot \
			$(LWIP_CUR_DIR)/lwip-2.1.2/include/netif \
			$(LWIP_CUR_DIR)/lwip-2.1.2/apps/if 

EXCL_SRC += $(LWIP_CUR_DIR)/lwip-2.1.2/netif/slipif.c \
			$(LWIP_CUR_DIR)/lwip-2.1.2/ports/arch/sys_arch.c
	
	ifdef CONFIG_USE_LWIP_APP_TFTP # src code of tftp app
		SRC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/apps/tftp
		INC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/apps/tftp 
	endif #CONFIG_USE_LWIP_APP_TFTP

	ifdef CONFIG_USE_LWIP_APP_PING # src code of ping app
		SRC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/apps/ping
		INC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/apps/ping
	endif #CONFIG_USE_LWIP_APP_PING

	ifdef CONFIG_USE_LWIP_APP_LWIPERF # src code of lwiperf app
		SRC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/apps/lwiperf
		INC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/apps/lwiperf
	endif #CONFIG_USE_LWIP_APP_LWIPERF

	SRC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/ports
	INC_DIR += $(LWIP_CUR_DIR)/lwip-2.1.2/ports
	
ifdef CONFIG_USE_BAREMETAL
	
	EXCL_SRC +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/sockets_ext.c

	SRC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/arch 
		
	INC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/arch 
				

	ifdef CONFIG_LWIP_FGMAC # src code of ports
		INC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/fgmac 

		SRC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/fgmac 
	endif #CONFIG_LWIP_FGMAC

	ifdef CONFIG_LWIP_FXMAC
		INC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/fxmac 
		SRC_DIR +=  $(LWIP_CUR_DIR)/lwip-2.1.2/ports/fxmac 
	endif
else


endif

endif #CONFIG_USE_LWIP

