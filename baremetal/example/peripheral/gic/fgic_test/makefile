export PROJECT_DIR ?= $(shell pwd)
SLAVE_PROJECT_DIR	?= $(PROJECT_DIR)/slave_core

export USR_SRC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/src
export USR_INC_DIR = $(PROJECT_DIR) \
				$(PROJECT_DIR)/inc

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	USR_BOOT_DIR		?= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	USR_BOOT_DIR		?= /mnt/d/tftboot
endif

# 设置启动镜像名
USER_BOOT_IMAGE    ?= fgic_master_test

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

.PHONY: config_project_d2000_aarch64 config_project_d2000_aarch32 config_project_ft2004_aarch64 config_project_ft2004_aarch32 build_all menuconfig_master menuconfig_slave 


# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
ifdef CONFIG_OUTPUT_BINARY
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).bin
endif
	@ls $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf -l


config_project_d2000_aarch64:
	$(MAKE) -C $(PROJECT_DIR) load_d2000_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_d2000_aarch64

config_project_d2000_aarch32:
	$(MAKE) -C $(PROJECT_DIR) load_d2000_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_d2000_aarch32

config_project_ft2004_aarch64:
	$(MAKE) -C $(PROJECT_DIR) load_ft2004_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_ft2004_aarch64

config_project_ft2004_aarch32:
	$(MAKE) -C $(PROJECT_DIR) load_ft2004_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_ft2004_aarch32


config_project_e2000q_aarch64:
	$(MAKE) -C $(PROJECT_DIR) load_e2000q_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_e2000q_aarch64

config_project_e2000q_aarch32:
	$(MAKE) -C $(PROJECT_DIR) load_e2000q_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_e2000q_aarch32


config_project_e2000d_aarch64:
	$(MAKE) -C $(PROJECT_DIR) load_e2000d_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_e2000d_aarch64

config_project_e2000d_aarch32:
	$(MAKE) -C $(PROJECT_DIR) load_e2000d_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) load_e2000d_aarch32

menuconfig_master:
	$(MAKE) -C $(PROJECT_DIR) menuconfig

menuconfig_slave:
	$(MAKE) -C $(SLAVE_PROJECT_DIR) menuconfig

build_all_core:
	$(MAKE) -C $(PROJECT_DIR) clean
	$(MAKE) -C $(PROJECT_DIR) boot
	$(MAKE) -C $(SLAVE_PROJECT_DIR) clean
	$(MAKE) -C $(SLAVE_PROJECT_DIR) boot

build_all:
	$(MAKE) -C $(PROJECT_DIR) build_ft2004_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) build_ft2004_aarch32
	$(MAKE) -C $(PROJECT_DIR) build_ft2004_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) build_ft2004_aarch64
	$(MAKE) -C $(PROJECT_DIR) build_d2000_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) build_d2000_aarch32
	$(MAKE) -C $(PROJECT_DIR) build_d2000_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) build_d2000_aarch64
	$(MAKE) -C $(PROJECT_DIR) build_e2000d_aarch32
	$(MAKE) -C $(SLAVE_PROJECT_DIR) build_e2000d_aarch32
	$(MAKE) -C $(PROJECT_DIR) build_e2000d_aarch64
	$(MAKE) -C $(SLAVE_PROJECT_DIR) build_e2000d_aarch64