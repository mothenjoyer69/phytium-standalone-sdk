PROJECT_DIR = $(CURDIR)

SDK_DIR = $(CURDIR)/../../../../..


AMP_PATH += $(PROJECT_DIR)/psci_test
AMP_PATH += $(PROJECT_DIR)/psci_test/psci_slave

include $(SDK_DIR)/tools/build/amp_makeall.mk

USR_BOOT_DIR	?= /mnt/d/tftboot
boot:
	$(MAKE) clean
	$(MAKE) all -j
	cp ./*.elf /mnt/d/tftboot/boot.elf
	cp $(PROJECT_DIR)/psci_test/*.elf /mnt/d/tftboot/
	cp $(PROJECT_DIR)/psci_test/psci_slave/*.elf /mnt/d/tftboot/
	 

