#ifndef SDK_CONFIG_H__
#define SDK_CONFIG_H__

/* Project Configuration */

#define CONFIG_TARGET_NAME "baremetal"
/* end of Project Configuration */
#define CONFIG_USE_BAREMETAL

/* Platform Setting */

/* Arch Configuration */

#define CONFIG_TARGET_ARMV8_AARCH32
/* CONFIG_TARGET_ARMV8_AARCH64 is not set */
#define CONFIG_USE_CACHE
#define CONFIG_USE_MMU
#define CONFIG_USE_AARCH64_L1_TO_AARCH32
#define CONFIG_BOOT_WITH_FLUSH_CACHE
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
#define CONFIG_USE_MEDIA

/* Media Configuration */

/* CONFIG_ENABLE_FDC_DP is not set */
#define CONFIG_ENABLE_FDC_DP_USE_LIB
/* end of Media Configuration */
/* CONFIG_USE_SCMI_MHU is not set */
/* end of Components Configuration */
/* end of Platform Setting */

/* Building Option */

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

/* Linker Options */

#define CONFIG_AARCH32_RAM_LD
/* CONFIG_AARCH64_RAM_LD is not set */
/* CONFIG_USER_DEFINED_LD is not set */
#define CONFIG_LINK_SCRIPT_ROM
#define CONFIG_ROM_START_UP_ADDR 0x90000000
#define CONFIG_ROM_SIZE_MB 2
#define CONFIG_LINK_SCRIPT_RAM
#define CONFIG_RAM_START_UP_ADDR 0x91000000
#define CONFIG_RAM_SIZE_MB 64
#define CONFIG_HEAP_SIZE 20
#define CONFIG_SVC_STACK_SIZE 0x1000
#define CONFIG_SYS_STACK_SIZE 0x1000
#define CONFIG_IRQ_STACK_SIZE 0x1000
#define CONFIG_ABORT_STACK_SIZE 0x1000
#define CONFIG_FIQ_STACK_SIZE 0x1000
#define CONFIG_UNDEF_STACK_SIZE 0x1000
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

/* Letter Shell Configuration */

#define CONFIG_LS_PL011_UART
#define CONFIG_DEFAULT_LETTER_SHELL_USE_UART1
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART0 is not set */
/* CONFIG_DEFAULT_LETTER_SHELL_USE_UART2 is not set */
/* end of Letter Shell Configuration */
/* CONFIG_USE_AMP is not set */
/* CONFIG_USE_SDMMC_CMD is not set */
/* CONFIG_USE_YMODEM is not set */
/* CONFIG_USE_SFUD is not set */
#define CONFIG_USE_BACKTRACE
/* CONFIG_USE_FATFS_0_1_4 is not set */
#define CONFIG_USE_TLSF
/* CONFIG_USE_SPIFFS is not set */
/* CONFIG_USE_LITTLE_FS is not set */
#define CONFIG_USE_LVGL

/* LVGL configuration */

/* CONFIG_LV_CONF_SKIP is not set */
#define CONFIG_LV_CONF_MINIMAL

/* Color settings */

#define CONFIG_LV_COLOR_DEPTH_32
/* CONFIG_LV_COLOR_DEPTH_16 is not set */
/* CONFIG_LV_COLOR_DEPTH_8 is not set */
/* CONFIG_LV_COLOR_DEPTH_1 is not set */
#define CONFIG_LV_COLOR_DEPTH 32
#define CONFIG_LV_COLOR_MIX_ROUND_OFS 128
#define CONFIG_LV_COLOR_CHROMA_KEY_HEX 0x00FF00
/* end of Color settings */

/* Memory settings */

/* CONFIG_LV_MEM_CUSTOM is not set */
#define CONFIG_LV_MEM_SIZE_KILOBYTES 32
#define CONFIG_LV_MEM_ADDR 0x0
#define CONFIG_LV_MEM_BUF_MAX_NUM 16
/* CONFIG_LV_MEMCPY_MEMSET_STD is not set */
/* end of Memory settings */

/* HAL Settings */

/* CONFIG_LV_TICK_CUSTOM is not set */
#define CONFIG_LV_DPI_DEF 130
/* end of HAL Settings */

/* Feature configuration */

/* Drawing */

#define CONFIG_LV_DRAW_COMPLEX
#define CONFIG_LV_SHADOW_CACHE_SIZE 0
#define CONFIG_LV_CIRCLE_CACHE_SIZE 4
#define CONFIG_LV_LAYER_SIMPLE_BUF_SIZE 24576
#define CONFIG_LV_IMG_CACHE_DEF_SIZE 0
#define CONFIG_LV_GRADIENT_MAX_STOPS 2
#define CONFIG_LV_GRAD_CACHE_DEF_SIZE 0
/* CONFIG_LV_DITHER_GRADIENT is not set */
#define CONFIG_LV_DISP_ROT_MAX_BUF 10240
/* end of Drawing */

