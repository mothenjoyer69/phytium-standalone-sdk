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