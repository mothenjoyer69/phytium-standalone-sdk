PROJECT_DIR = $(CURDIR)
SDK_DIR = $(CURDIR)/../../..


USER_CSRC := main.c

USER_ASRC := 
USER_CXXSRC := 

USER_INCLUDE := $(PROJECT_DIR)

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftboot
boot:
	cp ./*.elf $(USR_BOOT_DIR)/baremetal.elf