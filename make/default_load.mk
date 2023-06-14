EG_CONFIGS_DIR ?= $(PROJECT_DIR)/configs#不同平台备份配置信息

# 根据例程默认，编译各平台的镜像
.PHONY: load_e2000d_aarch32 load_e2000d_aarch64 load_e2000q_aarch32 load_e2000q_aarch64 backup_kconfig build_ft2004_aarch32 build_ft2004_aarch64 build_d2000_aarch32 build_d2000_aarch64 config_ft2004_aarch32 config_ft2004_aarch64 config_d2000_aarch32 config_d2000_aarch64

load_ft2004_aarch32:
	@echo $(BUILD_ALL_OUTPUT_DIR)
	exit
	@echo "========Load for FT2000/4 AARCH32 Start============="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_aarch32_eg_configs
	@echo "==============FT2000/4 AARCH32======================="

load_ft2004_aarch64:
	@echo "=======Load for FT2000/4 AARCH64 Start==============="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_aarch64_eg_configs
	@echo "==============FT2000/4 AARCH64======================="

load_d2000_aarch32:
	@echo "=======Load for D2000 AARCH32===================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_aarch32_eg_configs
	@echo "==============D2000 AARCH32======================="

load_d2000_aarch64:
	@echo "========Load for D2000 AARCH64==================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_aarch64_eg_configs
	@echo "==============D2000 AARCH64========================="

load_e2000s_aarch32:
	@echo "=======Load for E2000S AARCH32===================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000s_aarch32_eg_configs
	@echo "==============E2000S AARCH32======================="

load_e2000s_aarch64:
	@echo "========Load for E2000S AARCH64==================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000s_aarch64_eg_configs
	@echo "==============E2000S AARCH64========================="

load_e2000d_aarch32:
	@echo "=======Load for E2000D AARCH32===================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000d_aarch32_eg_configs
	@echo "==============E2000D AARCH32======================="

load_e2000d_aarch64:
	@echo "========Load for E2000D AARCH64==================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000d_aarch64_eg_configs
	@echo "==============E2000D AARCH64========================="

load_e2000q_aarch32:
	@echo "=======Load for E2000Q AARCH32===================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000q_aarch32_eg_configs
	@echo "==============E2000Q AARCH32======================="

load_e2000q_aarch64:
	@echo "========Load for E2000Q AARCH64==================="
	make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000q_aarch64_eg_configs
	@echo "==============E2000Q AARCH64========================="

backup_kconfig:
ifdef CONFIG_TARGET_ARMV8_AARCH32 
ifdef CONFIG_TARGET_D2000
	cp sdkconfig ./configs/d2000_aarch32_eg_configs
endif
ifdef CONFIG_TARGET_F2000_4
	cp sdkconfig ./configs/ft2004_aarch32_eg_configs
endif
ifdef CONFIG_TARGET_E2000S
	cp sdkconfig ./configs/e2000s_aarch32_eg_configs
endif
ifdef CONFIG_TARGET_E2000D
	cp sdkconfig ./configs/e2000d_aarch32_eg_configs
endif
ifdef CONFIG_TARGET_E2000Q
	cp sdkconfig ./configs/e2000q_aarch32_eg_configs
endif
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64 
ifdef CONFIG_TARGET_D2000
	cp sdkconfig ./configs/d2000_aarch64_eg_configs
endif
ifdef CONFIG_TARGET_F2000_4
	cp sdkconfig ./configs/ft2004_aarch64_eg_configs
endif
ifdef CONFIG_TARGET_E2000S
	cp sdkconfig ./configs/e2000s_aarch64_eg_configs
endif
ifdef CONFIG_TARGET_E2000D
	cp sdkconfig ./configs/e2000d_aarch64_eg_configs
endif
ifdef CONFIG_TARGET_E2000Q
	cp sdkconfig ./configs/e2000q_aarch64_eg_configs
endif
endif

config_ft2004_aarch32: lddefconfig genconfig clean
config_ft2004_aarch64: lddefconfig genconfig clean
config_d2000_aarch32: lddefconfig genconfig clean
config_d2000_aarch64: lddefconfig genconfig clean
config_e2000d_aarch32: lddefconfig genconfig clean
config_e2000d_aarch64: lddefconfig genconfig clean
config_e2000q_aarch32: lddefconfig genconfig clean
config_e2000q_aarch64: lddefconfig genconfig clean

