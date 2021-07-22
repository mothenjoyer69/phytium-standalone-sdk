export PROJECT_DIR ?= .
export DEF_KCONFIG = ft20004_aarch32_baremetal_defconfig

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

rebuild:
	make clean
	make

boot:
	make
	@cp ./$(CONFIG_TARGET_NAME).bin /mnt/d/project/tftp/