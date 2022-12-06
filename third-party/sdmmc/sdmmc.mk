SDMMC_BM_DIR := $(STANDALONE_DIR)/third-party/sdmmc

INC_DIR += $(SDMMC_BM_DIR)/include \
		   $(SDMMC_BM_DIR)/port 
SRC_DIR += $(SDMMC_BM_DIR) \
		   $(SDMMC_BM_DIR)/port 

ifdef CONFIG_USE_BAREMETAL

INC_DIR += $(SDMMC_BM_DIR)/osal
SRC_DIR += $(SDMMC_BM_DIR)/osal

	ifdef CONFIG_SDMMC_USE_FSDMMC
	
	INC_DIR += $(SDMMC_BM_DIR)/port/fsdmmc
	SRC_DIR += $(SDMMC_BM_DIR)/port/fsdmmc

	endif #CONFIG_SDMMC_USE_FSDMMC

	ifdef CONFIG_SDMMC_USE_FSDIO

	INC_DIR += $(SDMMC_BM_DIR)/port/fsdio
	SRC_DIR += $(SDMMC_BM_DIR)/port/fsdio

	endif #CONFIG_SDMMC_USE_FSDIO

endif #CONFIG_USE_BAREMETAL

