export STANDALONE_DIR=$(STANDALONE_SDK_ROOT)

include $(STANDALONE_DIR)/make/preconfig.mk
include $(STANDALONE_DIR)/make/complier.mk
include $(STANDALONE_DIR)/make/buildinfo.mk
include $(STANDALONE_DIR)/make/packsource.mk
include $(STANDALONE_DIR)/make/menuconfig.mk