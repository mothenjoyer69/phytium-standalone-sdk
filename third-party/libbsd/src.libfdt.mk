# LibFDT
LIBFDT_SRC_DIR := freebsd/sys/contrib/libfdt
CSRCS_RELATIVE_FILES += $(LIBFDT_SRC_DIR)/fdt_addresses.c \
						$(LIBFDT_SRC_DIR)/fdt_empty_tree.c \
						$(LIBFDT_SRC_DIR)/fdt_overlay.c \
						$(LIBFDT_SRC_DIR)/fdt_ro.c \
						$(LIBFDT_SRC_DIR)/fdt_rw.c \
						$(LIBFDT_SRC_DIR)/fdt_strerror.c \
						$(LIBFDT_SRC_DIR)/fdt_sw.c \
						$(LIBFDT_SRC_DIR)/fdt_wip.c \
						$(LIBFDT_SRC_DIR)/fdt.c