PROJECT_DIR = $(CURDIR)

SDK_DIR ?= $(CURDIR)/../../../..


AMP_PATH += $(PROJECT_DIR)/apu_running
AMP_PATH += $(PROJECT_DIR)/rpu_running

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR	?= /mnt/d/tftpboot

backupconfig:
	$(MAKE) -C ./apu_running backup_kconfig
	$(MAKE) -C ./rpu_running backup_kconfig

menuconfig_apu:
	$(MAKE) -C ./apu_running menuconfig

menuconfig_rpu:
	$(MAKE) -C ./rpu_running menuconfig

clean_all:
	$(MAKE) -C ./ clean
	$(MAKE) -C ./apu_running clean
	$(MAKE) -C ./rpu_running clean
