export PROJECT_DIR ?= .

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

# 添加例程所需的配置（optional）
USR_CONFIGS := SPI_DEMO_POLL=y \
				USE_SPI=y \
				ENABLE_FSPI=y \
				USE_GPIO=y \
				ENABLE_F_GPIO=y \
				USE_IOMUX=y \
				ENABLE_FIOMUX=y

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf
	@ls $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf -l

build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64
	make build_d2000_aarch32
	make build_d2000_aarch64