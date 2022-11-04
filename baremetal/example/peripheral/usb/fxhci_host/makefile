include ./sdkconfig

# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
USR_SRC_DIR  =
USR_INC_DIR  =

ifdef CONFIG_ENABLE_USB_DEVICE_DRIVER
	USR_INC_DIR += $(STANDALONE_DIR)/baremetal/example/peripheral/usb/fusb_dev
	USR_SRC_DIR += $(STANDALONE_DIR)/baremetal/example/peripheral/usb/fusb_dev
endif #CONFIG_ENABLE_USB_DEVICE_DRIVER

USR_SRC_DIR  += $(PROJECT_DIR) \
				$(PROJECT_DIR)/src
USR_INC_DIR  += $(PROJECT_DIR) \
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

# 编译所有支持的平台
.PHONY: rebuild boot 

# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
ifdef CONFIG_OUTPUT_BINARY
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).bin
endif
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf -l

rebuild:
	make clean
	make

build_all:
	make build_e2000d_aarch32
	make build_e2000d_aarch64