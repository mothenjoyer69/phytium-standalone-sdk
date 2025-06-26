# 指定工程项目根目录为当前
PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../..

-include $(PROJECT_DIR)/sdkconfig

USER_CSRC := main.c

USER_CSRC += src/cmd_serial.c \
		src/serial_msg_example_intr.c \
		src/serial_msg_example_poll.c
		
USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot

image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).bin $(USR_BOOT_DIR)/baremetal.bin
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf
