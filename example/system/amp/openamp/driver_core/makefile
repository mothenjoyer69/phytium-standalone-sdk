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

backupconfig:
	$(MAKE) -C ../device_core backup_kconfig
	$(MAKE) -C ./ backup_kconfig

menuconfig_dev:
	$(MAKE) -C ../device_core menuconfig

menuconfig_drv:
	$(MAKE) -C ./ menuconfig

clean_all:
	$(MAKE) -C ./ clean
	$(MAKE) -C ../device_core clean

# 完成编译
image:
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf