include ./sdkconfig
# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
ifdef CONFIG_SDMMC_USE_FSDIO
export	USR_SRC_DIR ?=  . \
						./src \
				   		./src/sdio
export	USR_INC_DIR ?=  . \
				   		./inc/sdio
endif

ifdef CONFIG_SDMMC_USE_FSDMMC
export	USR_SRC_DIR ?= . \
				       ./src \
					   ./src/sdmmc
export	USR_INC_DIR ?= . \
					   ./inc/sdmmc
endif

# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 指定编译项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk
