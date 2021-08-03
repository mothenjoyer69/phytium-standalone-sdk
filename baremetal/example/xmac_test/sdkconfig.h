#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

/* Project Configuration */

/*  Baremetal Configuration */

#define CONFIG_TARGET_NAME "eth_test"
/* end of  Baremetal Configuration */
/* end of Project Configuration */

/* Board Setting */

/* Arch Configuration */

/* CONFIG_TARGET_ARMV8_AARCH32 is not set */
#define CONFIG_TARGET_ARMV8_AARCH64
/* CONFIG_TARGET_ARMV7 is not set */
#define CONFIG_USE_CACHE
#define CONFIG_USE_L3CACHE
#define CONFIG_USE_MMU
/* end of Arch Configuration */

/* Board Configuration */

/* CONFIG_TARGET_F2000_4 is not set */
#define CONFIG_TARGET_E2000
/* end of Board Configuration */

/* Components Configuration */

#define CONFIG_USE_SPI

/* SPI Configuration */

/* CONFIG_ENABLE_FSPI_UART is not set */
/* end of SPI Configuration */
/* CONFIG_USE_QSPI is not set */
#define CONFIG_USE_GIC
#define CONFIG_EBABLE_GICV3
#define CONFIG_USE_USART

/* Usart Configuration */

#define CONFIG_ENABLE_Pl011_UART
/* end of Usart Configuration */
#define CONFIG_USE_GPIO

/* Gpio Configuration */

/* CONFIG_ENABLE_F_GPIO_UART is not set */
/* end of Gpio Configuration */
#define CONFIG_USE_IOMUX

/* IOMUX Configuration */

/* CONFIG_ENABLE_FIOMUX is not set */
/* end of IOMUX Configuration */
#define CONFIG_USE_ETH

/* eth Configuration */

#define CONFIG_ENABLE_F_XMAC
/* end of eth Configuration */
/* CONFIG_USE_CAN is not set */
/* CONFIG_USE_I2C is not set */
/* CONFIG_USE_TIMER is not set */
/* end of Components Configuration */
/* end of Board Setting */

/* Building Option */

#define CONFIG_ENVI_UBUNTU_20_04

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

/* GNU linker */

/* CONFIG_E2000_FT2004_AARCH32_RAM_LD is not set */
#define CONFIG_E2000_FT20004_AARCH64_RAM_LD
/* CONFIG_QEMU_AARCH32_RAM_LD is not set */
/* CONFIG_USER_DEFINED_LD is not set */
/* end of GNU linker */
/* end of Building Option */

/* Library Configuration */

#define CONFIG_USE_LIBC
/* end of Library Configuration */

/* Third-Party Configuration */


#endif
