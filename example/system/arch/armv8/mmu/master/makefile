PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../../../..

USER_CSRC := main.c
USER_CSRC += $(wildcard  src/*.c)


USER_INCLUDE := $(PROJECT_DIR)

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot
image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf

GDB := gdb-multiarch

run_gdb:
ifdef CONFIG_TARGET_ARMV8_AARCH32
	python3 ./.aarch32_mode_change 
endif
	$(GDB) -x ./.gdbinit