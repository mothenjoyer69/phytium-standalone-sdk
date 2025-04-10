
PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../../..

MASTER_PROJECT_DIR	?= $(PROJECT_DIR)/
SLAVE_PROJECT_DIR	?= $(PROJECT_DIR)/../slave

USER_CSRC := main.c
USER_CSRC += src/cmd_gic.c \
			src/ppi_example.c \
			src/spi_example.c \
			src/sgi_example.c \
			src/lpi_example.c

			
USER_ASRC := 
USER_CXXSRC := 

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \
				$(PROJECT_DIR)/../common/inc


include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot

menuconfig_master:
	$(MAKE) -C $(MASTER_PROJECT_DIR) menuconfig

menuconfig_slave:
	$(MAKE) -C $(SLAVE_PROJECT_DIR) menuconfig

backupconfig:
	$(MAKE) -C $(MASTER_PROJECT_DIR) backup_kconfig
	$(MAKE) -C $(SLAVE_PROJECT_DIR) backup_kconfig
	
image:
	make clean
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf



scp_remote:
	scp $(USR_BOOT_DIR)/baremetal.elf root@10.31.32.21:/home/zhugy/tftpboot/huanghe