include $(PROJECT_DIR)/sdkconfig

include src.mk

#LIBS_NAME ?= libbsd

CFLAGS += -D__PHYTIUM_LIBBSD__

ifdef CONFIG_USE_FREEBSD_FDT
CFLAGS += -DFDT=1
endif

ifdef CONFIG_USE_FREEBSD_ACPI
CFLAGS += -DDEV_ACPI=1
endif

include $(SDK_DIR)/tools/build/compiler.mk