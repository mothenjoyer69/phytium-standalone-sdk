# 为用户准备的提供的对象进行编译
.PHONY: newlibc.a newlibm.a newlibc_clean newlibm_clean

define invoke_make_in_directory 
	@echo "         $(1)"
    @$(MAKE) -C $(SDK_DIR)/$(1) -f $(2) SDK_DIR="$(SDK_DIR)" PROJECT_DIR="$(PROJECT_DIR)" BUILD_OUT_PATH="$(BUILD_OUT_PATH)" $(4) $(3) LIBS_NAME=$@
endef


ifeq ($(CONFIG_ARCH_ARMV8_AARCH64),y)
$(BUILD_OUT_PATH)/fdcdp_standalone_a64.a: fdcdp_standalone_a64.a
fdcdp_standalone_a64.a:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,all,)
fdcdp_standalone_a64_debug:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,debug,)
fdcdp_standalone_a64_info:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,compiler_info,)

else
ifeq ($(CONFIG_MFLOAT_ABI_SOFTFP),y)
$(BUILD_OUT_PATH)/fdcdp_standalone_soft_a32.a: fdcdp_standalone_soft_a32.a
fdcdp_standalone_soft_a32.a:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,all,)
fdcdp_standalone_soft_a32_debug:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,debug,)
fdcdp_standalone_soft_a32_info:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,compiler_info,)

else
$(BUILD_OUT_PATH)/fdcdp_standalone_hard_a32.a: fdcdp_standalone_hard_a32.a
fdcdp_standalone_hard_a32.a:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,all,)
fdcdp_standalone_hard_a32_debug:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,debug,)
fdcdp_standalone_hard_a32_info:
	$(call invoke_make_in_directory,drivers/media/fdcdp,makefile,compiler_info,)

endif

endif