#
# @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
#  
# SPDX-License-Identifier: Apache-2.0.
# 
# @Date: 2021-05-31 16:54:49
# @LastEditTime: 2021-05-31 16:55:15
# @Description:  This files is for baremetal build config
# 
# @Modify History: 
#  Ver   Who        Date         Changes
# ----- ------     --------    --------------------------------------
#

.PHONY: menuconfig oldconfig alldefconfig savedefconfig lddefconfig
menuconfig:
<<<<<<< HEAD
	$(SDK_ROOT)/lib/Kconfiglib/menuconfig.py
	$(SDK_ROOT)/lib/Kconfiglib/genconfig.py

# backup current configs
oldconfig:
	$(SDK_ROOT)/lib/Kconfiglib/oldconfig.py
=======
	$(STANDALONE_DIR)/lib/Kconfiglib/menuconfig.py
	$(STANDALONE_DIR)/lib/Kconfiglib/genconfig.py

# backup current configs
oldconfig:
	$(STANDALONE_DIR)/lib/Kconfiglib/oldconfig.py
>>>>>>> 4776a074321a99ac83b64b98583272e23e73bd4d

# write configuration where all symbols and set as
#	default val
alldefconfig:
<<<<<<< HEAD
	$(SDK_ROOT)/lib/Kconfiglib/alldefconfig.py
=======
	$(STANDALONE_DIR)/lib/Kconfiglib/alldefconfig.py
>>>>>>> 4776a074321a99ac83b64b98583272e23e73bd4d

# # Saves a minimal configuration file that only lists symbols that differ in value
# #	from their defaults
savedefconfig:
<<<<<<< HEAD
	$(SDK_ROOT)/lib/Kconfiglib/savedefconfig.py

lddefconfig:
	cp $(SDK_ROOT)/configs/$(DEF_KCONFIG) ./$(KCONFIG_CONFIG) -f
	@echo "get default configs at " $(SDK_ROOT)/configs/$(DEF_KCONFIG)
=======
	$(STANDALONE_DIR)/lib/Kconfiglib/savedefconfig.py

lddefconfig:
	cp $(STANDALONE_DIR)/configs/$(DEF_KCONFIG) ./$(KCONFIG_CONFIG) -f
	@echo "get default configs at " $(STANDALONE_DIR)/configs/$(DEF_KCONFIG)
>>>>>>> 4776a074321a99ac83b64b98583272e23e73bd4d
