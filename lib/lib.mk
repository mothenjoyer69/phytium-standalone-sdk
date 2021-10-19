

LIB_CUR_DIR := $(STANDALONE_DIR)/lib


ifneq ($(CONFIG_USE_G_LIBC)_$(CONFIG_USE_NEW_LIBC), 0_0)
	SRC_DIR += $(LIB_CUR_DIR)/libc
	INC_DIR += $(LIB_CUR_DIR)/libc
endif

ifdef CONFIG_USE_NOSTD_LIBC
	SRC_DIR += $(LIB_CUR_DIR)/nostdlib
	INC_DIR += $(LIB_CUR_DIR)/nostdlib
endif