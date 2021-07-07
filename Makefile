PROFILE_PATH ?= ~/.profile
STANDALONE_ROOT ?= $(shell pwd)
INSTALL_PATH ?= $(STANDALONE_ROOT)/tools/

A32_CC_PACK ?=  $(STANDALONE_ROOT)/tools/gcc-arm-none-eabi-10-2020-q4-major-x86_64-linux.tar.bz2
A32_CC_URL ?= https://developer.arm.com/-/media/Files/downloads/gnu-rm/10-2020q4/gcc-arm-none-eabi-10-2020-q4-major-x86_64-linux.tar.bz
AARCH32_CROSS_PATH ?= $(STANDALONE_ROOT)/tools/gcc-arm-none-eabi-10-2020-q4-major

A64_CC_PACK ?=  $(STANDALONE_ROOT)/tools/gcc-arm-10.2-2020.11-x86_64-aarch64-none-elf.tar.xz
A64_CC_URL ?= https://developer.arm.com/-/media/Files/downloads/gnu-a/10.2-2020.11/binrel/gcc-arm-10.2-2020.11-x86_64-aarch64-none-elf.tar.xz
AARCH64_CROSS_PATH ?= $(STANDALONE_ROOT)/tools/gcc-arm-10.2-2020.11-x86_64-aarch64-none-elf

.PHONY: uninstall setup register a32cc_register a32cc_offline a32cc_online a64cc_register a64cc_offline a64cc_online

uninstall:
	$(shell sed -i '/export SDK_ROOT=/d' $(PROFILE_PATH))
	$(shell sed -i '/export AARCH32_CROSS_PATH=/d' $(PROFILE_PATH))
	$(shell sed -i '/export PATH=\$$PATH:\$$AARCH32_CROSS_PATH/d' $(PROFILE_PATH))
	$(shell sed -i '/export AARCH64_CROSS_PATH=/d' $(PROFILE_PATH))
	$(shell sed -i '/export PATH=\$$PATH:\$$AARCH64_CROSS_PATH/d' $(PROFILE_PATH))
	@echo ======Uninstall Standalone SDK successed !!!

setup:
# make sure sdk scripts are executable
	$(shell chmod +x $(STANDALONE_ROOT)/*.sh --silent)
	$(shell chmod +x $(STANDALONE_ROOT)/scripts/*.sh --silent)
	$(shell chmod +x $(STANDALONE_ROOT)/make/*.mk --silent)
	$(shell chmod +x $(STANDALONE_ROOT)/tools/Kconfiglib/*.py --silent)
	@echo ======Standalone SDK Setup Done !!!

register:
	$(shell echo "export SDK_ROOT=$(STANDALONE_ROOT)" >> $(PROFILE_PATH))
	@echo ======Install Standalone SDK at $(STANDALONE_ROOT) !!!

a32cc_register:
	$(shell echo "export AARCH32_CROSS_PATH=$(AARCH32_CROSS_PATH)" >> $(PROFILE_PATH))
	$(shell echo "export PATH=\$$PATH:\$$AARCH32_CROSS_PATH/bin">> $(PROFILE_PATH))
	@echo ======Install AARCH32 Compiler at $(AARCH32_CROSS_PATH) !!!

a32cc_offline:
ifeq ("$(wildcard $(AARCH32_CROSS_PATH))", "$(AARCH32_CROSS_PATH)")
	@echo ======AARCH32 Compiler Already Installed !!!
else
ifeq ("$(wildcard $(A32_CC_PACK))", "$(A32_CC_PACK)")
	@tar -C $(INSTALL_PATH) -jxvf $(A32_CC_PACK)
else
	$(error error, Please put $(A32_CC_PACK) first!!)
endif
endif

a32cc_online:
	$(shell  [ ! -d $(AARCH32_CROSS_PATH) ] && \
		     [ ! -f $(A32_CC_PACK) ] && \
			  wget -P $(A32_CC_PACK) $(A32_CC_URL))
	make a32cc_offline

a64cc_register:
	$(shell echo "export AARCH64_CROSS_PATH=$(AARCH64_CROSS_PATH)" >> $(PROFILE_PATH))
	$(shell echo "export PATH=\$$PATH:\$$AARCH64_CROSS_PATH/bin">> $(PROFILE_PATH))
	@echo ======Install AARCH64 Compiler at $(AARCH64_CROSS_PATH) !!!

a64cc_offline:
ifeq ("$(wildcard $(AARCH64_CROSS_PATH))", "$(AARCH64_CROSS_PATH)")
	@echo ======AARCH64 Compiler Already Installed !!!
else
ifeq ("$(wildcard $(A64_CC_PACK))", "$(A64_CC_PACK)")
	@tar -C $(INSTALL_PATH) -vxf $(A64_CC_PACK)
else
	$(error error, Please put $(A64_CC_PACK) first!!)
endif
endif

a64cc_online:
	$(shell  [ ! -d $(AARCH64_CROSS_PATH) ] && \
		     [ ! -f $(A64_CC_PACK) ] && \
			  wget -P $(A64_CC_PACK) $(A64_CC_URL))
	make a64cc_offline

.PHONY: install_offline install_online
install_offline: 
	@chmod +x ./install_offline.sh ./register.sh
	./install_offline.sh
	./register.sh

install_online: 
	@chmod +x ./install_online.sh ./register.sh
	./install_online.sh
	./register.sh