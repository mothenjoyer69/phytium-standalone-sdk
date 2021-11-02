# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= . 
export USR_INC_DIR  ?= . 

# 用户定义的编译目标文件上传路径 
USR_BOOT_DIR		?= /mnt/d/tftboot/

# 设置启动镜像名
BOOT_IMG_NAME      ?= baremetal

# 指定编译freertos项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk


.PHONY: boot build_all

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).bin

# 编译所有支持的平台
build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64
	make build_d2000_aarch32
	make build_d2000_aarch64



