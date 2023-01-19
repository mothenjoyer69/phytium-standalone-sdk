# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= . \
					   ./src
export USR_INC_DIR  ?= . \
					   ./inc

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


# 编译所有支持的平台
.PHONY: rebuild boot

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
ifdef CONFIG_OUTPUT_BINARY
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).bin
endif
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).* -l

rebuild:
	make clean
	make

build_all:
	make build_e2000d_aarch32
	make build_e2000d_aarch64
	make build_e2000q_aarch32
	make build_e2000q_aarch64

scp:
	make clean
	make -j
	cp ./$(CONFIG_TARGET_NAME).bin $(USER_BOOT_IMAGE).bin
	scp -r $(USER_BOOT_IMAGE).bin wk@10.23.3.140:/sdb/wk/proj/e2000/wk_5_gdma_flash_model_0813_r11836/dir_flash_mem/e2_hw.bin



