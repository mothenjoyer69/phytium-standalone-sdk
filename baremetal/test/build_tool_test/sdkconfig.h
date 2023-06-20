#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

#define CONFIG_USE_BAREMETAL

/* Arch Configuration */

#define CONFIG_TARGET_ARMv8
#define CONFIG_ARCH_NAME "armv8"

/* Arm Architecture configuration */

/* Compiler Configuration */

#define CONFIG_ARM_GCC_SELECT
/* CONFIG_ARM_CLANG_SELECT is not set */
#define CONFIG_TOOLCHAIN_NAME "gcc"
#define CONFIG_ARCH_ARMV8_AARCH64
/* CONFIG_ARCH_ARMV8_AARCH32 is not set */
#define CONFIG_TARGET_ARMV8_AARCH64
#define CONFIG_ARCH_EXECUTION_STATE "aarch64"

/* FPU configuration */

#define CONFIG_ARM_NEON
#define CONFIG_ARM_FPU_ABI_SOFT
#define CONFIG_ARM_FPU_SYMBOL "neon"
#define CONFIG_ARCH_FPU
/* end of FPU configuration */
/* end of Compiler Configuration */
#define CONFIG_USE_CACHE
#define CONFIG_USE_MMU
#define CONFIG_USE_SYS_TICK
/* CONFIG_BOOT_WITH_FLUSH_CACHE is not set */
/* end of Arm Architecture configuration */
/* end of Arch Configuration */

/* Soc Configuration */

#define CONFIG_TARGET_E2000Q
/* CONFIG_TARGET_E2000D is not set */
/* CONFIG_TARGET_E2000S is not set */
/* CONFIG_TARGET_FT2004 is not set */
/* CONFIG_TARGET_D2000 is not set */
#define CONFIG_SOC_NAME "e2000"
#define CONFIG_TARGET_TYPE_NAME "q"
#define CONFIG_SOC_CORE_NUM 4
#define CONFIG_F32BIT_MEMORY_ADDRESS 0x80000000
#define CONFIG_F32BIT_MEMORY_LENGTH 0x80000000
#define CONFIG_F64BIT_MEMORY_ADDRESS 0x2000000000
#define CONFIG_F64BIT_MEMORY_LENGTH 0x800000000
#define CONFIG_TARGET_E2000
/* CONFIG_USE_SPINLOCK is not set */
/* CONFIG_DEFAULT_DEBUG_PRINT_UART1 is not set */
/* CONFIG_DEFAULT_DEBUG_PRINT_UART0 is not set */
#define CONFIG_DEFAULT_DEBUG_PRINT_UART2
/* end of Soc Configuration */

/* SDK common configuration */

/* CONFIG_LOG_VERBOS is not set */
#define CONFIG_LOG_DEBUG
/* CONFIG_LOG_INFO is not set */
/* CONFIG_LOG_WARN is not set */
/* CONFIG_LOG_ERROR is not set */
/* CONFIG_LOG_NONE is not set */
/* CONFIG_LOG_EXTRA_INFO is not set */
/* CONFIG_LOG_DISPALY_CORE_NUM is not set */
/* CONFIG_BOOTUP_DEBUG_PRINTS is not set */
#define CONFIG_USE_DEFAULT_INTERRUPT_CONFIG
#define CONFIG_INTERRUPT_ROLE_MASTER
/* CONFIG_INTERRUPT_ROLE_SLAVE is not set */
/* end of SDK common configuration */

/* Image information configuration */

#define CONFIG_IMAGE_INFO
#define CONFIG_IMAGE_CORE 0
#define CONFIG_IMAGE_PRIORITY 0
#define CONFIG_IMAGE_DELAY 0
/* end of Image information configuration */

/* Drivers Configuration */

#define CONFIG_USE_SPI
#define CONFIG_USE_FSPIM
#define CONFIG_USE_QSPI

/* Qspi Configuration */

#define CONFIG_USE_FQSPI
/* end of Qspi Configuration */
#define CONFIG_USE_GIC
#define CONFIG_ENABLE_GICV3
#define CONFIG_USE_SERIAL

/* Usart Configuration */

#define CONFIG_ENABLE_Pl011_UART
/* end of Usart Configuration */
#define CONFIG_USE_GPIO
#define CONFIG_ENABLE_FGPIO
#define CONFIG_USE_ETH

/* Eth Configuration */

#define CONFIG_ENABLE_FXMAC
/* CONFIG_ENABLE_FGMAC is not set */
#define CONFIG_FXMAC_PHY_COMMON
/* CONFIG_FXMAC_PHY_YT is not set */
/* end of Eth Configuration */
#define CONFIG_USE_CAN

