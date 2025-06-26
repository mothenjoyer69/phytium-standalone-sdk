PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../../..


USER_CSRC := main.c
USER_CSRC += $(wildcard  src/*.c)
USER_CSRC += $(wildcard  ../common/*.c)
			
USER_ASRC := 
USER_CXXSRC := 

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \
				$(PROJECT_DIR)/../common


include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot

load_pd2008_aarch32:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pd2008_aarch32_test_apu

load_pd2008_aarch64:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pd2008_aarch64_test_apu

load_pd2308_aarch64:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pd2308_aarch64_demo_apu

load_pd1904_aarch32:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pd1904_aarch32_dsk_apu

load_pd1904_aarch64:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pd1904_aarch64_dsk_apu

load_pe2202_aarch32:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pe2202_aarch32_demo_apu

load_pe2202_aarch64:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pe2202_aarch64_demo_apu

load_pe2204_demo_aarch32:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pe2204_aarch32_demo_apu

load_pe2204_demo_aarch64:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pe2204_aarch64_demo_apu

load_pe2204_phytiumpi_aarch32:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pe2204_aarch32_phytiumpi_apu

load_pe2204_phytiumpi_aarch64:
	$(MAKE) load_kconfig LOAD_CONFIG_NAME=pe2204_aarch64_phytiumpi_apu

backupconfig:
	$(MAKE) -C ./ backup_kconfig
	$(MAKE) -C ../rpu_running backup_kconfig

menuconfig_apu:
	$(MAKE) -C ./ menuconfig

menuconfig_rpu:
	$(MAKE) -C ../rpu_running menuconfig

clean_all:
	$(MAKE) -C ./ clean
	$(MAKE) -C ../rpu_running clean

image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/apu_libmetal_core0.elf
