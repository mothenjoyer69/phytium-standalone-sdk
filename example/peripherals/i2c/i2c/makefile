PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../..

include $(PROJECT_DIR)/sdkconfig
include $(SDK_DIR)/tools/build/makeall.mk

USER_CSRC := main.c
USER_CSRC += src/cmd_i2c.c

ifdef CONFIG_E2000D_DEMO_BOARD
USER_CSRC += src/i2c_ds1339_rtc_example.c
endif

ifdef CONFIG_E2000Q_DEMO_BOARD
USER_CSRC += src/i2c_ds1339_rtc_example.c
endif
ifdef CONFIG_PHYTIUMPI_FIREFLY_BOARD
USER_CSRC += src/i2c_master_slave_example.c
endif

ifdef CONFIG_PD2308_DEMO_BOARD
USER_CSRC += src/i2c_master_slave_example.c
endif

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \

USR_BOOT_DIR		?= /mnt/d/tftpboot
image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf
	cp ./$(IMAGE_OUT_NAME).bin $(USR_BOOT_DIR)/baremetal.bin
