# Compiling all examples
TOPTARGETS := all clean build_all

export STANDALONE_DIR=$(STANDALONE_SDK_ROOT)

SUBDIRS :=	$(STANDALONE_SDK_ROOT)/baremetal/example/fi2c_eeprom \
			$(STANDALONE_SDK_ROOT)/baremetal/example/fi2c_slave \
			$(STANDALONE_SDK_ROOT)/baremetal/example/gmac_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/letter_shell_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/libmetal_test/core0 \
			$(STANDALONE_SDK_ROOT)/baremetal/example/libmetal_test/core1 \
			$(STANDALONE_SDK_ROOT)/baremetal/example/lwip_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/newlibc_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/nand_flash_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/qspi_nor_flash \
			$(STANDALONE_SDK_ROOT)/baremetal/example/fpl011_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/fspim_nor_flash

#NOECHO := >/dev/null
NOECHO := 

$(TOPTARGETS): $(SUBDIRS)
	@for DIR in $(SUBDIRS); do \
	echo -e "\033[44;37;1m +++ Compiling $$DIR...\033[0m"; \
	cd $$DIR; \
	$(MAKE) $$DIR $(MAKECMDGOALS) $(NOECHO) || exit $$?; \
	echo -e "\033[44;37;1m +++ Compiled OK $$DIR...\033[0m"; \
	done

USR_BOOT_DIR ?= ./output

include $(STANDALONE_DIR)/make/flash_boot.mk

.PHONY: $(TOPTARGETS) $(SUBDIRS) copy_to_target_file

copy_to_target_file:
	@cp -r ./output/* /mnt/d/phytium-dev/tftp

clean_all:
	@echo "remove dir ./output"
	@rm ./output -rf

