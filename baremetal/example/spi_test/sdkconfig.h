#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

/* Project Configuration */

/*  Baremetal Configuration */

#define CONFIG_TARGET_NAME "spi_test"
/* end of  Baremetal Configuration */

/* Baremetal config */

/* CONFIG_SPI_DEMO_POLL is not set */
#define CONFIG_SPI_DEMO_IRQ
/* end of Baremetal config */
/* end of Project Configuration */

/* Target Setting */

#define CONFIG_TARGET_ARMV8_AARCH32
/* CONFIG_TARGET_ARMV8_AARCH64 is not set */
/* CONFIG_TARGET_ARMV7 is not set */
#define CONFIG_TARGET_F2000_4
/* CONFIG_TARGET_AARCH32_QEMU is not set */
/* CONFIG_TARGET_AARCH64_QEMU is not set */
/* CONFIG_TARGET_E2000 is not set */
/* end of Target Setting */

/* Building Option */

#define CONFIG_ENVI_UBUNTU_20_04
/* CONFIG_ENVI_WINDOWS10_MINGW is not set */

/* Cross-Compiler Setting */

#define CONFIG_COMPILER_NO_STD_STARUP
/* CONFIG_USE_EXT_COMPILER is not set */
#define CONFIG_USE_SOFT_FLOAT
/* CONFIG_USE_HARD_FLOAT is not set */
/* end of Cross-Compiler Setting */

/* GNU linker */

#define CONFIG_E2000_FT2004_AARCH32_RAM_LD
/* CONFIG_E2000_FT20004_AARCH64_RAM_LD is not set */
/* CONFIG_QEMU_AARCH32_RAM_LD is not set */
/* CONFIG_USER_DEFINED_LD is not set */
/* end of GNU linker */
/* end of Building Option */

/* Board Configuration */

/* Common Configuration */

#define CONFIG_LOG_VERBOS
/* CONFIG_LOG_DEBUG is not set */
/* CONFIG_LOG_INFO is not set */
/* CONFIG_LOG_WARN is not set */
/* CONFIG_LOG_ERROR is not set */
/* CONFIG_LOG_NONE is not set */
/* end of Common Configuration */

/* Components Configuration */

#define CONFIG_USE_SPI

/* SPI Configuration */

#define CONFIG_ENABLE_FSPI_UART
/* CONFIG_SPI_POLLING_MODE is not set */
#define CONFIG_SPI_IRQ_MODE
/* end of SPI Configuration */
/* CONFIG_USE_QSPI is not set */
#define CONFIG_USE_GIC

/* Gic Configuration */

#define CONFIG_EBABLE_GICV3
/* end of Gic Configuration */
#define CONFIG_USE_USART

/* Usart Configuration */

#define CONFIG_ENABLE_Pl011_UART
/* end of Usart Configuration */
#define CONFIG_USE_GPIO

/* Gpio Configuration */

#define CONFIG_ENABLE_F_GPIO_UART
/* end of Gpio Configuration */
#define CONFIG_USE_IOMUX

/* IOMUX Configuration */

#define CONFIG_ENABLE_FIOMUX
/* end of IOMUX Configuration */
/* end of Components Configuration */

/* Arch Configuration */

#define CONFIG_USE_CACHE
#define CONFIG_USE_L3CACHE
#define CONFIG_USE_MMU
/* end of Arch Configuration */
/* end of Board Configuration */

/* Library Configuration */

/* CONFIG_USE_NOSTD_LIBC is not set */
#define CONFIG_USE_LIBC
/* end of Library Configuration */

/* Standalone Third-Party Configuration */

/* CONFIG_USE_COREMARK is not set */
/* end of Standalone Third-Party Configuration */

#endif
