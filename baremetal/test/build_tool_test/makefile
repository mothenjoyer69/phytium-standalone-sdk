PROJECT_DIR = $(CURDIR)
SDK_DIR = $(CURDIR)/../../..


USER_CSRC := src/main.c
USER_CSRC += src/peripheral/can/can_test_example.c \
			src/peripheral/can/cmd_can.c

USER_CSRC +=src/peripheral/pcie/fpcie_probe/fpcie_test.c \
			src/peripheral/qspi/qspi_nor_flash/cmd_qspi_flash.c \
			src/peripheral/qspi/qspi_nor_flash/qspi_flash_example.c \
			src/peripheral/peripheral/sata/cmd_fsata_controller.c \
			src/peripheral/peripheral/sata/cmd_fsata_pcie.c \
			src/peripheral/serial/fpl011_test/cmd_uart.c \
			src/peripheral/serial/fpl011_test/uart_com.c \
			src/peripheral/serial/fpl011_test/uart_fifo.c \
			src/peripheral/spi/fspim_loopback/cmd_fspim.c \
			src/peripheral/spi/fspim_loopback/fspim_ops.c \
			src/peripheral/timer/wdt_test/cmd_wdt.c \
			src/peripheral/timer/wdt_test/wdt_example.c

USER_CSRC += src/network/lwip_startup/lwip_test.c \
			src/network/lwip_startup/timer.c

USER_CSRC += src/storage/qspi_sfud/qspi_sfud_example.c \
			 src/storage/qspi_sfud/qspi_systick.c \
			 src/storage/sdmmc_raw/cmd_sdmmc.c \
			 src/storage/sfud_test/cmd_sf.c \
			 src/storage/sfud_test/sfud_ops.c \
			 src/storage/spiffs_test/cmd_spiffs.c \
			 src/storage/spiffs_test/spiffs_ops.c
	
USER_CSRC += src/system/memory_poll_test/cmd_tlsf.c

USER_CSRC += src/system/scmi_mhu/cmd_scmi_mhu.c \
			src/system/scmi_mhu/scmi_mhu_example.c

USER_CSRC += src/protocols/fmodbus_test/cmd_modbus.c \
			src/protocols/fmodbus_test/fmodbus_example.c


USER_ASRC := 
USER_CXXSRC := 

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/include


include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftboot
boot:
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/