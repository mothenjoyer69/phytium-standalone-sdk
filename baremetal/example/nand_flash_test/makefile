export PROJECT_DIR ?= .

EXCL_SRC += ./fnand_test.c

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

rebuild:
	make clean
	make

boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).bin /mnt/d/tftboot/

