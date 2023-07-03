#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

/* Project Configuration */

#define CONFIG_TARGET_NAME "e2000d_baremetal_a64"
/* end of Project Configuration */
#define CONFIG_USE_BAREMETAL

/* Platform Setting */

/* Arch Configuration */

/* CONFIG_TARGET_ARMV8_AARCH32 is not set */
#define CONFIG_TARGET_ARMV8_AARCH64
#define CONFIG_USE_CACHE
#define CONFIG_USE_MMU
/* CONFIG_MMU_DEBUG_PRINTS is not set */
#define CONFIG_FPEN
/* CONFIG_BOOT_WITH_FLUSH_CACHE is not set */
/* end of Arch Configuration */

/* Board Configuration */

/* CONFIG_TARGET_F2000_4 is not set */
/* CONFIG_TARGET_D2000 is not set */
/* CONFIG_TARGET_E2000Q is not set */
#define CONFIG_TARGET_E2000D
/* CONFIG_TARGET_E2000S is not set */
#define CONFIG_TARGET_E2000
#define CONFIG_DEFAULT_DEBUG_PRINT_UART1
/* CONFIG_DEFAULT_DEBUG_PRINT_UART0 is not set */
/* CONFIG_DEFAULT_DEBUG_PRINT_UART2 is not set */
/* end of Board Configuration */

/* Components Configuration */

/* CONFIG_USE_SPI is not set */
/* CONFIG_USE_QSPI is not set */
#define CONFIG_USE_GIC
#define CONFIG_ENABLE_GICV3
#define CONFIG_USE_SERIAL

/* Usart Configuration */

#define CONFIG_ENABLE_Pl011_UART
/* end of Usart Configuration */
/* CONFIG_USE_GPIO is not set */
/* CONFIG_USE_ETH is not set */
/* CONFIG_USE_CAN is not set */
/* CONFIG_USE_I2C is not set */
/* CONFIG_USE_TIMER is not set */
/* CONFIG_USE_MIO is not set */
#define CONFIG_USE_SDMMC
/* CONFIG_ENABLE_FSDMMC is not set */
#define CONFIG_ENABLE_FSDIO
/* CONFIG_USE_PCIE is not set */
/* CONFIG_USE_WDT is not set */
/* CONFIG_USE_DMA is not set */
/* CONFIG_USE_NAND is not set */
/* CONFIG_USE_RTC is not set */
/* CONFIG_USE_SATA is not set */
#define CONFIG_USE_USB
#define CONFIG_ENABLE_USB_FXHCI
/* CONFIG_USE_ADC is not set */
/* CONFIG_USE_PWM is not set */
/* CONFIG_USE_IPC is not set */
/* CONFIG_USE_MEDIA is not set */
/* CONFIG_USE_SCMI_MHU is not set */
/* end of Components Configuration */
/* end of Platform Setting */

/* Building Option */

/* Sdk common configuration */

/* CONFIG_LOG_VERBOS is not set */
/* CONFIG_LOG_DEBUG is not set */
/* CONFIG_LOG_INFO is not set */
/* CONFIG_LOG_WARN is not set */
#define CONFIG_LOG_ERROR
/* CONFIG_LOG_NONE is not set */
/* CONFIG_LOG_EXTRA_INFO is not set */
/* CONFIG_LOG_DISPALY_CORE_NUM is not set */
/* CONFIG_BOOTUP_DEBUG_PRINTS is not set */
#define CONFIG_USE_DEFAULT_INTERRUPT_CONFIG
#define CONFIG_INTERRUPT_ROLE_MASTER
/* CONFIG_INTERRUPT_ROLE_SLAVE is not set */
/* end of Sdk common configuration */

/* Image information configuration */

/* CONFIG_IMAGE_INFO is not set */
/* end of Image information configuration */

/* Linker Options */

/* CONFIG_AARCH32_RAM_LD is not set */
#define CONFIG_AARCH64_RAM_LD
/* CONFIG_USER_DEFINED_LD is not set */
#define CONFIG_LINK_SCRIPT_ROM
#define CONFIG_ROM_START_UP_ADDR 0x80100000
#define CONFIG_ROM_SIZE_MB 1
#define CONFIG_LINK_SCRIPT_RAM
#define CONFIG_RAM_START_UP_ADDR 0x81000000
#define CONFIG_RAM_SIZE_MB 64
#define CONFIG_HEAP_SIZE 2
#define CONFIG_STACK_SIZE 0x400
#define CONFIG_FPU_STACK_SIZE 0x1000
/* end of Linker Options */

