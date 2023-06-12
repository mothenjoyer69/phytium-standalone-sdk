export PROJECT_DIR := $(shell pwd)

export USR_SRC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/src
export USR_INC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/inc \
				$(PROJECT_DIR)/../inc

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
USER_BOOT_IMAGE    ?= fgic_slave

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

.PHONY: rebuild boot config_amp_d2000_aarch64 debug


# 完成编译
image_slave:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
ifdef CONFIG_OUTPUT_BINARY
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).bin
endif
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).* -l

