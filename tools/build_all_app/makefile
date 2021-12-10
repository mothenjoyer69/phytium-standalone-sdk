# Compiling all examples
TOPTARGETS := all clean build_all

export C=$(STANDALONE_SDK_ROOT)

TEST_EXAMPLE_DIR = $(STANDALONE_SDK_ROOT)/baremetal/example

SUBDIRS := $(TEST_EXAMPLE_DIR)/benchmark/cache_bench \
		   $(TEST_EXAMPLE_DIR)/benchmark/coremark_bench \
		   $(TEST_EXAMPLE_DIR)/benchmark/memperf_bench \
		   $(TEST_EXAMPLE_DIR)/get-start/hello_letter_shell\
		   $(TEST_EXAMPLE_DIR)/get-start/hello_world\
		   $(TEST_EXAMPLE_DIR)/network/fgmac_lwip_echo\
		   $(TEST_EXAMPLE_DIR)/network/fgmac_lwip_tftp\
		   $(TEST_EXAMPLE_DIR)/peripheral/can/can_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/eth/fgmac_link \
		   $(TEST_EXAMPLE_DIR)/peripheral/i2c/fi2c_eeprom \
		   $(TEST_EXAMPLE_DIR)/peripheral/i2c/fi2c_slave \
		   $(TEST_EXAMPLE_DIR)/peripheral/mmc/fsdio_probe \
		   $(TEST_EXAMPLE_DIR)/peripheral/mmc/fsdmmc_probe \
		   $(TEST_EXAMPLE_DIR)/peripheral/nand_flash/nand_flash_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/pcie/pcie_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/qspi/qspi_nor_flash \
		   $(TEST_EXAMPLE_DIR)/peripheral/rtc/rtc_tick \
		   $(TEST_EXAMPLE_DIR)/peripheral/serial/fpl011_test \
		   $(TEST_EXAMPLE_DIR)/peripheral/spi/fspim_nor_flash \
		   $(TEST_EXAMPLE_DIR)/peripheral/timer/wdt_test \
		   $(TEST_EXAMPLE_DIR)/storage/sdmmc_cmds \
		   $(TEST_EXAMPLE_DIR)/storage/sdmmc_fatfs \
		   $(TEST_EXAMPLE_DIR)/system/amp/libmetal_test/core0 \
		   $(TEST_EXAMPLE_DIR)/system/amp/libmetal_test/core1 \
		   $(TEST_EXAMPLE_DIR)/system/cuit_test \
		   $(TEST_EXAMPLE_DIR)/system/letter_shell_test \
		   $(TEST_EXAMPLE_DIR)/system/memory_pool_test \
		   $(TEST_EXAMPLE_DIR)/system/newlibc_test

#NOECHO := >/dev/null
NOECHO := 

$(TOPTARGETS): $(SUBDIRS)
	@for DIR in $(SUBDIRS); do \
	echo -e "\033[44;37;1m +++ Compiling $$DIR...\033[0m"; \
	cd $$DIR; \
	$(MAKE) $$DIR $(MAKECMDGOALS) $(NOECHO) || exit $$?; \
	echo -e "\033[44;37;1m +++ Compiled OK $$DIR...\033[0m"; \
	done

# 镜像烧录相关的默认配置
USER_SERIAL_PORT ?= /dev/ttyS3
USER_SERIAL_BAUDRATE ?= 115200
USER_BOOT_IMAGE	 ?= baremetal
USER_BOARD_IP    ?= 192.168.4.20
USER_HOST_IP	 ?= 192.168.4.50
USER_GATEWAY_IP	 ?= 192.168.4.1
USER_BOOT_ADDR	 ?= 0xf0000000

# 用户定义的编译目标文件上传路径 
ifeq ($(OS),Windows_NT)
	BOOT_ALL_DIR		:= $(subst \,/, $(PHYTIUM_DEV_PATH))/tftp
else
	BOOT_ALL_DIR		:= /mnt/d/tftp
endif

USR_BOOT_DIR := $(BOOT_ALL_DIR)

include $(STANDALONE_SDK_ROOT)/tools/console/console.mk

.PHONY: $(TOPTARGETS) $(SUBDIRS) boot_all clean_all

CUR_DIR := $(shell pwd)

boot_all:
	@echo $(BOOT_ALL_DIR)
	@cp $(CUR_DIR)/output/*.elf $(BOOT_ALL_DIR)/ -f
	@ls $(BOOT_ALL_DIR)/*.elf -l

clean_all:
	@cd $(shell pwd)
	@echo "remove dir ./output"
	@rm $(CUR_DIR)/output -rf

