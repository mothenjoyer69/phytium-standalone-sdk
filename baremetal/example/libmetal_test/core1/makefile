export PROJECT_DIR ?= $(shell pwd)

export USR_SRC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/../common
export USR_INC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/../common

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
BOOT_IMG_NAME    ?= libmetal_core1

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

.PHONY: rebuild boot config_amp_d2000_aarch64 config_amp_d2000_aarch32
rebuild:
	make clean
	make

load_amp_d2000_aarch64_config:
	@cp $(PROJECT_DIR)/../configs/d2000_amp_core1_aarch64_defconfig \
	./$(KCONFIG_CONFIG) -f

load_amp_d2000_aarch32_config:
	@cp $(PROJECT_DIR)/../configs/d2000_amp_core1_aarch32_defconfig \
	./$(KCONFIG_CONFIG) -f

boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf
	@ls $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf -l
	
config_amp_d2000_aarch64: load_amp_d2000_aarch64_config genconfig clean
config_amp_d2000_aarch32: load_amp_d2000_aarch32_config genconfig clean 

# 添加例程所需的配置（optional）
ifdef CONFIG_TARGET_ARMV8_AARCH32
USR_CONFIGS := TARGET_NAME="libmetal_core1" \
				SHM_BASE_ADDR=0xc0000000 \
				IPI_IRQ_NUM=0 \
				IPI_IRQ_NUM_PRIORITY=16 \
				SPIN_MEM=0x80000000 \
				TARGET_CPU_ID=1 \
				ROM_START_UP_ADDR=0xa0100000 \
				ROM_SIZE_MB=1 \
				RAM_START_UP_ADDR=0xa0200000 \
				HEAP_SIZE=0x1000 \
				STACK_SIZE=0x1000 \
				USE_AMP=y \
				USE_LIBMETAL=y \
				LOG_INFO=y \
				USE_AARCH64_L1_TO_AARCH32=n

endif

ifdef CONFIG_TARGET_ARMV8_AARCH64
USR_CONFIGS := TARGET_NAME="libmetal_core1" \
				SHM_BASE_ADDR=0xc0000000 \
				IPI_IRQ_NUM=0 \
				IPI_IRQ_NUM_PRIORITY=16 \
				SPIN_MEM=0x80000000 \
				TARGET_CPU_ID=1 \
				ROM_START_UP_ADDR=0xa0100000 \
				ROM_SIZE_MB=1 \
				RAM_START_UP_ADDR=0xa0200000 \
				RAM_SIZE_MB=64 \
				HEAP_SIZE=0x40000 \
				STACK_TOP_ADDR=0xa2000000 \
				USE_AMP=y \
				USE_LIBMETAL=y \
				LOG_INFO=y
endif

build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64
	make build_d2000_aarch32
	make build_d2000_aarch64