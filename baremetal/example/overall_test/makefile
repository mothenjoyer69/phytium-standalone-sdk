# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  = . 
export USR_INC_DIR  = . 

include ./sdkconfig

ifdef CONFIG_TEST_COMPONET_PL011_USART
	USR_SRC_DIR += ./cmd_pl011_usart
endif

ifdef CONFIG_TEST_COMPONET_QSPI_NOR_FLASH
	USR_SRC_DIR += ./cmd_qspi_nor_flash
endif

ifdef CONFIG_TEST_COMPONET_I2C_EEPROM
	USR_SRC_DIR += ./cmd_i2c_eeprom
endif

# 用户定义的编译目标文件上传路径 
USR_BOOT_DIR		?= /mnt/d/tftboot/

# 设置启动镜像名
BOOT_IMG_NAME      ?= baremetal

# 指定编译freertos项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

# 完成编译
boot:
	make
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf
