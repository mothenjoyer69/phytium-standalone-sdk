include $(PROJECT_DIR)/sdkconfig

ifdef CONFIG_ENABLE_FDC_DP_USE_LIB

ifdef CONFIG_TARGET_ARMV8_AARCH64
	DCDP_LIBS += $(SDK_DIR)/drivers/media/fdcdp_lib/fdcdp_standalone_a64.a
else
	DCDP_LIBS += $(SDK_DIR)/drivers/media/fdcdp_lib/fdcdp_standalone_a32.a
endif

BAREMETAL_LIBS += $(DCDP_LIBS)

ifneq ("$(MAKECMDGOALS)","clean")
ifdef IDE_EXPORT
$(shell echo $(DCDP_LIBS) >> $(PROJECT_DIR)/$(DRY_RUN_SRC_OUT_NAME))
endif #IDE_EXPORT
endif


endif
