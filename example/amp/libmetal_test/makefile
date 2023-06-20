
PROJECT_DIR = $(CURDIR)

SDK_DIR = $(CURDIR)/../../..


AMP_PATH += $(PROJECT_DIR)/apu_running
AMP_PATH += $(PROJECT_DIR)/rpu_running

include $(SDK_DIR)/tools/build/amp_makeall.mk

USR_BOOT_DIR	?= /mnt/d/tftboot
boot:
	$(MAKE) all -j
	cp ./*.elf /mnt/d/tftboot/boot.elf
	$(MAKE) -C ./apu_running boot
	$(MAKE) -C ./rpu_running boot
	
	
menuconfig_apu:
	$(MAKE) -C ./apu_running menuconfig

menuconfig_rpu:
	$(MAKE) -C ./rpu_running menuconfig
