PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../..

include $(PROJECT_DIR)/sdkconfig

USER_CSRC := main.c \
			 pd2308-demo-b.c \
			 src/cmd_fdt.c \
			 src/fdt_wdt_driver_example.c \
			 src/fdt_display_table_example.c
			 
USER_INCLUDE := $(PROJECT_DIR) \
				$(PROJECT_DIR)/inc

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot
dtb:
	mkdir -p $(PROJECT_DIR)/build
	dtc -@ -I dts -O dtb -o $(PROJECT_DIR)/build/pd2308-demo-b.dtb $(PROJECT_DIR)/dts/pd2308-demo-b.dts
	xxd -i $(PROJECT_DIR)/build/pd2308-demo-b.dtb $(PROJECT_DIR)/pd2308-demo-b.c
	@sed -i "s/^unsigned char [^=]*=/unsigned char phytium_dtb[]=/" $(PROJECT_DIR)/pd2308-demo-b.c

image:
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf
	cp ./$(IMAGE_OUT_NAME).bin $(USR_BOOT_DIR)/baremetal.bin