SDK_DIR ?= $(CURDIR)/../../../..

include $(SDK_DIR)/tools/build/makeall.mk

all_clean:
	make clean
	$(MAKE) -C ./master clean
	$(MAKE) -C ./slave_00 clean
	$(MAKE) -C ./slave_01 clean