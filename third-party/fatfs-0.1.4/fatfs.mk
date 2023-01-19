FATFS_BM_DIR := $(STANDALONE_DIR)/third-party/fatfs-0.1.4

INC_DIR += $(FATFS_BM_DIR) \
		   $(FATFS_BM_DIR)/port \
		   $(FATFS_BM_DIR)/utils

SRC_DIR += $(FATFS_BM_DIR) \
		   $(FATFS_BM_DIR)/port \
		   $(FATFS_BM_DIR)/utils

ifdef CONFIG_FATFS_RAM_DISK
	INC_DIR += $(FATFS_BM_DIR)/port/ram
	SRC_DIR += $(FATFS_BM_DIR)/port/ram
endif #CONFIG_FATFS_RAM_DISK

ifdef CONFIG_FATFS_SDMMC
	INC_DIR += $(FATFS_BM_DIR)/port/sdmmc
	SRC_DIR += $(FATFS_BM_DIR)/port/sdmmc
endif #CONFIG_FATFS_SDMMC

ifdef CONFIG_USE_BAREMETAL
	INC_DIR += $(FATFS_BM_DIR)/osal
	SRC_DIR += $(FATFS_BM_DIR)/osal

	ifdef CONFIG_FATFS_USB
		INC_DIR += $(FATFS_BM_DIR)/port/fusb
		SRC_DIR += $(FATFS_BM_DIR)/port/fusb
	endif

	ifdef CONFIG_FATFS_FSATA
		INC_DIR += $(FATFS_BM_DIR)/port/fsata_controller
		SRC_DIR += $(FATFS_BM_DIR)/port/fsata_controller
	endif 

	ifdef CONFIG_FATFS_FSATA_PCIE
		INC_DIR += $(FATFS_BM_DIR)/port/fsata_pcie
		SRC_DIR += $(FATFS_BM_DIR)/port/fsata_pcie
	endif 
endif #CONFIG_USE_BAREMETAL