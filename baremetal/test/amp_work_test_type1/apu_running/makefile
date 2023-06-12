PROJECT_DIR = $(CURDIR)
SDK_DIR = $(CURDIR)/../../../..


USER_CSRC := main.c
USER_CSRC += $(wildcard  src/*.c)
USER_CSRC += $(wildcard  ../common/*.c)
			
USER_ASRC := 
USER_CPPSRC := 

USER_INCLUDE := $(PROJECT_DIR)	\
				$(PROJECT_DIR)/inc \
				$(PROJECT_DIR)/../common


include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftboot
boot:
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/apu_libmetal_core0.elf
