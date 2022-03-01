# Compiling all examples
TOPTARGETS := all clean build_all

export STANDALONE_DIR=$(STANDALONE_SDK_ROOT)

TEST_EXAMPLE_DIR = $(STANDALONE_SDK_ROOT)/baremetal/example

# 所有待编译测试的例程路径
SUBDIRS := $(TEST_EXAMPLE_DIR)/get-start/hello_letter_shell\
		   $(TEST_EXAMPLE_DIR)/get-start/hello_world\
		   $(TEST_EXAMPLE_DIR)/network/fgmac_lwip_echo\
		   $(TEST_EXAMPLE_DIR)/network/fgmac_lwip_tftp\
		   $(TEST_EXAMPLE_DIR)/peripheral/can/can_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/eth/fgmac_link \
		   $(TEST_EXAMPLE_DIR)/peripheral/i2c/fi2c_eeprom \
		   $(TEST_EXAMPLE_DIR)/peripheral/i2c/fi2c_slave \
		   $(TEST_EXAMPLE_DIR)/peripheral/mmc/fsdio_probe \
		   $(TEST_EXAMPLE_DIR)/peripheral/mmc/fsdmmc_probe \
		   $(TEST_EXAMPLE_DIR)/peripheral/pcie/fpcie_probe \
		   $(TEST_EXAMPLE_DIR)/peripheral/qspi/qspi_nor_flash \
		   $(TEST_EXAMPLE_DIR)/peripheral/rtc/rtc_tick \
		   $(TEST_EXAMPLE_DIR)/peripheral/sata \
		   $(TEST_EXAMPLE_DIR)/peripheral/serial/fpl011_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/spi/fspim_nor_flash \
		   $(TEST_EXAMPLE_DIR)/peripheral/timer/wdt_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/usb/fxhci_host_pcie \
		   $(TEST_EXAMPLE_DIR)/storage/sata_fatfs \
		   $(TEST_EXAMPLE_DIR)/storage/sdmmc_cmds \
		   $(TEST_EXAMPLE_DIR)/storage/sdmmc_fatfs \
		   $(TEST_EXAMPLE_DIR)/storage/fusb_fatfs \
		   $(TEST_EXAMPLE_DIR)/system/amp/libmetal_test/core0 \
		   $(TEST_EXAMPLE_DIR)/system/amp/libmetal_test/core1 \
		   $(TEST_EXAMPLE_DIR)/system/letter_shell_test \
		   $(TEST_EXAMPLE_DIR)/system/memory_pool_test \
		   $(TEST_EXAMPLE_DIR)/system/newlibc_test

# 是否显示编译输出
#NOECHO := >/dev/null
NOECHO := 

# 遍历编译/清理所有例程路径
$(TOPTARGETS): $(SUBDIRS)
	@for DIR in $(SUBDIRS); do \
	echo -e "\033[44;37;1m +++ Compiling $$DIR...\033[0m"; \
	cd $$DIR; \
	$(MAKE) $$DIR $(MAKECMDGOALS) $(NOECHO) || exit $$?; \
	echo -e "\033[44;37;1m +++ Compiled OK $$DIR...\033[0m"; \
	done

# 镜像烧录相关的默认配置
USER_SERIAL_PORT ?= /dev/ttyS4
USER_SERIAL_BAUDRATE ?= 115200
USER_BOOT_IMAGE	 ?= baremetal
USER_BOARD_IP    ?= 192.168.4.20
USER_HOST_IP	 ?= 192.168.4.50
USER_GATEWAY_IP	 ?= 192.168.4.1
USER_BOOT_ADDR	 ?= 0xf0000000

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	BOOT_ALL_DIR		:= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftboot
else
	BOOT_ALL_DIR		:= /mnt/d/tftboot
endif

USR_BOOT_DIR := $(BOOT_ALL_DIR)

include $(STANDALONE_SDK_ROOT)/make/flash_boot.mk

.PHONY: $(TOPTARGETS) $(SUBDIRS) boot_all clean_all

CUR_DIR := $(shell pwd)

# 将例程编译生成的镜像复制到Tftp路径下
deploy_all:
	@echo $(BOOT_ALL_DIR)
	@cp $(CUR_DIR)/output/*.elf $(BOOT_ALL_DIR)/ -f
	@ls $(BOOT_ALL_DIR)/*.elf -l

# 清除编译生成的镜像
clean_all:
	@cd $(shell pwd)
	@echo "remove dir ./output"
	@rm $(CUR_DIR)/output -rf

# 指定测试平台 d2000/ft2004, aarch32/aarch64
PLATFORM := d2000
AARCH := aarch32

# 烧录启动镜像，测试指定例程
run_sd:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_sdmmc_cmds

run_sd_fatfs:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_sdmmc_fatfs

run_i2c_e2p:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fi2c_eeprom

run_spi_nor:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fspim_nor_flash

run_gmc:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fgmac_link

run_lwip_echo:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fgmac_lwip_echo

rum_lwip_tftp:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fgmac_lwip_tftp

run_memp:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_memory_pool_test

run_pcie:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fpcie_probe

run_rtc:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_rtc_tick

run_uart:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_fpl011_test

run_wdt:
	make flash monitor USER_BOOT_IMAGE=$(PLATFORM)_$(AARCH)_wdt_test