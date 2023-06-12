ARCH_CUR_DIR := $(STANDALONE_DIR)/arch

##########################arch####################################
INC_DIR += $(ARCH_CUR_DIR)/armv8/common \
			$(ARCH_CUR_DIR)/armv8/gcc
SRC_DIR += $(ARCH_CUR_DIR)/armv8/common

ifdef CONFIG_TARGET_ARMV8_AARCH64
	SRC_DIR += $(ARCH_CUR_DIR)/armv8/aarch64 \
			   $(ARCH_CUR_DIR)/armv8/aarch64/gcc
	INC_DIR += $(ARCH_CUR_DIR)/armv8/aarch64/gcc \
			   $(ARCH_CUR_DIR)/armv8/aarch64
endif #CONFIG_TARGET_ARMV8_AARCH64

ifdef CONFIG_TARGET_ARMV8_AARCH32
	SRC_DIR += $(ARCH_CUR_DIR)/armv8/aarch32 \
			   $(ARCH_CUR_DIR)/armv8/aarch32/gcc
	INC_DIR += $(ARCH_CUR_DIR)/armv8/aarch32/gcc \
			   $(ARCH_CUR_DIR)/armv8/aarch32
endif #CONFIG_TARGET_ARMV8_AARCH32