/* CAN Configuration */

#define CONFIG_USE_FCAN
/* CONFIG_FCAN_USE_CANFD is not set */
/* end of CAN Configuration */
#define CONFIG_USE_I2C
#define CONFIG_USE_FI2C
/* CONFIG_USE_TIMER is not set */
/* CONFIG_ENABLE_TIMER_TACHO is not set */
#define CONFIG_USE_MIO

/* Hardware Mio Configuration */

#define CONFIG_ENABLE_MIO
/* end of Hardware Mio Configuration */
#define CONFIG_USE_SDMMC
/* CONFIG_ENABLE_FSDMMC is not set */
#define CONFIG_ENABLE_FSDIO
#define CONFIG_USE_PCIE

/* Pcie Configuration */

#define CONFIG_ENABLE_F_PCIE
/* end of Pcie Configuration */
#define CONFIG_USE_WDT

/* FWDT Configuration */

#define CONFIG_USE_FWDT
/* end of FWDT Configuration */
/* CONFIG_USE_DMA is not set */
/* CONFIG_USE_NAND is not set */
/* CONFIG_USE_RTC is not set */
#define CONFIG_USE_SATA

/* FSATA Configuration */

#define CONFIG_ENABLE_FSATA
/* end of FSATA Configuration */
/* CONFIG_USE_USB is not set */
/* CONFIG_USE_ADC is not set */
/* CONFIG_USE_PWM is not set */
/* CONFIG_USE_IPC is not set */
/* CONFIG_USE_MEDIA is not set */
#define CONFIG_USE_SCMI_MHU

/* Scmi Configuration */

#define CONFIG_ENABLE_SCMI_MHU
/* end of Scmi Configuration */
/* end of Drivers Configuration */

/* Third-party configuration */

#define CONFIG_USE_LWIP

/* LWIP Configuration */

/* LWIP Port Configuration */

#define CONFIG_LWIP_FXMAC
/* CONFIG_LWIP_FGMAC is not set */
/* CONFIG_LWIP_RX_POLL is not set */
/* end of LWIP Port Configuration */
#define CONFIG_LWIP_NO_SYS
#define CONFIG_LWIP_LOCAL_HOSTNAME "phytium"

/* LWIP_APP */

/* CONFIG_USE_LWIP_APP_LWIPERF is not set */
/* CONFIG_USE_LWIP_APP_PING is not set */
/* CONFIG_USE_LWIP_APP_TFTP is not set */
/* end of LWIP_APP */

/* Memory configuration */

/* CONFIG_LWIP_USE_MEM_POOL is not set */
#define CONFIG_LWIP_USE_MEM_HEAP
/* CONFIG_LWIP_USE_MEM_HEAP_DEBUG is not set */
#define CONFIG_MEM_SIZE 1
#define CONFIG_MEM_ALIGNMENT 64
/* end of Memory configuration */

/* Pbuf options */

#define CONFIG_PBUF_POOL_BUFSIZE 2
#define CONFIG_PBUF_POOL_SIZE 1
/* end of Pbuf options */

/* ARP */

#define CONFIG_ARP_QUEUEING_EN
/* end of ARP */

/* IPV4 */

/* CONFIG_USE_IPV4_ONLY is not set */
/* CONFIG_LWIP_IP4_REASSEMBLY is not set */
#define CONFIG_LWIP_IP4_FRAG
/* CONFIG_LWIP_IP_FORWARD is not set */
#define CONFIG_IP_REASS_MAX_PBUFS 16
/* end of IPV4 */

/* ICMP */

#define CONFIG_LWIP_ICMP
/* CONFIG_LWIP_MULTICAST_PING is not set */
/* CONFIG_LWIP_BROADCAST_PING is not set */
/* end of ICMP */

/* LWIP RAW API */

#define CONFIG_LWIP_RAW_API_EN
#define CONFIG_LWIP_MAX_RAW_PCBS 16
/* end of LWIP RAW API */

/* DHCP */

#define CONFIG_LWIP_DHCP_ENABLE
/* CONFIG_LWIP_DHCP_DOES_ARP_CHECK is not set */
/* CONFIG_LWIP_DHCP_GET_NTP_SRV is not set */
/* CONFIG_LWIP_DHCP_DISABLE_CLIENT_ID is not set */
/* CONFIG_LWIP_DHCP_RESTORE_LAST_IP is not set */
#define CONFIG_LWIP_DHCP_OPTIONS_LEN 68
#define CONFIG_LWIP_DHCP_DISABLE_VENDOR_CLASS_ID
/* end of DHCP */

/* AUTOIP */

