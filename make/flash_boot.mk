.PHONY: flash monitor lookupaddr

# 镜像烧录相关的默认配置
USER_SERIAL_PORT ?= /dev/ttyS4
USER_SERIAL_BAUDRATE ?= 115200
USER_BOOT_IMAGE	 ?= baremetal
USER_BOARD_IP    ?= 192.168.4.20
USER_HOST_IP	 ?= 192.168.4.50
USER_GATEWAY_IP	 ?= 192.168.4.1
USER_BOOT_ADDR	 ?= 0x90100000

SERIAL_TRANS_PY := $(STANDALONE_DIR)/scripts/serial_trans.py
SERIAL_MONITOR_PY := $(STANDALONE_DIR)/scripts/sdk_monitor.py
TARGET_BOOT_IMAGE := $(USR_BOOT_DIR)/$(USER_BOOT_IMAGE).elf

flash:
	@echo "flashing elf image: " $(TARGET_BOOT_IMAGE) 
	@echo "sending cmd to serial port: " $(USER_SERIAL_PORT)
	@if [ -e $(TARGET_BOOT_IMAGE) ]; then\
			 $(SERIAL_TRANS_PY) \
			 	--port $(USER_SERIAL_PORT) \
				--baudrate $(USER_SERIAL_BAUDRATE) \
				--boardip $(USER_BOARD_IP) \
				--hostip  $(USER_HOST_IP) \
				--gatewayip $(USER_GATEWAY_IP) \
				--bootaddr $(USER_BOOT_ADDR) \
				--elffile $(TARGET_BOOT_IMAGE); \
	else\
		@echo "failed!!! target image" $(TARGET_BOOT_IMAGE) "no found";\
	fi
monitor:
	@echo "connecting board through serial port "$(USER_SERIAL_PORT)
	@echo "current elf image is in "$(TARGET_BOOT_IMAGE)
	@if [ -e $(TARGET_BOOT_IMAGE) ]; then\
			$(SERIAL_MONITOR_PY) \
						--port $(USER_SERIAL_PORT) \
						 --baud $(USER_SERIAL_BAUDRATE) \
						 --eol CR $(TARGET_BOOT_IMAGE); \
	else\
		@echo "failed!!! target image" $(TARGET_BOOT_IMAGE) "no found";\
	fi

# loopup address in elf file
ADDR_LINE = addr2line
USER_ADDR ?= 0x80100000

lookupaddr:
	@$(CROSS_COMPILE)$(ADDR_LINE) -e $(TARGET_BOOT_IMAGE) $(USER_ADDR)
