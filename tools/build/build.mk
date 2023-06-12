
# 为用户准备的提供的对象进行编译
.PHONY: all clean link_info


EXTRA_OBJS ?=

# 明确需要编译多少.a 文件
include $(PROJECT_DIR)/sdkconfig
ifneq ($(CONFIG_ARCH_NAME)/$(CONFIG_ARCH_EXCEPTION_STATE),/)
include $(SDK_DIR)/arch/$(subst ",,$(CONFIG_ARCH_NAME)/$(CONFIG_ARCH_EXCEPTION_STATE))/arch_compiler.mk
endif

IMAGE_OUT_NAME ?=  $(CONFIG_SOC_NAME)$(CONFIG_TARGET_TYPE_NAME)_$(CONFIG_ARCH_EXCEPTION_STATE)_$(CONFIG_BOARD_NAME)

# 明确需要在哪些路径进行编译
include $(SDK_DIR)/tools/build/sdk_components.mk

$(IMAGE_OUTPUT)/$(IMAGE_NAME).elf: $(BAREMETAL_LIBS) $(BUILD_OUT_PATH)/$(LIBS_FILE) $(EXTRA_OBJS) 
	@echo "  LD    $(IMAGE_OUT_NAME).elf"
	
ifeq ($(CONFIG_ENABLE_CXX),y)
	@$(CXX) $(ARCH_CPU_MARCH) $(ARCH_CPU_FPU)  $(ARCH_DEBUG) $(ARCH_OPTIMIZATION) $(EXTRA_OBJS) -T $(LIBS_OBJS) $(LDFLAGS)  \
		-Wl,-Map,"$(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).map" -Wl,--start-group $(LIBGCC) $(LIBC) $(LIBM) $(LIBCXX) -Wl,--whole-archive $(BAREMETAL_LIBS) \
		-Wl,--no-whole-archive $(EXTRALIBS) -Wl,--end-group  -o  $@
else
	@$(CC) $(ARCH_CPU_MARCH) $(ARCH_CPU_FPU)  $(ARCH_DEBUG) $(ARCH_OPTIMIZATION) $(EXTRA_OBJS) -T $(LIBS_OBJS) $(LDFLAGS)  \
		-Wl,-Map,"$(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).map" -Wl,--start-group $(LIBGCC) $(LIBC) $(LIBM) -Wl,--whole-archive $(BAREMETAL_LIBS) \
		-Wl,--no-whole-archive $(EXTRALIBS) -Wl,--end-group  -o  $@
endif
	@mv $(IMAGE_OUTPUT)/$(IMAGE_NAME).elf $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).elf
	@echo "  COPY    $@.bin"
	@$(OBJCOPY) -v -O binary   $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).elf $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).bin
	@echo "  -d    $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).asm"
	@$(OD) -d $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).elf > $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).asm
	@echo "  -S    $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).dis"
	@$(OD) -S $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).elf > $(IMAGE_OUTPUT)/$(IMAGE_OUT_NAME).dis
	@echo "	Soc is $(CONFIG_SOC_NAME)"
	@echo "	Execution state is $(CONFIG_ARCH_EXCEPTION_STATE)"


link_info:
	@echo LDFLAGS: $(LDFLAGS)
	@echo LIBGCC: $(LIBGCC)
	@echo LIBC: $(LIBC)
	@echo LIBM: $(LIBM)
	@echo BAREMETAL_LIBS: $(BAREMETAL_LIBS)

clean:
# 清除所有编译资源
	@rm -rf $(BUILD_OUT_PATH)
	@rm -rf $(IMAGE_OUTPUT)/*.elf
	@rm -rf $(IMAGE_OUTPUT)/*.bin
	@rm -rf $(IMAGE_OUTPUT)/*.map
	@rm -rf $(IMAGE_OUTPUT)/*.dis
	@rm -rf $(IMAGE_OUTPUT)/*.asm
	
	


