# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= . \
						./src/assets \
					   ./src

export USR_INC_DIR  ?= . \
						./src/assets \
						./inc
					 

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 添加例程所需的配置（optional）
USR_CONFIGS :=  USE_LETTER_SHELL=y


# 指定编译项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk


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

mklib:
## 使用宏分别编译不同工作模式的静态库 ,其中$(STANDALONE_SDK_ROOT)/drivers/media/dcdp_vx_lib 为静态库输出的目录，./build/$(STANDALONE_SDK_ROOT)/drivers/media/dcdp_vx为参与打包目标文件所在目录

ifdef CONFIG_TARGET_ARMV8_AARCH32

	$(CROSS_COMPILE)ar rcs  $(STANDALONE_SDK_ROOT)/drivers/media/fdcdp_lib/fdcdp_standalone_a32.a ./build/$(STANDALONE_SDK_ROOT)/drivers/media/fdcdp/*.o ./build/$(STANDALONE_SDK_ROOT)/drivers/media/fdcdp/Dc/*.o ./build/$(STANDALONE_SDK_ROOT)/drivers/media/fdcdp/Dp/*.o
else
	
	$(CROSS_COMPILE)ar rcs  $(STANDALONE_SDK_ROOT)/drivers/media/fdcdp_lib/fdcdp_standalone_a64.a ./build/$(STANDALONE_SDK_ROOT)/drivers/media/fdcdp/*.o ./build/$(STANDALONE_SDK_ROOT)/drivers/media/fdcdp/Dc/*.o ./build/$(STANDALONE_SDK_ROOT)/drivers/media/fdcdp/Dp/*.o
endif

