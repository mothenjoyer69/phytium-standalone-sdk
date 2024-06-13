PROJECT_DIR = $(CURDIR)

SDK_DIR ?= $(CURDIR)/../../..

MASTER_PROJECT_DIR	?= $(PROJECT_DIR)/master
SLAVE_PROJECT_DIR	?= $(PROJECT_DIR)/slave

AMP_PATH += $(PROJECT_DIR)/master
AMP_PATH += $(PROJECT_DIR)/slave

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR	?= /mnt/d/tftpboot

menuconfig_master:
	$(MAKE) -C $(MASTER_PROJECT_DIR) menuconfig

menuconfig_slave:
	$(MAKE) -C $(SLAVE_PROJECT_DIR) menuconfig

backupconfig:
	$(MAKE) -C $(MASTER_PROJECT_DIR) backup_kconfig
	$(MAKE) -C $(SLAVE_PROJECT_DIR) backup_kconfig
