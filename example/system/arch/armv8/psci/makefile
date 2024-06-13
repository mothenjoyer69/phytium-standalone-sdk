PROJECT_DIR = $(CURDIR)

SDK_DIR ?= $(CURDIR)/../../../../..


AMP_PATH += $(PROJECT_DIR)/psci_test
AMP_PATH += $(PROJECT_DIR)/psci_test/psci_slave

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR	?= /mnt/d/tftpboot

backupconfig:
	$(MAKE) -C ./psci_test backup_kconfig
	$(MAKE) -C ./psci_test/psci_slave backup_kconfig

menuconfig_test:
	$(MAKE) -C ./psci_test menuconfig

menuconfig_slave:
	$(MAKE) -C ./psci_test/psci_slave menuconfig
