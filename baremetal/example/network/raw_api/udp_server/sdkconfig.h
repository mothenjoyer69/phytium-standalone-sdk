#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

/* Project Configuration */

#define CONFIG_TARGET_NAME "e2000d_baremetal_a64"

/*  E2000 board Configuration  */

/* CONFIG_BOARD_TYPE_B is not set */
/* CONFIG_BOARD_TYPE_C is not set */
/* CONFIG_BOARD_TYPE_A is not set */
#define CONFIG_BOARD_TYPE_DEMO
/* end of  E2000 board Configuration  */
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
#define CONFIG_USE_ETH

/* Eth Configuration */

#define CONFIG_ENABLE_FXMAC
/* CONFIG_ENABLE_FGMAC is not set */
#define CONFIG_FXMAC_PHY_COMMON
/* CONFIG_FXMAC_PHY_YT is not set */
/* end of Eth Configuration */
/* CONFIG_USE_CAN is not set */
/* CONFIG_USE_I2C is not set */
/* CONFIG_USE_TIMER is not set */
/* CONFIG_USE_MIO is not set */
/* CONFIG_USE_SDMMC is not set */
/* CONFIG_USE_PCIE is not set */
/* CONFIG_USE_WDT is not set */
/* CONFIG_USE_DMA is not set */
/* CONFIG_USE_NAND is not set */
/* CONFIG_USE_RTC is not set */
/* CONFIG_USE_SATA is not set */
/* CONFIG_USE_USB is not set */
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
#define CONFIG_RAM_START_UP_ADDR 0x80500000
#define CONFIG_RAM_SIZE_MB 64
#define CONFIG_HEAP_SIZE 1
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

#define CONFIG_USE_LWIP

/* Lwip configuration */

/* LWIP Port Configuration */

#define CONFIG_LWIP_FXMAC
/* CONFIG_LWIP_FGMAC is not set */
/* CONFIG_LWIP_RX_POLL is not set */
/* end of LWIP Port Configuration */
#define CONFIG_LWIP_NO_SYS
#define CONFIG_LWIP_LOCAL_HOSTNAME "phytium"

/* Lwip_app */

/* CONFIG_USE_LWIP_APP_LWIPERF is not set */
/* CONFIG_USE_LWIP_APP_PING is not set */
/* CONFIG_USE_LWIP_APP_TFTP is not set */
/* end of Lwip_app */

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

/* Arp */

#define CONFIG_ARP_QUEUEING_EN
/* end of Arp */

/* Ipv4 */

/* CONFIG_USE_IPV4_ONLY is not set */
#define CONFIG_LWIP_IP4_REASSEMBLY
#define CONFIG_LWIP_IP4_FRAG
/* CONFIG_LWIP_IP_FORWARD is not set */
#define CONFIG_IP_REASS_MAX_PBUFS 16
/* end of Ipv4 */

/* Icmp */

#define CONFIG_LWIP_ICMP
#define CONFIG_LWIP_MULTICAST_PING
#define CONFIG_LWIP_BROADCAST_PING
/* end of Icmp */

/* Lwip raw api */

#define CONFIG_LWIP_RAW_API_EN
#define CONFIG_LWIP_MAX_RAW_PCBS 16
/* end of Lwip raw api */

/* Dhcp */

/* CONFIG_LWIP_DHCP_ENABLE is not set */
/* end of Dhcp */

/* Autoip */

/* CONFIG_LWIP_AUTOIP is not set */
/* end of Autoip */

/* Igmp */

#define CONFIG_LWIP_IGMP_EN
/* end of Igmp */

/* Dns */

#define CONFIG_LWIP_DNS_SUPPORT_MDNS_QUERIES
/* end of Dns */

/* Udp */

#define CONFIG_LWIP_MAX_UDP_PCBS 16
#define CONFIG_LWIP_UDP_RECVMBOX_SIZE 6
/* CONFIG_LWIP_NETBUF_RECVINFO is not set */
/* end of Udp */

/* Tcp */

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
/* end of Tcp */

/* Network_interface */

/* CONFIG_LWIP_NETIF_API is not set */
/* CONFIG_LWIP_NETIF_STATUS_CALLBACK is not set */
/* end of Network_interface */

/* Loopif */

#define CONFIG_LWIP_NETIF_LOOPBACK
#define CONFIG_LWIP_LOOPBACK_MAX_PBUFS 8
/* end of Loopif */

/* Slipif */

/* CONFIG_LWIP_SLIP_SUPPORT is not set */
/* end of Slipif */
#define CONFIG_LWIP_TCPIP_CORE_LOCKING
/* CONFIG_LWIP_STATS is not set */

/* Ppp */

/* CONFIG_LWIP_PPP_SUPPORT is not set */
/* end of Ppp */

/* Checksums */

/* CONFIG_LWIP_CHECKSUM_CHECK_IP is not set */
/* CONFIG_LWIP_CHECKSUM_CHECK_UDP is not set */
#define CONFIG_LWIP_CHECKSUM_CHECK_ICMP
/* end of Checksums */

/* Ipv6 */

/* CONFIG_LWIP_IPV6 is not set */
/* end of Ipv6 */
#define CONFIG_LWIP_DEBUG
#define CONFIG_LWIP_NETIF_DEBUG
/* CONFIG_LWIP_PBUF_DEBUG is not set */
/* CONFIG_LWIP_ETHARP_DEBUG is not set */
/* CONFIG_LWIP_API_LIB_DEBUG is not set */
/* CONFIG_LWIP_SOCKETS_DEBUG is not set */
/* CONFIG_LWIP_IP_DEBUG is not set */
/* CONFIG_LWIP_ICMP_DEBUG is not set */
/* CONFIG_LWIP_DHCP_STATE_DEBUG is not set */
/* CONFIG_LWIP_DHCP_DEBUG is not set */
/* CONFIG_LWIP_IP6_DEBUG is not set */
/* CONFIG_LWIP_ICMP6_DEBUG is not set */
/* CONFIG_LWIP_TCP_DEBUG is not set */
/* CONFIG_LWIP_UDP_DEBUG is not set */
/* CONFIG_LWIP_SNTP_DEBUG is not set */
/* CONFIG_LWIP_DNS_DEBUG is not set */
/* end of Lwip configuration */
#define CONFIG_USE_LETTER_SHELL

/* Letter shell configuration */

#define CONFIG_LS_PL011_UART
#define CONFIG_DEFAULT_LETTER_SHELL_USE_UART1
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART0 is not set */
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART2 is not set */
/* end of Letter shell configuration */
/* CONFIG_USE_AMP is not set */
/* CONFIG_USE_SDMMC_CMD is not set */
/* CONFIG_USE_YMODEM is not set */
/* CONFIG_USE_SFUD is not set */
#define CONFIG_USE_BACKTRACE
/* CONFIG_USE_FATFS_0_1_4 is not set */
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