/* CONFIG_LWIP_AUTOIP is not set */
/* end of AUTOIP */

/* IGMP */

#define CONFIG_LWIP_IGMP_EN
/* end of IGMP */

/* DNS */

#define CONFIG_LWIP_DNS_SUPPORT_MDNS_QUERIES
/* end of DNS */

/* UDP */

#define CONFIG_LWIP_MAX_UDP_PCBS 16
#define CONFIG_LWIP_UDP_RECVMBOX_SIZE 6
/* CONFIG_LWIP_NETBUF_RECVINFO is not set */
/* end of UDP */

/* TCP */

#define CONFIG_LWIP_TCP_WND_DEFAULT 5744
#define CONFIG_LWIP_TCP_MAXRTX 12
#define CONFIG_LWIP_TCP_SYNMAXRTX 12
#define CONFIG_LWIP_TCP_QUEUE_OOSEQ
/* CONFIG_LWIP_TCP_SACK_OUT is not set */
#define CONFIG_LWIP_TCP_MSS 1440
#define CONFIG_LWIP_TCP_SND_BUF_DEFAULT 5744
#define CONFIG_LWIP_TCP_OVERSIZE_MSS
/* CONFIG_LWIP_TCP_OVERSIZE_QUARTER_MSS is not set */
/* CONFIG_LWIP_TCP_OVERSIZE_DISABLE is not set */
#define CONFIG_LWIP_TCP_TMR_INTERVAL 250
#define CONFIG_LWIP_TCP_MSL 60000
/* CONFIG_LWIP_WND_SCALE is not set */
#define CONFIG_LWIP_TCP_RTO_TIME 1500
#define CONFIG_LWIP_MAX_ACTIVE_TCP 16
#define CONFIG_LWIP_MAX_LISTENING_TCP 16
#define CONFIG_LWIP_TCP_HIGH_SPEED_RETRANSMISSION
#define CONFIG_LWIP_TCP_RECVMBOX_SIZE 6
/* end of TCP */

/* Network_Interface */

/* CONFIG_LWIP_NETIF_API is not set */
/* CONFIG_LWIP_NETIF_STATUS_CALLBACK is not set */
/* end of Network_Interface */

/* LOOPIF */

#define CONFIG_LWIP_NETIF_LOOPBACK
#define CONFIG_LWIP_LOOPBACK_MAX_PBUFS 8
/* end of LOOPIF */

/* SLIPIF */

/* CONFIG_LWIP_SLIP_SUPPORT is not set */
/* end of SLIPIF */
/* CONFIG_LWIP_TCPIP_CORE_LOCKING is not set */
/* CONFIG_LWIP_STATS is not set */

/* PPP */

/* CONFIG_LWIP_PPP_SUPPORT is not set */
#define CONFIG_LWIP_IPV6_MEMP_NUM_ND6_QUEUE 3
#define CONFIG_LWIP_IPV6_ND6_NUM_NEIGHBORS 5
/* end of PPP */

/* Checksums */

/* CONFIG_LWIP_CHECKSUM_CHECK_IP is not set */
/* CONFIG_LWIP_CHECKSUM_CHECK_UDP is not set */
#define CONFIG_LWIP_CHECKSUM_CHECK_ICMP
/* end of Checksums */

/* IPV6 */

#define CONFIG_LWIP_IPV6
/* CONFIG_LWIP_IPV6_AUTOCONFIG is not set */
#define CONFIG_LWIP_IPV6_NUM_ADDRESSES 3
/* CONFIG_LWIP_IPV6_FORWARD is not set */
#define CONFIG_LWIP_IP6_FRAG
/* CONFIG_LWIP_IP6_REASSEMBLY is not set */
/* end of IPV6 */
#define CONFIG_LWIP_DEBUG
/* CONFIG_LWIP_DEBUG_ESP_LOG is not set */
/* CONFIG_LWIP_NETIF_DEBUG is not set */
/* CONFIG_LWIP_PBUF_DEBUG is not set */
/* CONFIG_LWIP_ETHARP_DEBUG is not set */
/* CONFIG_LWIP_API_LIB_DEBUG is not set */
/* CONFIG_LWIP_SOCKETS_DEBUG is not set */
/* CONFIG_LWIP_IP_DEBUG is not set */
/* CONFIG_LWIP_ICMP_DEBUG is not set */
#define CONFIG_LWIP_DHCP_STATE_DEBUG
#define CONFIG_LWIP_DHCP_DEBUG
/* CONFIG_LWIP_IP6_DEBUG is not set */
/* CONFIG_LWIP_ICMP6_DEBUG is not set */
/* CONFIG_LWIP_TCP_DEBUG is not set */
/* CONFIG_LWIP_UDP_DEBUG is not set */
/* CONFIG_LWIP_SNTP_DEBUG is not set */
/* CONFIG_LWIP_DNS_DEBUG is not set */
/* end of LWIP Configuration */
#define CONFIG_USE_LETTER_SHELL