/* GPU */

/* CONFIG_LV_USE_GPU_ARM2D is not set */
/* CONFIG_LV_USE_GPU_STM32_DMA2D is not set */
/* CONFIG_LV_USE_GPU_SWM341_DMA2D is not set */
/* CONFIG_LV_USE_GPU_NXP_PXP is not set */
/* CONFIG_LV_USE_GPU_NXP_VG_LITE is not set */
/* CONFIG_LV_USE_GPU_SDL is not set */
/* end of GPU */

/* Logging */

/* CONFIG_LV_USE_LOG is not set */
/* end of Logging */

/* Asserts */

#define CONFIG_LV_USE_ASSERT_NULL
#define CONFIG_LV_USE_ASSERT_MALLOC
/* CONFIG_LV_USE_ASSERT_STYLE is not set */
/* CONFIG_LV_USE_ASSERT_MEM_INTEGRITY is not set */
/* CONFIG_LV_USE_ASSERT_OBJ is not set */
#define CONFIG_LV_ASSERT_HANDLER_INCLUDE "assert.h"
/* end of Asserts */

/* Others */

/* CONFIG_LV_USE_PERF_MONITOR is not set */
/* CONFIG_LV_USE_MEM_MONITOR is not set */
/* CONFIG_LV_USE_REFR_DEBUG is not set */
/* CONFIG_LV_SPRINTF_CUSTOM is not set */
/* CONFIG_LV_SPRINTF_USE_FLOAT is not set */
#define CONFIG_LV_USE_USER_DATA
/* CONFIG_LV_ENABLE_GC is not set */
/* end of Others */

/* Compiler settings */

/* CONFIG_LV_BIG_ENDIAN_SYSTEM is not set */
#define CONFIG_LV_ATTRIBUTE_MEM_ALIGN_SIZE 1
/* CONFIG_LV_ATTRIBUTE_FAST_MEM_USE_IRAM is not set */
/* CONFIG_LV_USE_LARGE_COORD is not set */
/* end of Compiler settings */
/* end of Feature configuration */

/* Font usage */

/* Enable built-in fonts */

/* CONFIG_LV_FONT_MONTSERRAT_8 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_10 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_12 is not set */
#define CONFIG_LV_FONT_MONTSERRAT_14
/* CONFIG_LV_FONT_MONTSERRAT_16 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_18 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_20 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_22 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_24 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_26 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_28 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_30 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_32 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_34 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_36 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_38 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_40 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_42 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_44 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_46 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_48 is not set */
/* CONFIG_LV_FONT_MONTSERRAT_12_SUBPX is not set */
/* CONFIG_LV_FONT_MONTSERRAT_28_COMPRESSED is not set */
/* CONFIG_LV_FONT_DEJAVU_16_PERSIAN_HEBREW is not set */
/* CONFIG_LV_FONT_SIMSUN_16_CJK is not set */
/* CONFIG_LV_FONT_UNSCII_8 is not set */
/* CONFIG_LV_FONT_UNSCII_16 is not set */
/* end of Enable built-in fonts */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_8 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_12 is not set */
#define CONFIG_LV_FONT_DEFAULT_MONTSERRAT_14
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_16 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_18 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_20 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_22 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_24 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_26 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_28 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_30 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_32 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_34 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_36 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_38 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_40 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_42 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_44 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_46 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_48 is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_12_SUBPX is not set */
/* CONFIG_LV_FONT_DEFAULT_MONTSERRAT_28_COMPRESSED is not set */
/* CONFIG_LV_FONT_DEFAULT_DEJAVU_16_PERSIAN_HEBREW is not set */
/* CONFIG_LV_FONT_DEFAULT_SIMSUN_16_CJK is not set */
/* CONFIG_LV_FONT_DEFAULT_UNSCII_8 is not set */
/* CONFIG_LV_FONT_DEFAULT_UNSCII_16 is not set */
/* CONFIG_LV_FONT_FMT_TXT_LARGE is not set */
/* CONFIG_LV_USE_FONT_COMPRESSED is not set */
/* CONFIG_LV_USE_FONT_SUBPX is not set */
#define CONFIG_LV_USE_FONT_PLACEHOLDER
/* end of Font usage */

/* Text Settings */

#define CONFIG_LV_TXT_ENC_UTF8
/* CONFIG_LV_TXT_ENC_ASCII is not set */
#define CONFIG_LV_TXT_BREAK_CHARS " ,.;:-_"
#define CONFIG_LV_TXT_LINE_BREAK_LONG_LEN 0
#define CONFIG_LV_TXT_COLOR_CMD "#"
/* CONFIG_LV_USE_BIDI is not set */
/* CONFIG_LV_USE_ARABIC_PERSIAN_CHARS is not set */
/* end of Text Settings */

/* Widget usage */

