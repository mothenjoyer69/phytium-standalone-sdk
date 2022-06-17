/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: parameters.h
 * Date: 2022-02-11 13:33:28
 * LastEditTime: 2022-02-17 18:00:50
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_ARMV8_AARCH64_PLATFORM_E2000S_H
#define BSP_ARCH_ARMV8_AARCH64_PLATFORM_E2000S_H

#ifdef __cplusplus
extern "C"
{
#endif

#define CORE0_AFF 0x200


/* cache */
#define CACHE_LINE_ADDR_MASK 0x3F
#define CACHE_LINE 64U


/*  Device register address */
#define FT_DEV_BASE_ADDR 0x28000000
#define FT_DEV_END_ADDR 0x2FFFFFFF

    /* PCI  */

#define FT_PCI_CONFIG_BASEADDR 0x40000000
#define FT_PCI_CONFIG_REG_LENGTH 0x10000000

#define FT_PCI_IO_CONFIG_BASEADDR 0x50000000
#define FT_PCI_IO_CONFIG_REG_LENGTH 0x08000000

#define FT_PCI_MEM32_BASEADDR 0x58000000
#define FT_PCI_MEM32_REG_LENGTH 0x27000000

#define FT_PCI_MEM64_BASEADDR 0x1000000000
#define FT_PCI_MEM64_REG_LENGTH 0x1000000000

#define FT_PCI_EU0_C0_CONTROL_BASEADDR 0x29000000
#define FT_PCI_EU0_C1_CONTROL_BASEADDR 0x29010000
#define FT_PCI_EU0_C2_CONTROL_BASEADDR 0x29020000
#define FT_PCI_EU1_C0_CONTROL_BASEADDR 0x29030000
#define FT_PCI_EU1_C1_CONTROL_BASEADDR 0x29040000
#define FT_PCI_EU1_C2_CONTROL_BASEADDR 0x29050000

#define FT_PCI_EU0_CONFIG_BASEADDR 0x29100000
#define FT_PCI_EU1_CONFIG_BASEADDR 0x29101000

// timer

#define GENERIC_TIMER_CLK_FREQ_MHZ 48
/* Generic Timer */
#define GENERIC_TIMER_NS_IRQ_NUM 30
#define GENERIC_TIMER_NS_CLK_FREQ 2000000
#define COUNTS_PER_SECOND GENERIC_TIMER_NS_CLK_FREQ

/* UART */
#define FUART_NUM 4
#define FUART_REG_LENGTH 0x18000

#define FUART0_ID 0
#define FUART0_IRQ_NUM (85 + 30)
#define FUART0_BASE_ADDR 0x2800c000
#define FUART0_CLK_FREQ_HZ 100000000

#define FUART1_ID 1
#define FUART1_IRQ_NUM (86 + 30)
#define FUART1_BASE_ADDR 0x2800d000
#define FUART1_CLK_FREQ_HZ 100000000

#define FUART2_ID 2
#define FUART2_IRQ_NUM (87 + 30)
#define FUART2_BASE_ADDR 0x2800e000
#define FUART2_CLK_FREQ_HZ 100000000

#define FUART3_BASE_ADDR 0x2800f000
#define FUART3_ID 3
#define FUART3_IRQ_NUM (88 + 30)
#define FUART3_CLK_FREQ_HZ 100000000

#define FT_STDOUT_BASE_ADDR FUART1_BASE_ADDR
#define FT_STDIN_BASE_ADDR FUART1_BASE_ADDR

/****** GIC v3  *****/
#define FT_GICV3_INSTANCES_NUM 1U
#define GICV3_REG_LENGTH 0x00009000

/*
 * The maximum priority value that can be used in the GIC.
 */
#define GICV3_MAX_INTR_PRIO_VAL 240U
#define GICV3_INTR_PRIO_MASK 0x000000f0U

#define ARM_GIC_NR_IRQS 160
#define ARM_GIC_IRQ_START 0
#define FGIC_NUM 1

#define ARM_GIC_IPI_COUNT 16 /* MPCore IPI count         */
#define SGI_INT_MAX 16
#define SPI_START_INT_NUM 32 /* SPI start at ID32        */
#define PPI_START_INT_NUM 16 /* PPI start at ID16        */
#define GIC_INT_MAX_NUM 1020 /* GIC max interrupts count */

#define GICV3_BASEADDRESS 0x30800000U
#define GICV3_DISTRIBUTOR_BASEADDRESS (GICV3_BASEADDRESS + 0)
#define GICV3_RD_BASEADDRESS (GICV3_BASEADDRESS + 0x80000U)
#define GICV3_RD_OFFSET (2U << 16)
#define FT_GICV3_VECTORTABLE_NUM GIC_INT_MAX_NUM

/* GPIO */
#define GPIO0_BASE (0x28034000)
#define GPIO1_BASE (0x28035000)

#define F_GPIO_TOTAL_LINE (16)
#define F_GPIO_GROUP_NUM (6)

#define F_GPIO_PORT_MAX_NUM (2)
#define F_GPIO_PIN_MAX_NUM (16)

#define F_GPIO0_INTR_IRQ (42) // gpio0 irq number
#define F_GPIO1_INTR_IRQ (43) // gpio1 irq number

#define FGPIO_ID_0      0
#define FGPIO_ID_1      1
#define FGPIO_ID_2      2
#define FGPIO_ID_3      3
#define FGPIO_ID_4      4
#define FGPIO_ID_5      5

/* SPI */
#define FSPI0_BASE 0x2803A000
#define FSPI1_BASE 0x2803B000
#define FSPI2_BASE 0x2803C000
#define FSPI3_BASE 0x2803D000
#define FSPI0_ID   0
#define FSPI1_ID   1
#define FSPI2_ID   2
#define FSPI3_ID   3

#define FSPI0_IRQ_NUM 191
#define FSPI1_IRQ_NUM 192
#define FSPI2_IRQ_NUM 193
#define FSPI3_IRQ_NUM 194

#define FSPI_FREQ 50000000
#define FSPI_DEVICE_NUM 4

/* XMAC */
#define FT_XMAC_NUM 4

#define FT_XMAC0_ID 0
#define FT_XMAC1_ID 1
#define FT_XMAC2_ID 2
#define FT_XMAC3_ID 3

#define FT_XMAC0_BASEADDRESS 0x3200A000U
#define FT_XMAC1_BASEADDRESS 0x3200C000U
#define FT_XMAC2_BASEADDRESS 0x3200E000U
#define FT_XMAC3_BASEADDRESS 0x32010000U

#define FT_XMAC0_HOTPLUG_IRQ_NUM (53 + 30U)
#define FT_XMAC1_HOTPLUG_IRQ_NUM (54 + 30U)
#define FT_XMAC2_HOTPLUG_IRQ_NUM (55 + 30U)
#define FT_XMAC3_HOTPLUG_IRQ_NUM (56 + 30U)

#define FT_XMAC_QUEUE_MAX_NUM 8

#define FT_XMAC0_QUEUE0_IRQ_NUM (57 + 30)
#define FT_XMAC0_QUEUE1_IRQ_NUM (58 + 30)
#define FT_XMAC0_QUEUE2_IRQ_NUM (59 + 30)
#define FT_XMAC0_QUEUE3_IRQ_NUM (60 + 30)
#define FT_XMAC0_QUEUE4_IRQ_NUM (30 + 30)
#define FT_XMAC0_QUEUE5_IRQ_NUM (31 + 30)
#define FT_XMAC0_QUEUE6_IRQ_NUM (32 + 30)
#define FT_XMAC0_QUEUE7_IRQ_NUM (33 + 30)

#define FT_XMAC1_QUEUE0_IRQ_NUM (61 + 30)
#define FT_XMAC1_QUEUE1_IRQ_NUM (62 + 30)
#define FT_XMAC1_QUEUE2_IRQ_NUM (63 + 30)
#define FT_XMAC1_QUEUE3_IRQ_NUM (64 + 30)

#define FT_XMAC2_QUEUE0_IRQ_NUM (66 + 30)
#define FT_XMAC2_QUEUE1_IRQ_NUM (67 + 30)
#define FT_XMAC2_QUEUE2_IRQ_NUM (68 + 30)
#define FT_XMAC2_QUEUE3_IRQ_NUM (69 + 30)

#define FT_XMAC3_QUEUE0_IRQ_NUM (70 + 30)
#define FT_XMAC3_QUEUE1_IRQ_NUM (71 + 30)
#define FT_XMAC3_QUEUE2_IRQ_NUM (72 + 30)
#define FT_XMAC3_QUEUE3_IRQ_NUM (73 + 30)

/* CANFD */
#define FCAN_REF_CLOCK 200000000

#define FCAN_ARB_TSEG1_MIN 1
#define FCAN_ARB_TSEG1_MAX 8
#define FCAN_ARB_TSEG2_MIN 1
#define FCAN_ARB_TSEG2_MAX 8
#define FCAN_ARB_SJW_MAX 4
#define FCAN_ARB_BRP_MIN 1
#define FCAN_ARB_BRP_MAX 8192
#define FCAN_ARB_BRP_INC 1

#define FCAN_DATA_TSEG1_MIN 1
#define FCAN_DATA_TSEG1_MAX 8
#define FCAN_DATA_TSEG2_MIN 1
#define FCAN_DATA_TSEG2_MAX 8
#define FCAN_DATA_SJW_MAX 4
#define FCAN_DATA_BRP_MIN 1
#define FCAN_DATA_BRP_MAX 8192
#define FCAN_DATA_BRP_INC 1

#define FT_CAN_USE_CANFD 1

/* QSPI */
#define QSPI_NUM 1U
#define QSPI_INSTANCE 1
#define QSPI_MAX_CS_NUM 4
#define QSPI_BASEADDR 0x028008000

#define QSPI_MEM_START_ADDR 0x0
#define QSPI_MEM_END_ADDR 0x0FFFFFFF /* 256MB */
#define QSPI_MEM_START_ADDR_64 0x100000000
#define QSPI_MEM_END_ADDR_64 0x17FFFFFFF /* 2GB */

/* hw timer and tacho */
#define TIMER_NUM 38
#define TACHO_NUM 16
#define TIMER_CLK_FREQ_HZ 50000000UL /* 50MHz */
#define TIMER_TICK_PERIOD_NS 20      /* 20ns */
#define TIMER_TACHO_IRQ_ID(n) (226 + (n))
#define TIMER_TACHO_BASE_ADDR(n) (0x28054000 + 0x1000 * (n))

#if !defined(__ASSEMBLER__)
typedef enum
{
    TACHO_INSTANCE_0 = 0,
    TACHO_INSTANCE_1,
    TACHO_INSTANCE_2,
    TACHO_INSTANCE_3,
    TACHO_INSTANCE_4,
    TACHO_INSTANCE_5,
    TACHO_INSTANCE_6,
    TACHO_INSTANCE_7,
    TACHO_INSTANCE_8,
    TACHO_INSTANCE_9,
    TACHO_INSTANCE_10,
    TACHO_INSTANCE_11,
    TACHO_INSTANCE_12,
    TACHO_INSTANCE_13,
    TACHO_INSTANCE_14,
    TACHO_INSTANCE_15,

    TACHO_INSTANCE_NUM
} TachoInstance;
#endif

// canfd

#define FCAN_REF_CLOCK 200000000

#define FCAN_ARB_TSEG1_MIN 1
#define FCAN_ARB_TSEG1_MAX 8
#define FCAN_ARB_TSEG2_MIN 1
#define FCAN_ARB_TSEG2_MAX 8
#define FCAN_ARB_SJW_MAX 4
#define FCAN_ARB_BRP_MIN 1
#define FCAN_ARB_BRP_MAX 8192
#define FCAN_ARB_BRP_INC 1

#define FCAN_DATA_TSEG1_MIN 1
#define FCAN_DATA_TSEG1_MAX 8
#define FCAN_DATA_TSEG2_MIN 1
#define FCAN_DATA_TSEG2_MAX 8
#define FCAN_DATA_SJW_MAX 4
#define FCAN_DATA_BRP_MIN 1
#define FCAN_DATA_BRP_MAX 8192
#define FCAN_DATA_BRP_INC 1

#define FT_CAN_USE_CANFD 1



/* GDMA */
#define FGDMA0_ID           0U
#define FGDMA0_BASE_ADDR    0x32B34000U
#define FGDMA0_IRQ_NUM      266U 

#define FGDMA1_ID           1U
#define FGDMA1_BASE_ADDR    0x32B35000U
#define FGDMA1_IRQ_NUM      267U 

#define FGDMA_INSTANCE_NUM  2U

#define FT_XMAC_NUM 4

#define FT_XMAC0_ID 0
#define FT_XMAC1_ID 1
#define FT_XMAC2_ID 2
#define FT_XMAC3_ID 3

#define FT_XMAC0_BASEADDRESS 0x3200A000U
#define FT_XMAC1_BASEADDRESS 0x3200C000U
#define FT_XMAC2_BASEADDRESS 0x3200E000U
#define FT_XMAC3_BASEADDRESS 0x32010000U

#define FT_XMAC0_HOTPLUG_IRQ_NUM (53 + 30U)
#define FT_XMAC1_HOTPLUG_IRQ_NUM (54 + 30U)
#define FT_XMAC2_HOTPLUG_IRQ_NUM (55 + 30U)
#define FT_XMAC3_HOTPLUG_IRQ_NUM (56 + 30U)

#define FT_XMAC_QUEUE_MAX_NUM 8

#define FT_XMAC0_QUEUE0_IRQ_NUM (57 + 30)
#define FT_XMAC0_QUEUE1_IRQ_NUM (58 + 30)
#define FT_XMAC0_QUEUE2_IRQ_NUM (59 + 30)
#define FT_XMAC0_QUEUE3_IRQ_NUM (60 + 30)
#define FT_XMAC0_QUEUE4_IRQ_NUM (30 + 30)
#define FT_XMAC0_QUEUE5_IRQ_NUM (31 + 30)
#define FT_XMAC0_QUEUE6_IRQ_NUM (32 + 30)
#define FT_XMAC0_QUEUE7_IRQ_NUM (33 + 30)

#define FT_XMAC1_QUEUE0_IRQ_NUM (61 + 30)
#define FT_XMAC1_QUEUE1_IRQ_NUM (62 + 30)
#define FT_XMAC1_QUEUE2_IRQ_NUM (63 + 30)
#define FT_XMAC1_QUEUE3_IRQ_NUM (64 + 30)

#define FT_XMAC2_QUEUE0_IRQ_NUM (66 + 30)
#define FT_XMAC2_QUEUE1_IRQ_NUM (67 + 30)
#define FT_XMAC2_QUEUE2_IRQ_NUM (68 + 30)
#define FT_XMAC2_QUEUE3_IRQ_NUM (69 + 30)

#define FT_XMAC3_QUEUE0_IRQ_NUM (70 + 30)
#define FT_XMAC3_QUEUE1_IRQ_NUM (71 + 30)
#define FT_XMAC3_QUEUE2_IRQ_NUM (72 + 30)
#define FT_XMAC3_QUEUE3_IRQ_NUM (73 + 30)

    // canfd

#define FCAN_REF_CLOCK 200000000

#define FCAN_ARB_TSEG1_MIN 1
#define FCAN_ARB_TSEG1_MAX 8
#define FCAN_ARB_TSEG2_MIN 1
#define FCAN_ARB_TSEG2_MAX 8
#define FCAN_ARB_SJW_MAX 4
#define FCAN_ARB_BRP_MIN 1
#define FCAN_ARB_BRP_MAX 8192
#define FCAN_ARB_BRP_INC 1

#define FCAN_DATA_TSEG1_MIN 1
#define FCAN_DATA_TSEG1_MAX 8
#define FCAN_DATA_TSEG2_MIN 1
#define FCAN_DATA_TSEG2_MAX 8
#define FCAN_DATA_SJW_MAX 4
#define FCAN_DATA_BRP_MIN 1
#define FCAN_DATA_BRP_MAX 8192
#define FCAN_DATA_BRP_INC 1

#define FT_CAN_USE_CANFD 1

#define FT_CPUS_NR 4

#if !defined(__ASSEMBLER__)
    /* WDT */
    typedef enum
    {
        WDT_INSTANCE_0 = 0,
        WDT_INSTANCE_1,

        WDT_INSTANCE_NUM
    } WdtInstance;
#endif

#define WDT0_REFRESH_BASE 0x28040000
#define WDT0_CONTROL_BASE 0x28041000
#define WDT1_REFRESH_BASE 0x28042000
#define WDT1_CONTROL_BASE 0x28043000

#define WDT0_INTR_IRQ 196
#define WDT1_INTR_IRQ 197

#define WDT_CLK 48000000 /* 48MHz */

#if !defined(__ASSEMBLER__)
    /* I2C */
    typedef enum
    {
        I2C_INSTANCE_0 = 0,
        I2C_INSTANCE_1,
        I2C_INSTANCE_2,

        I2C_INSTANCE_NUM
    } I2cInstance;
#endif

#define I2C_0_BASEADDR 0x28011000
#define I2C_1_BASEADDR 0x28012000
#define I2C_2_BASEADDR 0x28013000

#define I2C_0_INTR_IRQ 121
#define I2C_1_INTR_IRQ 122
#define I2C_2_INTR_IRQ 123

#define I2C_REF_CLK_HZ 50000000 /* 50MHz */

#if !defined(__ASSEMBLER__)
    /* SDIO */
    enum
    {
        FSDIO_HOST_INSTANCE_0 = 0,
        FSDIO_HOST_INSTANCE_1,

        FSDIO_HOST_INSTANCE_NUM
    };
#endif

#define FSDIO_HOST_0_BASE_ADDR 0x28000000
#define FSDIO_HOST_1_BASE_ADDR 0x28001000

#define FSDIO_HOST_0_IRQ_NUM 104
#define FSDIO_HOST_1_IRQ_NUM 105

#define FSDIO_CLK_RATE_HZ (200000000UL) /* 200MHz */

    // nand
#define FNAND_NUM 1
#define FNAND_INSTANCE0 0
#define FNAND_BASEADDRESS 0x28002000
#define FNAND_IRQ_NUM (106)
#define FNAND_CONNECT_MAX_NUM 1

#define FIOPAD_BASE_ADDR            0x32B30000

/* DDMA */
#define FDDMA0_ID                0
#define FDDMA0_BASE_ADDR         0x28003000
#define FDDMA0_IRQ_NUM           107 

#define FDDMA1_ID                1
#define FDDMA1_BASE_ADDR         0x28004000
#define FDDMA1_IRQ_NUM           108 

#define FDDMA_INSTANCE_NUM       2

#define FDDMA0_SPIM0_TX_SLAVE_ID          6  /* spi0 tx的slave-id */
#define FDDMA0_SPIM1_TX_SLAVE_ID          7  /* spi1 tx的slave-id */
#define FDDMA0_SPIM2_TX_SLAVE_ID          8  /* spi2 tx的slave-id */
#define FDDMA0_SPIM3_TX_SLAVE_ID          9  /* spi3 tx的slave-id */

#define FDDMA0_SPIM0_RX_SLAVE_ID          19 /* spi0 rx的slave-id */
#define FDDMA0_SPIM1_RX_SLAVE_ID          20 /* spi1 rx的slave-id */
#define FDDMA0_SPIM2_RX_SLAVE_ID          21 /* spi2 rx的slave-id */
#define FDDMA0_SPIM3_RX_SLAVE_ID          22 /* spi3 rx的slave-id */

#define FDDMA_MIN_SLAVE_ID               0
#define FDDMA_MAX_SLAVE_ID               31

/* Semaphore */
#define FSEMA0_ID               0
#define FSEMA0_BASE_ADDR        0x32B36000
#define FSEMA_INSTANCE_NUM      1

/* lsd_cfg */
#define FLSD_CONFIG_BASE        0x2807E000
#define FLSD_NAND_MMCSD_HADDR   0xC0

#ifdef __cplusplus
}
#endif

#endif // !