

<<<<<<< HEAD
LIB_CUR_DIR := $(SDK_ROOT)/lib
=======
LIB_CUR_DIR := $(STANDALONE_DIR)/lib
>>>>>>> 4776a074321a99ac83b64b98583272e23e73bd4d


ifdef CONFIG_USE_LIBC
SRC_DIR += $(LIB_CUR_DIR)/libc
INC_DIR += $(LIB_CUR_DIR)/libc
endif

ifdef CONFIG_USE_NOSTD_LIBC
SRC_DIR += $(LIB_CUR_DIR)/nostdlib
INC_DIR += $(LIB_CUR_DIR)/nostdlib
endif



