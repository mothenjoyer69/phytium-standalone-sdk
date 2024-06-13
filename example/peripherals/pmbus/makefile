PROJECT_DIR = $(CURDIR)
SDK_DIR = $(CURDIR)/../../..

include $(SDK_DIR)/tools/build/makeall.mk

USER_CSRC := main.c
USER_CSRC += $(wildcard  src/*.c)

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \

USR_BOOT_DIR		?= /mnt/d/tftpboot

image:
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf
ifdef CONFIG_OUTPUT_BINARY
	cp ./$(IMAGE_OUT_NAME).bin $(USR_BOOT_DIR)/baremetal.bin
endif