/* Letter Shell Configuration */

#define CONFIG_LS_PL011_UART
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART1 is not set */
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART0 is not set */
#define CONFIG_DEFAULT_LETTER_SHELL_USE_UART2
/* end of Letter Shell Configuration */
/* CONFIG_USE_AMP is not set */
#define CONFIG_USE_SDMMC_CMD

/* SDMMC Configuration */

/* CONFIG_SDMMC_USE_FSDMMC is not set */
#define CONFIG_SDMMC_USE_FSDIO
/* end of SDMMC Configuration */
/* CONFIG_USE_YMODEM is not set */
#define CONFIG_USE_SFUD

/* SFUD Configuration */

#define CONFIG_SFUD_CTRL_FSPIM
#define CONFIG_SFUD_TRANS_MODE_POLL_FIFO
/* CONFIG_SFUD_TRANS_MODE_INTRRUPT is not set */
#define CONFIG_SFUD_CTRL_FQSPI
/* CONFIG_SFUD_QSPI_READ_MODE_READ is not set */
/* CONFIG_SFUD_QSPI_READ_MODE_DUAL_READ is not set */
#define CONFIG_SFUD_QSPI_READ_MODE_QUAD_READ
/* end of SFUD Configuration */
#define CONFIG_USE_BACKTRACE
/* CONFIG_USE_FATFS_0_1_4 is not set */
#define CONFIG_USE_TLSF
#define CONFIG_USE_SPIFFS

/* SPIFFS Configuration */

#define CONFIG_SPIFFS_ON_FSPIM_SFUD
#define CONFIG_SPIFFS_ON_FQSPI_SFUD
/* end of SPIFFS Configuration */
/* CONFIG_USE_LITTLE_FS is not set */
/* CONFIG_USE_LVGL is not set */
#define CONFIG_USE_FREEMODBUS

/* MODBUS Configuration */

#define CONFIG_USE_MODBUS_ASCII
#define CONFIG_USE_MODBUS_RTU
/* CONFIG_USE_MODBUS_TCP is not set */
/* CONFIG_USE_PER_TIMER is not set */

/* Hardware Timer Configuration */

/* end of Hardware Timer Configuration */
/* end of MODBUS Configuration */
/* end of Third-party configuration */

/* board Configuration */

#define CONFIG_BOARD_NAME "test1"
/* end of board Configuration */

/* Project Configuration */

#define CONFIG_TARGET_NAME "baremetal"
/* end of Project Configuration */

/* Build Setup */

#define CONFIG_CHECK_DEPS

/* Optimization Options */

/* CONFIG_DEBUG_NOOPT is not set */
#define CONFIG_DEBUG_CUSTOMOPT
/* CONFIG_DEBUG_FULLOPT is not set */
/* CONFIG_DEBUG_ENABLE_ALL_WARNING is not set */
#define CONFIG_DEBUG_OPTLEVEL "-O0"
#define CONFIG_DEBUG_OPT_UNUSED_SECTIONS
#define CONFIG_DEBUG_LINK_MAP
/* CONFIG_CCACHE is not set */
/* CONFIG_ARCH_COVERAGE is not set */
/* CONFIG_LTO_FULL is not set */
/* end of Optimization Options */

/* Debug Options */

/* CONFIG_WALL_WARNING_ERROR is not set */
/* CONFIG_STRICT_PROTOTYPES is not set */
#define CONFIG_DEBUG_SYMBOLS
/* CONFIG_FRAME_POINTER is not set */
/* CONFIG_ENABLE_WSHADOW is not set */
/* CONFIG_ENABLE_WUNDEF is not set */
/* end of Debug Options */

/* Lib */

#define CONFIG_USE_COMPILE_CHAIN
/* CONFIG_USB_USER_DEFINED is not set */
/* end of Lib */

/* Linker Options */

#define CONFIG_DEFAULT_LINKER_SCRIPT
/* CONFIG_USER_DEFINED_LD is not set */
#define CONFIG_IMAGE_LOAD_ADDRESS 0xa0000000
#define CONFIG_IMAGE_MAX_LENGTH 0x1000000
#define CONFIG_HEAP_SIZE 1
#define CONFIG_STACK_SIZE 0x400
#define CONFIG_FPU_STACK_SIZE 0x1000
/* end of Linker Options */
/* end of Build Setup */

#endif
