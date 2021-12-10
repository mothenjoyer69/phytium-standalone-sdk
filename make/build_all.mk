# /*
#  * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
#  *  
#  * SPDX-License-Identifier: Apache-2.0.
#  * 
#  * @Date: 2021-10-28 14:51:27
#  * @LastEditTime: 2021-10-28 15:04:55
#  * @Description:  This files is for build images for all platform
#  * 
#  * @Modify History: 
#  *  Ver   Who        Date         Changes
#  * ----- ------     --------    --------------------------------------
#  */

BUILD_ALL_DIR := $(STANDALONE_DIR)/tools/build_all_app/output
CUR_EG = $(notdir $(shell pwd))
BUILD_ALL_OUTPUT_DIR := $(BUILD_ALL_DIR)
EG_CONFIGS_DIR := ./configs

# 根据setup生成例程默认配置
.PHONY: eg_setup_ft2004_aarch32 eg_setup_ft2004_aarch64 eg_setup_d2000_aarch32 eg_setup_d2000_aarch64 eg_setup_all
eg_setup_ft2004_aarch32:
	make config_ft2004_aarch32
	make setup
	make -j && cp ./sdkconfig $(EG_CONFIGS_DIR)/ft2004_aarch32_eg_configs -f && ls $(EG_CONFIGS_DIR)/ft2004_aarch32_eg_configs -l

eg_setup_ft2004_aarch64:
	make config_ft2004_aarch64
	make setup
	make -j && cp ./sdkconfig $(EG_CONFIGS_DIR)/ft2004_aarch64_eg_configs -f && ls $(EG_CONFIGS_DIR)/ft2004_aarch64_eg_configs -l

eg_setup_d2000_aarch32:
	make config_d2000_aarch32
	make setup
	make -j && cp ./sdkconfig $(EG_CONFIGS_DIR)/d2000_aarch32_eg_configs -f && ls $(EG_CONFIGS_DIR)/d2000_aarch32_eg_configs -l

eg_setup_d2000_aarch64:
	make config_d2000_aarch64
	make setup
	make -j && cp ./sdkconfig $(EG_CONFIGS_DIR)/d2000_aarch64_eg_configs -f && ls $(EG_CONFIGS_DIR)/d2000_aarch64_eg_configs -l

eg_setup_e2000_aarch32:
	make config_e2000_aarch32
	make setup
	make -j && cp ./sdkconfig $(EG_CONFIGS_DIR)/e2000_aarch32_eg_configs -f && ls $(EG_CONFIGS_DIR)/e2000_aarch32_eg_configs -l

eg_setup_e2000_aarch64:
	make config_e2000_aarch64
	make setup
	make -j && cp ./sdkconfig $(EG_CONFIGS_DIR)/e2000_aarch64_eg_configs -f && ls $(EG_CONFIGS_DIR)/e2000_aarch64_eg_configs -l

.PHONY: eg_setup_ft2004 eg_setup_d2000 eg_setup_e2000
eg_setup_ft2004: eg_setup_ft2004_aarch32 eg_setup_ft2004_aarch64
eg_setup_d2000: eg_setup_d2000_aarch32 eg_setup_d2000_aarch64
eg_setup_e2000: eg_setup_e2000_aarch32 eg_setup_e2000_aarch64

# 根据例程默认，编译各平台的镜像
.PHONY: build_ft2004_aarch32 build_ft2004_aarch64 build_d2000_aarch32 build_d2000_aarch64 load_ft2004_aarch32 load_ft2004_aarch64 load_d2000_aarch32 load_d2000_aarch64
.PHONY: load_e2000_aarch32 load_e2000_aarch64 backup_kconfig

load_ft2004_aarch32:
	@echo $(BUILD_ALL_OUTPUT_DIR)
	exit
	@echo "========Load for FT2000/4 AARCH32 Start============="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_aarch32_eg_configs
	@echo "==============FT2000/4 AARCH32======================="

