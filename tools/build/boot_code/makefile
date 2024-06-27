SDK_DIR ?= $(CURDIR)/../../..

USER_CSRC := main.c
USER_INCLUDE := $(CURDIR)/
# AMP 镜像打包相关路径

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot
image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf





