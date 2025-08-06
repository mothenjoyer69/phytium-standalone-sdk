BUILD_INC_PATH_DIR += $(SDK_DIR)/third-party/libbsd \
					  $(SDK_DIR)/third-party/libbsd/common \
					  $(SDK_DIR)/third-party/libbsd/drivers/phytium \
					  $(SDK_DIR)/third-party/libbsd/core \
					  $(SDK_DIR)/third-party/libbsd/compat \
					  $(SDK_DIR)/third-party/libbsd/freebsd/lib \
					  $(SDK_DIR)/third-party/libbsd/freebsd/sys

LIBFDT_INC_DIR := $(SDK_DIR)/third-party/libbsd/freebsd/sys/contrib/libfdt
BUILD_INC_PATH_DIR += $(LIBFDT_INC_DIR)

ACPICA_INC_DIR := $(SDK_DIR)/third-party/libbsd/freebsd/sys/contrib/dev/acpica
BUILD_INC_PATH_DIR += $(ACPICA_INC_DIR)/include \
					  $(ACPICA_INC_DIR)/include/platform \
					  $(ACPICA_INC_DIR)/compiler

BUILD_INC_PATH_DIR += $(SDK_DIR)/third-party/libbsd/freebsd/usr.sbin/acpi/acpidump \
					  $(SDK_DIR)/third-party/libbsd/freebsd/usr.sbin/ofwdump
