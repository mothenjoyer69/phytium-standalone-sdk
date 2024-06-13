# 指定工程项目根目录为当前
PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../..

include $(PROJECT_DIR)/sdkconfig

USER_CSRC := main.c
USER_CSRC += src/cmd_pwm.c

USER_CSRC += src/pwm_single_channel_example.c

ifdef CONFIG_FIREFLY_DEMO_BOARD
USER_CSRC += src/pwm_dead_band_example.c
USER_CSRC += src/pwm_dual_channel_example.c
endif

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \


include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot
image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf
	cp ./$(IMAGE_OUT_NAME).bin $(USR_BOOT_DIR)/baremetal.bin
