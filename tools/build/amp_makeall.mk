# 定义环境变量用于承接sdk的路径
SDK_DIR ?= $(CURDIR)/../..
TOOLS_BUILD_DIR ?= $(SDK_DIR)/tools/build
PROJECT_DIR ?= $(CURDIR)
AMP_PATH ?= 
AMP_PACK_NAME ?= packed.bin

# 编译中间文件输出的路径
BUILD_OUT_PATH ?= $(PROJECT_DIR)/build


.PHONY: all clean

export SDK_DIR
ifneq ($(wildcard $(SDK_DIR)/tools/build_baremetal.mk),)
$(error SDK_DIR/tools/build_baremetal.mk dose not exist)
endif

ifneq ($(wildcard $(AMP_PATH)),)
    $(info AMP_PATH exists: $(AMP_PATH))
else
    $(error AMP_PATH does not exist: $(AMP_PATH))
endif

AMP_IMG_EXPORT_IMG ?= $(PROJECT_DIR)/$(AMP_PACK_NAME)

# 增加boot code 编译功能

menuconfig:
	$(MAKE) -C $(SDK_DIR)/tools/build/boot_code menuconfig

memory_check:
	python3 $(TOOLS_BUILD_DIR)/py_tools/amp_memory_checker.py $(AMP_PATH) || exit 1

amp_compiler: memory_check
	@for path in $(AMP_PATH); do \
        echo "Compiling $$path..."; \
		make -C $$path all -j; \
        elf_file=$$(find $$path -name "*.elf"); \
		echo $$elf_file; \
		if [ -z "$$elf_file" ]; then \
			echo "Error: no elf file found in $$path"; \
			exit 1; \
		fi; \
	done;

AMP_ELF_FILES := $(foreach dir, $(AMP_PATH), $(wildcard $(dir)/*.elf))

amp_pack: amp_compiler $(AMP_ELF_FILES)
	@echo AMP_ELF_FILES: $(AMP_ELF_FILES)
	@echo AMP_PATH : $(AMP_PATH)
	python3 $(TOOLS_BUILD_DIR)/py_tools/amp_elf_pack.py $(AMP_PATH)



	
# build boot code
all: amp_pack
	$(MAKE) -C $(SDK_DIR)/tools/build/boot_code all AMP_PROJECT_PATH="$(PROJECT_DIR)" BUILD_OUT_PATH="$(BUILD_OUT_PATH)"  AMP_IMG_EXPORT_IMG="$(AMP_IMG_EXPORT_IMG)"


clean:
	$(MAKE) -C $(SDK_DIR)/tools/build/boot_code AMP_PROJECT_PATH="$(PROJECT_DIR)" BUILD_OUT_PATH="$(BUILD_OUT_PATH)" AMP_IMG_EXPORT_IMG="$(AMP_IMG_EXPORT_IMG)" clean
	@for path in $(AMP_PATH); do \
        echo "clean $$path..."; \
		make -C $$path clean; \
	done;

backup_kconfig:
	$(MAKE) -C $(SDK_DIR)/tools/build/boot_code backup_kconfig AMP_PROJECT_PATH="$(PROJECT_DIR)" BUILD_OUT_PATH="$(BUILD_OUT_PATH)"  AMP_IMG_EXPORT_IMG="$(AMP_IMG_EXPORT_IMG)"

