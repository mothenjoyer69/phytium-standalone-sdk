# Compiling for specific instance
PROJECT_DIR = $(CURDIR)

SDK_DIR ?= $(CURDIR)/../../../..

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR	?= /mnt/d/tftpboot

backupconfig:
	$(MAKE) -C ./device_core backup_kconfig
	$(MAKE) -C ./driver_core backup_kconfig

menuconfig_dev:
	$(MAKE) -C ./device_core menuconfig

menuconfig_drv:
	$(MAKE) -C ./driver_core menuconfig

clean_all:
	$(MAKE) -C ./ clean
	$(MAKE) -C ./driver_core clean
	$(MAKE) -C ./device_core clean
