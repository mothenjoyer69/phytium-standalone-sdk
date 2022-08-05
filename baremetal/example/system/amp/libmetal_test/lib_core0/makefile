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
USER_BOOT_IMAGE    ?= libmetal_core0

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

.PHONY: rebuild boot config_amp_d2000_aarch64 

load_amp_d2000_aarch64_config:
	@cp $(PROJECT_DIR)/../configs/d2000_amp_core0_aarch64_defconfig \
	./$(KCONFIG_CONFIG) -f

load_amp_d2000_aarch32_config:
	@cp $(PROJECT_DIR)/../configs/d2000_amp_core0_aarch32_defconfig \
	./$(KCONFIG_CONFIG) -f

rebuild:
	make clean
	make

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
ifdef CONFIG_OUTPUT_BINARY
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).bin
endif
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).* -l

config_amp_d2000_aarch64: load_amp_d2000_aarch64_config genconfig clean
config_amp_d2000_aarch32: load_amp_d2000_aarch32_config genconfig clean

# 添加例程所需的配置（optional）
USR_CONFIGS_AARCH32 :=  TARGET_NAME="libmetal_core0" \
						SHM_BASE_ADDR=0xc0000000 \
						IPI_IRQ_NUM=0 \
						IPI_IRQ_NUM_PRIORITY=16 \
						SPIN_MEM=0x80000000 \
						TARGET_CPU_ID=2 \
						TARGET_CPU_FUNCATION_ADDR=0xa0100000 \
						USE_AARCH64_L1_TO_AARCH32=y \
						ROM_START_UP_ADDR=0x80100000 \
						ROM_SIZE_MB=2 \
						RAM_START_UP_ADDR=0x80300000 \
						RAM_SIZE_MB=64 \
						HEAP_SIZE=64 \
						STACK_SIZE=0x100000 \
						USE_LETTER_SHELL=y \
						USE_AMP=y \
						USE_LIBMETAL=y \
						LOG_INFO=y

USR_CONFIGS_AARCH64 :=  TARGET_NAME="libmetal_core0" \
						SHM_BASE_ADDR=0xc0000000 \
						IPI_IRQ_NUM=0 \
						IPI_IRQ_NUM_PRIORITY=16 \
						SPIN_MEM=0x80000000 \
						TARGET_CPU_ID=2 \
						TARGET_CPU_FUNCATION_ADDR=0xa0100000 \
						ROM_START_UP_ADDR=0x80100000 \
						ROM_SIZE_MB=2 \
						RAM_START_UP_ADDR=0x80300000 \
						RAM_SIZE_MB=64 \
						HEAP_SIZE=64 \
						STACK_TOP_ADDR=0x82000000 \
						USE_LETTER_SHELL=y \
						USE_AMP=y \
						USE_LIBMETAL=y \
						LOG_INFO=y

ifdef CONFIG_TARGET_ARMV8_AARCH32
	USR_CONFIGS := $(USR_CONFIGS_AARCH32)
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64
	USR_CONFIGS := $(USR_CONFIGS_AARCH64)
endif

build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64
	make build_d2000_aarch32
	make build_d2000_aarch64