#define CONFIG_LV_USE_ARC
#define CONFIG_LV_USE_BAR
#define CONFIG_LV_USE_BTN
#define CONFIG_LV_USE_BTNMATRIX
#define CONFIG_LV_USE_CANVAS
#define CONFIG_LV_USE_CHECKBOX
#define CONFIG_LV_USE_DROPDOWN
#define CONFIG_LV_USE_IMG
#define CONFIG_LV_USE_LABEL
#define CONFIG_LV_LABEL_TEXT_SELECTION
#define CONFIG_LV_LABEL_LONG_TXT_HINT
#define CONFIG_LV_USE_LINE
#define CONFIG_LV_USE_ROLLER
#define CONFIG_LV_ROLLER_INF_PAGES 7
#define CONFIG_LV_USE_SLIDER
#define CONFIG_LV_USE_SWITCH
#define CONFIG_LV_USE_TEXTAREA
#define CONFIG_LV_TEXTAREA_DEF_PWD_SHOW_TIME 1500
#define CONFIG_LV_USE_TABLE
/* end of Widget usage */

/* Extra Widgets */

#define CONFIG_LV_USE_ANIMIMG
#define CONFIG_LV_USE_CALENDAR
/* CONFIG_LV_CALENDAR_WEEK_STARTS_MONDAY is not set */
#define CONFIG_LV_USE_CALENDAR_HEADER_ARROW
#define CONFIG_LV_USE_CALENDAR_HEADER_DROPDOWN
#define CONFIG_LV_USE_CHART
#define CONFIG_LV_USE_COLORWHEEL
#define CONFIG_LV_USE_IMGBTN
#define CONFIG_LV_USE_KEYBOARD
#define CONFIG_LV_USE_LED
#define CONFIG_LV_USE_LIST
#define CONFIG_LV_USE_MENU
#define CONFIG_LV_USE_METER
#define CONFIG_LV_USE_MSGBOX
#define CONFIG_LV_USE_SPAN
#define CONFIG_LV_SPAN_SNIPPET_STACK_SIZE 64
#define CONFIG_LV_USE_SPINBOX
#define CONFIG_LV_USE_SPINNER
#define CONFIG_LV_USE_TABVIEW
#define CONFIG_LV_USE_TILEVIEW
#define CONFIG_LV_USE_WIN
/* end of Extra Widgets */

/* Themes */

#define CONFIG_LV_USE_THEME_DEFAULT
/* CONFIG_LV_THEME_DEFAULT_DARK is not set */
#define CONFIG_LV_THEME_DEFAULT_GROW
#define CONFIG_LV_THEME_DEFAULT_TRANSITION_TIME 80
#define CONFIG_LV_USE_THEME_BASIC
/* CONFIG_LV_USE_THEME_MONO is not set */
/* end of Themes */

/* Layouts */

#define CONFIG_LV_USE_FLEX
#define CONFIG_LV_USE_GRID
/* end of Layouts */

/* 3rd Party Libraries */

/* CONFIG_LV_USE_FS_STDIO is not set */
/* CONFIG_LV_USE_FS_POSIX is not set */
/* CONFIG_LV_USE_FS_WIN32 is not set */
/* CONFIG_LV_USE_FS_FATFS is not set */
/* CONFIG_LV_USE_PNG is not set */
/* CONFIG_LV_USE_BMP is not set */
/* CONFIG_LV_USE_SJPG is not set */
/* CONFIG_LV_USE_GIF is not set */
/* CONFIG_LV_USE_QRCODE is not set */
/* CONFIG_LV_USE_FREETYPE is not set */
/* CONFIG_LV_USE_RLOTTIE is not set */
/* CONFIG_LV_USE_FFMPEG is not set */
/* end of 3rd Party Libraries */

/* Others */

#define CONFIG_LV_USE_SNAPSHOT
/* CONFIG_LV_USE_MONKEY is not set */
/* CONFIG_LV_USE_GRIDNAV is not set */
/* CONFIG_LV_USE_FRAGMENT is not set */
/* CONFIG_LV_USE_IMGFONT is not set */
/* CONFIG_LV_USE_MSG is not set */
/* CONFIG_LV_USE_IME_PINYIN is not set */
/* end of Others */

/* Examples */

#define CONFIG_LV_BUILD_EXAMPLES
/* end of Examples */

/* Demos */

/* CONFIG_LV_USE_DEMO_WIDGETS is not set */
/* CONFIG_LV_USE_DEMO_KEYPAD_AND_ENCODER is not set */
#define CONFIG_LV_USE_DEMO_BENCHMARK
/* CONFIG_LV_DEMO_BENCHMARK_RGB565A8 is not set */
/* CONFIG_LV_USE_DEMO_STRESS is not set */
/* CONFIG_LV_USE_DEMO_MUSIC is not set */
/* end of Demos */
/* end of LVGL configuration */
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
