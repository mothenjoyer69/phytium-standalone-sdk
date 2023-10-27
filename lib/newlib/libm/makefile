include $(PROJECT_DIR)/sdkconfig

include common/src.mk
include complex/src.mk
include fenv/src.mk
include math/src.mk

CSRCS_RELATIVE_FILES = $(foreach file, $(LIBM_CSRCS), $(wildcard **/$(file)) $(wildcard */**/$(file)))
ASRCS_RELATIVE_FILES = $(foreach file, $(LIBM_ASRCS), $(wildcard **/$(file)) $(wildcard */**/$(file)))


#LIBS_NAME ?= libdrivers

include $(SDK_DIR)/tools/build/compiler.mk