/* Compiler Options */

/* Cross-Compiler Setting */

#define CONFIG_GCC_OPTIMIZE_LEVEL 0
/* CONFIG_USE_EXT_COMPILER is not set */
/* CONFIG_USE_KLIN_SYS is not set */
/* end of Cross-Compiler Setting */
#define CONFIG_OUTPUT_BINARY
/* end of Compiler Options */
/* CONFIG_AUTO_GENERATE_MK_DEP is not set */
/* end of Building Option */

/* Library Configuration */

#define CONFIG_USE_NEW_LIBC
/* end of Library Configuration */

/* Third-Party Configuration */

/* CONFIG_USE_LWIP is not set */
#define CONFIG_USE_LETTER_SHELL

/* Letter shell configuration */

#define CONFIG_LS_PL011_UART
#define CONFIG_DEFAULT_LETTER_SHELL_USE_UART1
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART0 is not set */
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART2 is not set */
/* end of Letter shell configuration */
/* CONFIG_USE_AMP is not set */
#define CONFIG_USE_SDMMC_CMD

/* Sdmmc configuration */

/* CONFIG_SDMMC_USE_FSDMMC is not set */
#define CONFIG_SDMMC_USE_FSDIO
/* end of Sdmmc configuration */
/* CONFIG_USE_YMODEM is not set */
/* CONFIG_USE_SFUD is not set */
#define CONFIG_USE_BACKTRACE
#define CONFIG_USE_FATFS_0_1_4

/* Fatfs configuration (0.1.4) */

#define CONFIG_FATFS_RAM_DISK

/* RAM Disk Configuration */

#define CONFIG_FATFS_RAM_DISK_BASE 0xa0000000
#define CONFIG_FATFS_RAM_DISK_SIZE_MB 500
#define CONFIG_FATFS_RAM_DISK_SECTOR_SIZE_BYTE 512
/* end of RAM Disk Configuration */
#define CONFIG_FATFS_SDMMC
#define CONFIG_FATFS_SDMMC_FSDIO_TF
#define CONFIG_FATFS_SDMMC_FSDIO_EMMC
/* CONFIG_FATFS_SDMMC_FSDMMC_TF is not set */
#define CONFIG_FATFS_SATA_DISK

/* SATA Disk Configuration */

/* CONFIG_FATFS_FSATA is not set */
/* CONFIG_FATFS_FSATA_PCIE is not set */
/* end of SATA Disk Configuration */
#define CONFIG_FATFS_USB
#define CONFIG_FATFS_VOLUME_COUNT 10
/* CONFIG_FATFS_LFN_NONE is not set */
#define CONFIG_FATFS_LFN_HEAP
/* CONFIG_FATFS_LFN_STACK is not set */
#define CONFIG_FATFS_MAX_LFN 255
#define CONFIG_FATFS_FS_LOCK 0
#define CONFIG_FATFS_TIMEOUT_MS 10000
#define CONFIG_FATFS_PER_FILE_CACHE
#define CONFIG_FATFS_ALLOC_PREFER_MEMP
#define CONFIG_FATFS_MEMP_SIZE 2
/* end of Fatfs configuration (0.1.4) */
#define CONFIG_USE_TLSF
/* CONFIG_USE_SPIFFS is not set */
/* CONFIG_USE_LITTLE_FS is not set */
/* CONFIG_USE_LVGL is not set */
/* CONFIG_USE_FREEMODBUS is not set */
/* end of Third-Party Configuration */

/* PC Console Configuration */

#define CONFIG_CONSOLE_PORT "/dev/ttyS3"
#define CONFIG_CONSOLE_YMODEM_RECV_DEST "./"
#define CONFIG_CONSOLE_BAUD_115200B
/* CONFIG_CONSOLE_BAUD_230400B is not set */
/* CONFIG_CONSOLE_BAUD_921600B is not set */
/* CONFIG_CONSOLE_BAUD_2MB is not set */
/* CONFIG_CONSOLE_BAUD_OTHER is not set */
#define CONFIG_CONSOLE_BAUD_OTHER_VAL 115200
#define CONFIG_CONSOLE_BAUD 115200
/* CONFIG_CONSOLE_UPLOAD_TFTP is not set */
#define CONFIG_CONSOLE_UPLOAD_YMODEM
#define CONFIG_CONSOLE_UPLOAD_DIR "/mnt/d/tftboot"
#define CONFIG_CONSOLE_UPLOAD_IMAGE_NAME "baremetal"
/* end of PC Console Configuration */

#endif
