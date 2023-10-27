include $(PROJECT_DIR)/sdkconfig

LIBM_CUR_DIR := $(SDK_DIR)/lib/newlib/libm

##########################libc####################################
BUILD_INC_PATH_DIR += $(LIBM_CUR_DIR)../libc/include/$(CONFIG_ARCH_EXECUTION_STATE)

BUILD_INC_PATH_DIR += $(LIBM_CUR_DIR)/../libc/include

BUILD_INC_PATH_DIR += $(LIBM_CUR_DIR)/../libc/include/include-fixed

BUILD_INC_PATH_DIR += $(LIBM_CUR_DIR)/common

BUILD_INC_PATH_DIR += $(LIBM_CUR_DIR)/complex





