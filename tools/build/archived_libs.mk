include $(PROJECT_DIR)/sdkconfig

ifdef CONFIG_ENABLE_FDC_DP_USE_LIB

ifdef CONFIG_TARGET_ARMV8_AARCH64
	BAREMETAL_LIBS += $(SDK_DIR)/drivers/media/fdcdp_lib/fdcdp_standalone_a64.a
else
	BAREMETAL_LIBS += $(SDK_DIR)/drivers/media/fdcdp_lib/fdcdp_standalone_a32.a
endif

endif
