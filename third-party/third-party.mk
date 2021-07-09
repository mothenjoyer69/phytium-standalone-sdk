THIRDP_CUR_DIR := $(SDK_ROOT)/third-party

ifdef CONFIG_USE_COREMARK 
	SRC_DIR += $(THIRDP_CUR_DIR)/coremark
	INC_DIR += $(THIRDP_CUR_DIR)/coremark
endif #CONFIG_USE_COREMARK