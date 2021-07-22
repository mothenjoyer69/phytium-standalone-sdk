

LIB_CUR_DIR := $(STANDALONE_DIR)/lib


ifdef CONFIG_USE_LIBC
SRC_DIR += $(LIB_CUR_DIR)/libc
INC_DIR += $(LIB_CUR_DIR)/libc
endif

ifdef CONFIG_USE_NOSTD_LIBC
SRC_DIR += $(LIB_CUR_DIR)/nostdlib
INC_DIR += $(LIB_CUR_DIR)/nostdlib
endif



