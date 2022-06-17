EXAMPLE_DIR := $(STANDALONE_SDK_ROOT)/baremetal/example/peripheral/spi/fspim_loopback

# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= . \
					   src \
					   $(EXAMPLE_DIR)/src
export USR_INC_DIR  ?= . \
					   inc \
					   $(EXAMPLE_DIR)/inc

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 配置例程中需要的配置
USR_CONFIGS :=  USE_LETTER_SHELL=y \
				USE_SPI=y \
				USE_FSPIM=y \
				USE_GPIO=y \
				ENABLE_FGPIO=y \
				USE_DMA=y \
				ENABLE_FDDMA=y \
				CONSOLE_PORT="/dev/ttyS4" \
				UBOOT_HOST_IP="192.168.4.50" \
				UBOOT_GATEWAY_IP="192.168.4.1"

# 添加例程所需的配置（optional）
USR_CONFIGS :=  USE_LETTER_SHELL=y


# 指定编译项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk


# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf -l

build_all:
	make build_e2000s_aarch32
	make build_e2000s_aarch64