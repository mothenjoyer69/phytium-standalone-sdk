include $(PROJECT_DIR)/sdkconfig

ARCH_EXCEPTION_STATE :=  $(subst ",,$(CONFIG_ARCH_EXCEPTION_STATE))
ARCH_NAME := $(subst ",,$(CONFIG_ARCH_NAME))


include  $(SDK_DIR)/arch/$(ARCH_NAME)/$(ARCH_EXCEPTION_STATE)/src.mk
include common/src.mk

CSRCS_FILES := $(foreach file, $(ARCH_CSRCS), $(wildcard $(ARCH_EXCEPTION_STATE)/$(file) common/$(file)))
ASRCS_FLIES := $(foreach file, $(ARCH_ASRCS), $(wildcard $(ARCH_EXCEPTION_STATE)/$(file) common/$(file)))


include $(SDK_DIR)/tools/build/compiler.mk
