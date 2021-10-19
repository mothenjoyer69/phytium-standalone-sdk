#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

/* Project Configuration */

/*  Baremetal Configuration */

#define CONFIG_TARGET_NAME "pcie_test"
/* end of  Baremetal Configuration */

/* Baremetal config */

#define CONFIG_PCIE_DEMO_POLL
/* CONFIG_PCIE_DEMO_IRQ is not set */
/* end of Baremetal config */
/* end of Project Configuration */

/* Board Setting */

/* Arch Configuration */

/* CONFIG_TARGET_ARMV8_AARCH32 is not set */
#define CONFIG_TARGET_ARMV8_AARCH64
/* CONFIG_TARGET_ARMV7 is not set */
#define CONFIG_USE_CACHE
#define CONFIG_USE_L3CACHE
#define CONFIG_USE_MMU
/* CONFIG_USE_SYS_TICK is not set */
/* end of Arch Configuration */

/* Board Configuration */

/* CONFIG_TARGET_F2000_4 is not set */
/* CONFIG_TARGET_E2000 is not set */
#define CONFIG_TARGET_D2000
/* end of Board Configuration */

/* Components Configuration */

#define CONFIG_USE_SPI

/* SPI Configuration */

#define CONFIG_ENABLE_FSPI
#define CONFIG_SPI_POLLING_MODE
/* CONFIG_SPI_IRQ_MODE is not set */
/* end of SPI Configuration */
#define CONFIG_USE_QSPI
#define CONFIG_USE_NOR_QSPI
#define CONFIG_USE_GIC
#define CONFIG_EBABLE_GICV3
#define CONFIG_USE_SERIAL

/* Usart Configuration */

#define CONFIG_ENABLE_Pl011_UART
/* end of Usart Configuration */
#define CONFIG_USE_GPIO

/* Gpio Configuration */

/* CONFIG_ENABLE_F_GPIO is not set */
/* end of Gpio Configuration */
#define CONFIG_USE_IOMUX

/* IOMUX Configuration */

#define CONFIG_ENABLE_FIOMUX
/* end of IOMUX Configuration */
/* CONFIG_USE_ETH is not set */
/* CONFIG_USE_CAN is not set */
/* CONFIG_USE_I2C is not set */
/* CONFIG_USE_TIMER is not set */
/* CONFIG_USE_SDMMC is not set */
#define CONFIG_USE_PCIE

/* pcie Configuration */

#define CONFIG_ENABLE_F_PCIE
/* end of pcie Configuration */
/* CONFIG_USE_DMA is not set */
/* CONFIG_USE_NAND is not set */
/* end of Components Configuration */
/* end of Board Setting */

/* Building Option */

#define CONFIG_ENVI_LINUX_X86_64

/* Cross-Compiler Setting */

#define CONFIG_COMPILER_NO_STD_STARUP
/* CONFIG_USE_EXT_COMPILER is not set */
/* end of Cross-Compiler Setting */
#define CONFIG_LOG_VERBOS
/* CONFIG_LOG_DEBUG is not set */
/* CONFIG_LOG_INFO is not set */
/* CONFIG_LOG_WARN is not set */
/* CONFIG_LOG_ERROR is not set */
/* CONFIG_LOG_NONE is not set */

/* Linker Options */

/* CONFIG_AARCH32_RAM_LD is not set */
#define CONFIG_AARCH64_RAM_LD
/* CONFIG_QEMU_AARCH32_RAM_LD is not set */
/* CONFIG_USER_DEFINED_LD is not set */
#define CONFIG_LINK_SCRIPT_ROM
#define CONFIG_ROM_START_UP_ADDR 0x80100000
#define CONFIG_ROM_SIZE_MB 1
#define CONFIG_LINK_SCRIPT_RAM
#define CONFIG_RAM_START_UP_ADDR 0x81000000
#define CONFIG_RAM_SIZE_MB 64
#define CONFIG_HEAP_SIZE 0x0400
#define CONFIG_STACK_TOP_ADDR 0x82000000
/* end of Linker Options */
/* end of Building Option */

/* Library Configuration */

#define CONFIG_USE_G_LIBC
/* end of Library Configuration */

/* Third-Party Configuration */

/* CONFIG_USE_LWIP is not set */
/* CONFIG_USE_LETTER_SHELL is not set */
/* CONFIG_USE_AMP is not set */
/* CONFIG_USE_YAFFS2 is not set */
/* end of Third-Party Configuration */

#endif
