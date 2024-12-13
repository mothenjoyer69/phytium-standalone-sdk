PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../../..

USER_CSRC := $(wildcard  ./*.c)
USER_CSRC += $(wildcard  src/*.c)

USER_INCLUDE += $(PROJECT_DIR) \
				$(PROJECT_DIR)/inc \
				$(PROJECT_DIR)/../common

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot

# 设置启动镜像名
USER_BOOT_IMAGE    ?= baremetal

# 完成编译
image:
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
all_clean:
	$(MAKE) -C ./ clean
	$(MAKE) -C ../slave_00 clean
	$(MAKE) -C ../slave_01 clean