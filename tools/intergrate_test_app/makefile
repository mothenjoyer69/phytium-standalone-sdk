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
USER_BOOT_ADDR	 ?= 0x90100000 

# 指定编译freertos项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf -l

# 测试用例定义
USER_TEST_CASES ?= test_cases.py

# make boot flash test
test:
	@pytest \
	--embedded-services serial \
	--count 1 \
	--port=$(USER_SERIAL_PORT) \
	$(USER_TEST_CASES) -s