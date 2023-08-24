# 指定工程项目根目录为当前
PROJECT_DIR = $(CURDIR)
SDK_DIR = $(CURDIR)/../../..
include $(PROJECT_DIR)/sdkconfig

USER_CSRC := main.c
USER_CSRC += src/cmd_sd.c

ifdef CONFIG_SDMMC_USE_FSDIO

USER_CSRC += $(wildcard  src/sdio/*.c)

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc/sdio \

endif

ifdef CONFIG_SDMMC_USE_FSDMMC

USER_CSRC += $(wildcard  src/sdmmc/*.c)

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc/sdmmc \

endif

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftboot
image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf