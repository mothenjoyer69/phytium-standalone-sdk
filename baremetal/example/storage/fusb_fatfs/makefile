# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= .
export USR_INC_DIR  ?= .

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 配置例程中需要的配置
USR_CONFIGS := USE_LETTER_SHELL=y \
			   USE_PCIE=y \
			   ENABLE_F_PCIE=y \
			   USE_USB=y \
			   ENABLE_USB_FXHCI=y \
			   USE_NEW_LIBC=y \
			   USE_FATFS=y \
			   SELECT_FATFS_USB=y \
			   CONSOLE_PORT="/dev/ttyS4" \
			   UBOOT_BOARD_IP="192.168.4.20" \
			   UBOOT_HOST_IP="192.168.4.50" \
			   UBOOT_GATEWAY_IP="192.168.4.1"

# 指定编译项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

# 编译所有支持的平台
.PHONY: rebuild boot 

# 完成编译，将镜像部署到TFTP目录下
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf -l

rebuild:
	make clean
	make

build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64	

# loopup address in elf file
ADDR_LINE = addr2line
ADDR ?= 0x80100000

lookupaddr:
	@$(CROSS_COMPILE)$(ADDR_LINE) -e $(TARGET_BOOT_IMAGE) $(ADDR)
