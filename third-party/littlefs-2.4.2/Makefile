include $(PROJECT_DIR)/sdkconfig

include src.mk

CSRCS_FILES := $(foreach file, $(CSRCS_FILES), $(wildcard */**/$(file)))

#LIBS_NAME ?= lib_littlefs

include $(SDK_DIR)/tools/build/compiler.mk