# Compiling all examples
TOPTARGETS := all clean build_all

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
			$(STANDALONE_SDK_ROOT)/baremetal/example/spi_test \
			$(STANDALONE_SDK_ROOT)/baremetal/example/fpl011



$(TOPTARGETS): $(SUBDIRS)
	@for DIR in $(SUBDIRS); do \
	echo -e "\033[44;37;1m +++ Compiling $$DIR...\033[0m"; \
	cd $$DIR; \
	$(MAKE) $$DIR $(MAKECMDGOALS) >/dev/null || exit $$?; \
	echo -e "\033[44;37;1m +++ Compiled OK $$DIR...\033[0m"; \
	done



.PHONY: $(TOPTARGETS) $(SUBDIRS) copy_to_target_file

copy_to_target_file:
	@cp -r ./output/* /mnt/d/tftboot

clean_all:
	@echo "remove dir ./output"
	@rm ./output -rf