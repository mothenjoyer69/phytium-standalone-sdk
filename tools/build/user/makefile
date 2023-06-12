include $(PROJECT_DIR)/sdkconfig

CURRENT_DIR := 
BUILD_SUBDIRECTORY_PATH := usr

CSRCS_FILES := $(foreach file, $(USER_CSRC), $(abspath $(wildcard $(PROJECT_DIR)/$(file))))
ASRCS_FLIES := $(foreach file, $(USER_ASRC), $(abspath $(wildcard $(PROJECT_DIR)/$(file))))
CXXSRCS_FILES := $(foreach file, $(USER_CXXSRC), $(abspath $(wildcard $(PROJECT_DIR)/$(file))))

BUILD_INC_PATH_DIR += $(USER_INCLUDE_PATH)


include $(SDK_DIR)/tools/build/compiler.mk
