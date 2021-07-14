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
	$(SDK_ROOT)/lib/Kconfiglib/menuconfig.py
	$(SDK_ROOT)/lib/Kconfiglib/genconfig.py

# backup current configs
oldconfig:
	$(SDK_ROOT)/lib/Kconfiglib/oldconfig.py

# write configuration where all symbols and set as
#	default val
alldefconfig:
	$(SDK_ROOT)/lib/Kconfiglib/alldefconfig.py

# # Saves a minimal configuration file that only lists symbols that differ in value
# #	from their defaults
savedefconfig:
	$(SDK_ROOT)/lib/Kconfiglib/savedefconfig.py

lddefconfig:
	cp $(SDK_ROOT)/configs/$(DEF_KCONFIG) ./$(KCONFIG_CONFIG) -f
	@echo "get default configs at " $(SDK_ROOT)/configs/$(DEF_KCONFIG)