.PHONY: save_d2000_demo_config load_d2000_demo_aarch64_config load_d2000_demo_aarch32_config
.PHONY: save_ft2004_test_config load_ft2004_test_aarch64_config load_ft2004_test_aarch32_config
.PHONY: save_e2000ds_test_a_config load_e2000ds_test_a_aarch64_config load_e2000ds_test_a_aarch32_config
.PHONY: save_e2000ds_test_b_config load_e2000ds_test_b_aarch64_config load_e2000ds_test_b_aarch32_config
.PHONY: save_e2000ds_test_c_config load_e2000ds_test_c_aarch64_config load_e2000ds_test_c_aarch32_config

# save configure for specific board
save_d2000_demo_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/d2000_demo_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/d2000_demo_aarch32_config -f
endif

save_ft2004_test_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/ft2004_test_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/ft2004_test_aarch32_config -f
endif

save_e2000ds_test_a_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000ds_test_a_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000ds_test_a_aarch32_config -f
endif

save_e2000ds_test_b_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000ds_test_b_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000ds_test_b_aarch32_config -f
endif

save_e2000ds_test_c_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000ds_test_c_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000ds_test_c_aarch32_config -f
endif

# load configure of specific board
load_d2000_demo_aarch64_config:
	@echo "=======Load for D2000 Demo AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_demo_aarch64_config
	@echo "==============D2000 Demo AARCH64======================"

load_d2000_demo_aarch32_config:
	@echo "=======Load for D2000 Demo AARCH32===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/d2000_demo_aarch32_config
	@echo "==============D2000 Demo AARCH32======================"

load_ft2004_test_aarch64_config:
	@echo "=======Load for FT2000/4 Test AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_test_aarch64_config
	@echo "==============FT2000/4 Test A AARCH64======================"

load_ft2004_test_aarch32_config:
	@echo "=======Load for FT2000/4 Test AARCH32===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/ft2004_test_aarch32_config
	@echo "==============FT2000/4 Test AARCH32======================"

load_e2000ds_test_a_aarch64_config:
	@echo "=======Load for E2000D/S Test A AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000ds_test_a_aarch64_config
	@echo "==============E2000D/S Test A AARCH64======================"

load_e2000ds_test_a_aarch32_config:
	@echo "=======Load for E2000D/S Test A AARCH32===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000ds_test_a_aarch32_config
	@echo "==============E2000D/S Test A AARCH32======================"

load_e2000ds_test_b_aarch64_config:
	@echo "=======Load for E2000D/S Test B AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000ds_test_b_aarch64_config
	@echo "==============E2000D/S Test B AARCH64======================"

load_e2000ds_test_b_aarch32_config:
	@echo "=======Load for E2000D/S Test B AARCH32===================="
	@@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000ds_test_b_aarch32_config
	@echo "==============E2000D/S Test B AARCH32======================"

load_e2000ds_test_c_aarch64_config:
	@echo "=======Load for E2000D/S Test C AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000ds_test_c_aarch64_config
	@echo "==============E2000D/S Test C AARCH64======================"

load_e2000ds_test_c_aarch32_config:
	@echo "=======Load for E2000D/S Test C AARCH32===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000ds_test_c_aarch32_config
	@echo "==============E2000D/S Test C AARCH32======================"

.PHONY: save_e2000d_demo_config load_e2000d_demo_aarch64_config load_e2000d_demo_aarch32_config

# save configure for specific board
save_e2000d_demo_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000d_demo_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000d_demo_aarch32_config -f
endif

save_e2000q_demo_config:
ifdef CONFIG_TARGET_ARMV8_AARCH64
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000q_demo_aarch64_config -f
else
	cp $(PROJECT_DIR)/sdkconfig $(EG_CONFIGS_DIR)/e2000q_demo_aarch32_config -f
endif

# load configure of specific board
load_e2000d_demo_aarch64_config:
	@echo "=======Load for E2000D Demo AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000d_demo_aarch64_config
	@echo "==============E2000D Demo AARCH64======================"

load_e2000d_demo_aarch32_config:
	@echo "=======Load for E2000D Demo AARCH32===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000d_demo_aarch32_config
	@echo "==============E2000D Demo AARCH32======================"

load_e2000q_demo_aarch64_config:
	@echo "=======Load for E2000Q Demo AARCH64===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000q_demo_aarch64_config
	@echo "==============E2000Q Demo AARCH64======================"

load_e2000q_demo_aarch32_config:
	@echo "=======Load for E2000Q Demo AARCH32===================="
	@make ldconfig LDCONFIG_ARG=$(EG_CONFIGS_DIR)/e2000q_demo_aarch32_config
	@echo "==============E2000Q Demo AARCH32======================"