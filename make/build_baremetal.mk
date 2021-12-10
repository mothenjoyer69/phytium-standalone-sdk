export STANDALONE_DIR=$(STANDALONE_SDK_ROOT)

include $(STANDALONE_DIR)/make/preconfig.mk
# include componet makefile
include $(STANDALONE_DIR)/standalone.mk
include $(STANDALONE_DIR)/lib/lib.mk
include $(STANDALONE_DIR)/third-party/third-party.mk
include $(STANDALONE_DIR)/tests/tests.mk
include $(STANDALONE_DIR)/make/ld.mk
include $(STANDALONE_DIR)/make/complier.mk
include $(STANDALONE_DIR)/make/buildinfo.mk
include $(STANDALONE_DIR)/make/packsource.mk
include $(STANDALONE_DIR)/make/menuconfig.mk
include $(STANDALONE_DIR)/make/build_all.mk
include $(STANDALONE_DIR)/tools/console/console.mk
