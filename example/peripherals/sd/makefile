# 指定工程项目根目录为当前
PROJECT_DIR = $(CURDIR)
SDK_DIR ?= $(CURDIR)/../../..
-include $(PROJECT_DIR)/sdkconfig

USER_CSRC := main.c
USER_CSRC += src/cmd_sd.c
USER_INCLUDE := $(PROJECT_DIR)

ifeq ($(CONFIG_FSL_SDMMC_USE_FSDIF)$(CONFIG_FSL_SDMMC_USE_FSDIF_V2),y)
ifdef CONFIG_FSL_SDMMC_ENABLE_SD
USER_CSRC += src/sdif/sdif_tf_detect_example.c \
			 src/sdif/sdif_tf_read_write_example.c \
			 src/sdif/sdif_tf_partition_example.c \
			 src/sdif/sdif_tf_bench_example.c \
			 src/sdif/sdif_tf_cyclic_bench_example.c
endif
ifdef CONFIG_FSL_SDMMC_ENABLE_MMC
USER_CSRC += src/sdif/sdif_emmc_detect_example.c \
			 src/sdif/sdif_emmc_read_write_example.c \
			 src/sdif/sdif_emmc_bench_example.c \
			 src/sdif/sdif_emmc_cyclic_bench_example.c
endif
ifdef CONFIG_FSL_SDMMC_ENABLE_SDIO
USER_CSRC += src/sdif/sdif_sdio_detect_example.c
endif

USER_CSRC += src/sdif/sdif_common.c
USER_INCLUDE += $(PROJECT_DIR)/inc/sdif
endif

ifdef CONFIG_FSL_SDMMC_USE_FSDMMC
USER_CSRC += $(wildcard  src/sdmmc/*.c)
USER_INCLUDE += $(PROJECT_DIR)/inc/sdmmc
endif

include $(SDK_DIR)/tools/build/makeall.mk

USR_BOOT_DIR		?= /mnt/d/tftpboot
image:
	make all -j
	cp ./$(IMAGE_OUT_NAME).elf $(USR_BOOT_DIR)/baremetal.elf
ifdef CONFIG_OUTPUT_BINARY
	cp ./$(IMAGE_OUT_NAME).bin $(USR_BOOT_DIR)/baremetal.bin
endif