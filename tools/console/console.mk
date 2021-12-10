.PHONY: flash monitor

CONSOLE_PY := $(STANDALONE_DIR)/tools/console/main.py
TARGET_BOOT_IMAGE := $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf
flash:
	@echo "flashing elf image: " $(TARGET_BOOT_IMAGE) 
	@echo "sending cmd to serial port: " $(CONFIG_CONSOLE_PORT)
	@echo "boot image name :" $(TARGET_BOOT_IMAGE)
	@if [ -e $(TARGET_BOOT_IMAGE) ]; then\
			 $(CONSOLE_PY) \
			 	--load 0 \
				--port $(CONFIG_CONSOLE_PORT) \
				--baud $(CONFIG_CONSOLE_BAUD) \
				--elf_file $(TARGET_BOOT_IMAGE) \
				--boardip $(CONFIG_UBOOT_BOARD_IP) \
				--hostip $(CONFIG_UBOOT_HOST_IP) \
				--gatewayip $(CONFIG_UBOOT_GATEWAY_IP) \
				--bootaddr $(CONFIG_UBOOT_ELF_BOOT_ADDR); \
	else\
		@echo "failed!!! target image" $(TARGET_BOOT_IMAGE) "no found";\
	fi

monitor:
	@echo $(TARGET_BOOT_IMAGE)
	@if [ -e $(TARGET_BOOT_IMAGE) ]; then\
			 $(CONSOLE_PY) \
			 	--load 1 \
				--monitor 1 \
				--port $(CONFIG_CONSOLE_PORT) \
				--baud $(CONFIG_CONSOLE_BAUD) \
				--elf_file $(TARGET_BOOT_IMAGE) \
				--ymodeldest $(CONFIG_CONSOLE_YMODEM_RECV_DEST);\
	else\
		@echo "failed!!! target image" $(TARGET_BOOT_IMAGE) "no found";\
	fi