load_ft2004_aarch64:
	@echo "=======Load for FT2000/4 AARCH64 Start==============="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_aarch64_eg_configs
	@echo "==============FT2000/4 AARCH64======================="

load_d2000_aarch32:
	@echo "=======Load for D2000 AARCH32===================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_aarch32_eg_configs
	@echo "==============D2000 AARCH32======================="

load_d2000_aarch64:
	@echo "========Load for D2000 AARCH64==================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_aarch64_eg_configs
	@echo "==============D2000 AARCH64========================="

load_e2000_aarch32:
	@echo "=======Load for E2000 AARCH32===================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000_aarch32_eg_configs
	@echo "==============E2000 AARCH32======================="

load_e2000_aarch64:
	@echo "========Load for E2000 AARCH64==================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000_aarch64_eg_configs
	@echo "==============E2000 AARCH64========================="



build_ft2004_aarch32:
	@echo $(BUILD_ALL_OUTPUT_DIR)
	exit
	@echo "========Building for FT2000/4 AARCH32 Start============="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_aarch32_eg_configs
	make clean && make -j && mv ./*.elf $(BUILD_ALL_OUTPUT_DIR)/ft2004_aarch32_$(CUR_EG).elf -f
	@echo "==============FT2000/4 AARCH32======================="

build_ft2004_aarch64:
	@echo "=======Building for FT2000/4 AARCH64 Start==============="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_aarch64_eg_configs
	make clean && make -j && mv ./*.elf $(BUILD_ALL_OUTPUT_DIR)/ft2004_aarch64_$(CUR_EG).elf -f
	@echo "==============FT2000/4 AARCH64======================="

build_d2000_aarch32:
	@echo "=======Building for D2000 AARCH32===================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_aarch32_eg_configs
	make clean && make -j && mv ./*.elf $(BUILD_ALL_OUTPUT_DIR)/d2000_aarch32_$(CUR_EG).elf -f
	@echo "==============D2000 AARCH32======================="

build_d2000_aarch64:
	@echo "========Building for D2000 AARCH64==================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_aarch64_eg_configs
	make clean && make -j && mv ./*.elf $(BUILD_ALL_OUTPUT_DIR)/d2000_aarch64_$(CUR_EG).elf -f
	@echo "==============D2000 AARCH64========================="

build_e2000_aarch32:
	@echo "=======Building for E2000 AARCH32===================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000_aarch32_eg_configs
	make clean && make -j && mv ./*.elf $(BUILD_ALL_OUTPUT_DIR)/e2000_aarch32_$(CUR_EG).elf -f
	@echo "==============E2000 AARCH32======================="

build_e2000_aarch64:
	@echo "========Building for E2000 AARCH64==================="
	@mkdir $(BUILD_ALL_OUTPUT_DIR) -p
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000_aarch64_eg_configs
	make clean && make -j && mv ./*.elf $(BUILD_ALL_OUTPUT_DIR)/e2000_aarch64_$(CUR_EG).elf -f
	@echo "==============E2000 AARCH64========================="


backup_kconfig:
ifdef CONFIG_TARGET_ARMV8_AARCH32 
ifdef CONFIG_TARGET_D2000
	cp sdkconfig ./configs/d2000_aarch32_eg_configs
endif
ifdef CONFIG_TARGET_F2000_4
	cp sdkconfig ./configs/ft2004_aarch32_eg_configs
endif
ifdef CONFIG_TARGET_E2000
	cp sdkconfig ./configs/e2000_aarch32_eg_configs
endif
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64 
ifdef CONFIG_TARGET_D2000
	cp sdkconfig ./configs/d2000_aarch64_eg_configs
endif
ifdef CONFIG_TARGET_F2000_4
	cp sdkconfig ./configs/ft2004_aarch64_eg_configs
endif
ifdef CONFIG_TARGET_E2000
	cp sdkconfig ./configs/e2000_aarch64_eg_configs
endif
endif



setup:
	make setconfig SETCONFIG_ARG="$(USR_CONFIGS)"