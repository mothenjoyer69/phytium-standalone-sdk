


# specify src code dir
export PROJECT_DIR ?= .

export DEF_KCONFIG = ft2004_aarch64_baremetal_defconfig

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

boot:
	make clean
	make
	@cp ./$(CONFIG_TARGET_NAME).bin /mnt/d/tftboot/


