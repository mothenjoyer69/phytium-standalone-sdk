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
	USR_BOOT_DIR		?= /mnt/e/phytium-dev-windows-nt/tftp
endif

# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 镜像烧录相关的配置
USER_SERIAL_PORT ?= /dev/ttyS3
USER_SERIAL_BAUDRATE ?= 115200
USER_BOOT_IMAGE	 ?= baremetal
USER_BOARD_IP    ?= 192.168.4.20
USER_HOST_IP	 ?= 192.168.4.50
USER_GATEWAY_IP	 ?= 192.168.4.1
USER_BOOT_ADDR	 ?= 0xf0100000 

# 配置例程中需要的配置
USR_CONFIGS :=  USE_LETTER_SHELL=y \
				USE_CACHE=y \
				USE_LLCBENCH=y \
				USE_LLCBENCH_CACHE_BENCH=y \
				HEAP_SIZE_MB=128 \
				RAM_SIZE_MB=512

# 指定编译freertos项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf -l

.PHONY: build_all
build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64	
	make build_d2000_aarch32
	make build_d2000_aarch64