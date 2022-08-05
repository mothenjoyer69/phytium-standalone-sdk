export PROJECT_DIR ?= .

export USR_SRC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/src
export USR_INC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/inc
# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 指定编译项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

# 添加例程所需的配置（optional）
USR_CONFIGS := PCIE_DEMO_POLL=y \
			   USE_PCIE=y \
			   ENABLE_F_PCIE=y

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
ifdef CONFIG_OUTPUT_BINARY
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).bin
endif
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).* -l

build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64
	make build_d2000_aarch32
	make build_d2000_aarch64
	make build_e2000d_aarch32
	make build_e2000d_aarch64