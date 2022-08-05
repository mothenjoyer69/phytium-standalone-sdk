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
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:58:51
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_BOARD_D2000_PARAMETERS_H
#define BSP_BOARD_D2000_PARAMETERS_H

#ifdef __cplusplus
extern "C"
{
#endif

#if !defined(__ASSEMBLER__)
#include "ft_types.h"
#endif

#define CORE0_AFF 0x0 
#define CORE1_AFF 0x1
#define CORE2_AFF 0x100
#define CORE3_AFF 0x101
#define CORE4_AFF 0x200 
#define CORE5_AFF 0x201
#define CORE6_AFF 0x300
#define CORE7_AFF 0x301

/* cache */
#define CACHE_LINE_ADDR_MASK 0x3F
#define CACHE_LINE 64U

/*  Device register address */
#define FT_DEV_BASE_ADDR 0x28000000
#define FT_DEV_END_ADDR 0x2FFFFFFF

/* Generic Timer */
#define GENERIC_TIMER_NS_IRQ_NUM 30

/* PCI  */

#define FT_PCIE_NUM 1
#define FT_PCIE0_ID 0
#define FT_PCIE0_MISC_IRQ_NUM 59

#define FT_PCIE_CFG_MAX_NUM_OF_BUS 256
#define FT_PCIE_CFG_MAX_NUM_OF_DEV 32
#define FT_PCIE_CFG_MAX_NUM_OF_FUN 8

#define FT_PCI_CONFIG_BASEADDR 0x40000000
#define FT_PCI_CONFIG_REG_LENGTH 0x10000000

#define FT_PCI_IO_CONFIG_BASEADDR 0x50000000
#define FT_PCI_IO_CONFIG_REG_LENGTH 0x08000000

#define FT_PCI_MEM32_BASEADDR   0x58000000
#define FT_PCI_MEM32_REG_LENGTH 0x27ffffff

#define FT_PCI_MEM64_BASEADDR 0x1000000000
#define FT_PCI_MEM64_REG_LENGTH 0x1000000000

#define FT_PCI_EU0_C0_CONTROL_BASEADDR 0x29900000
#define FT_PCI_EU0_C1_CONTROL_BASEADDR 0x29910000
#define FT_PCI_EU0_C2_CONTROL_BASEADDR 0x29920000
#define FT_PCI_EU1_C0_CONTROL_BASEADDR 0x29930000
#define FT_PCI_EU1_C1_CONTROL_BASEADDR 0x29940000
#define FT_PCI_EU1_C2_CONTROL_BASEADDR 0x29950000

#define FT_PCI_EU0_CONFIG_BASEADDR 0x29900000
#define FT_PCI_EU1_CONFIG_BASEADDR 0x299A0000


#define FT_PCI_INTA_IRQ_NUM     60
#define FT_PCI_INTB_IRQ_NUM     61
#define FT_PCI_INTC_IRQ_NUM     62
#define FT_PCI_INTD_IRQ_NUM     63

#define FT_PCI_NEED_SKIP        0

#define FT_PCI_INTX_EOI
#define FT_PCI_INTX_PEU0_STAT   0x29100000 
#define FT_PCI_INTX_PEU1_STAT   0x29101000 

#define FT_PCI_INTX_EU0_C0_CONTROL  0x29000184
#define FT_PCI_INTX_EU0_C1_CONTROL  0x29010184
#define FT_PCI_INTX_EU0_C2_CONTROL  0x29020184
#define FT_PCI_INTX_EU1_C0_CONTROL  0x29030184
#define FT_PCI_INTX_EU1_C1_CONTROL  0x29040184
#define FT_PCI_INTX_EU1_C2_CONTROL  0x29050184

#define FT_PCI_INTX_CONTROL_NUM 6 /* Total number of controllers */
#define FT_PCI_INTX_SATA_NUM 2 /* Total number of controllers */

/* platform ahci host */
#define PLAT_AHCI_HOST_MAX_COUNT 5
#define AHCI_BASE_0		0
#define AHCI_BASE_1		0
#define AHCI_BASE_2		0
#define AHCI_BASE_3		0
#define AHCI_BASE_4		0

#define AHCI_IRQ_0		0
#define AHCI_IRQ_1		0
#define AHCI_IRQ_2		0
#define AHCI_IRQ_3		0
#define AHCI_IRQ_4		0


#if !defined(__ASSEMBLER__)
    /* UART */
    enum
    {
        FUART0_ID = 0,
        FUART1_ID,
        FUART2_ID,
        FUART3_ID,

        FUART_NUM
    };
#endif

#define FUART0_IRQ_NUM 38
#define FUART0_BASE_ADDR 0x28000000
#define FUART0_CLK_FREQ_HZ 48000000

#define FUART1_IRQ_NUM 39
#define FUART1_BASE_ADDR 0x28001000
#define FUART1_CLK_FREQ_HZ 48000000

#define FUART2_IRQ_NUM 40
#define FUART2_BASE_ADDR 0x28002000
#define FUART2_CLK_FREQ_HZ 48000000

#define FUART3_IRQ_NUM 41
#define FUART3_BASE_ADDR 0x28003000
#define FUART3_CLK_FREQ_HZ 48000000

#define FT_STDOUT_BASE_ADDR FUART1_BASE_ADDR
#define FT_STDIN_BASE_ADDR FUART1_BASE_ADDR

/* QSPI */
#if !defined(__ASSEMBLER__)
typedef enum
{
    FQSPI_INSTANCE_0 = 0,

    FQSPI_INSTANCE_NUM
} FQspiInstance;

/* FQSPI cs 0_3, chip number */
typedef enum
{
    FQSPI_CS_0 = 0,
    FQSPI_CS_1 = 1,
    FQSPI_CS_2 = 2,
    FQSPI_CS_3 = 3,
    FQSPI_CS_NUM
}FQspiChipCS;
#endif

#define FQSPI_BASEADDR 0x28014000
#define FQSPI_MEM_START_ADDR 0x0
#define FQSPI_MEM_END_ADDR 0x1FFFFFFF

/* GIC v3 */
#define ARM_GIC_NR_IRQS 1024
#define ARM_GIC_IRQ_START 0
#define FGIC_NUM 1


#define GICV3_BASEADDRESS 0x29a00000U
#define GICV3_DISTRIBUTOR_BASEADDRESS (GICV3_BASEADDRESS + 0)
#define GICV3_RD_BASEADDRESS (GICV3_BASEADDRESS + 0x100000U)
#define GICV3_RD_OFFSET (2U << 16)
#define FT_GICV3_VECTORTABLE_NUM GIC_INT_MAX_NUM

/*
 * The maximum priority value that can be used in the GIC.
 */
#define GICV3_MAX_INTR_PRIO_VAL 240U
#define GICV3_INTR_PRIO_MASK 0x000000f0U

#define ARM_GIC_IPI_COUNT 16 /* MPCore IPI count  */
#define SGI_INT_MAX 16
#define SPI_START_INT_NUM 32 /* SPI start at ID32        */
#define PPI_START_INT_NUM 16 /* PPI start at ID16        */
#define GIC_INT_MAX_NUM 1020 /* GIC max interrupts count */

/* GPIO */
#define FGPIO_0_BASE_ADDR (0x28004000)
#define FGPIO_1_BASE_ADDR (0x28005000)

#define FGPIO_ID_0      0
#define FGPIO_ID_1      1
#define FGPIO_NUM       2
#define F_GPIO_GROUP_NUM (2)
#define F_GPIO_PIN_MAX_NUM (16)

#define FGPIO_0_IRQ_NUM (42) /* gpio0 irq number */
#define FGPIO_1_IRQ_NUM (43) /* gpio1 irq number */

/* IOMUX */
#define FIOCTRL_REG_BASEADDR  0x28180000

/* SPI */
#define FSPI0_BASE 0x2800c000
#define FSPI1_BASE 0x28013000
#define FSPI0_ID   0
#define FSPI1_ID   1
#define FSPI_FREQ 48000000
#define FSPI_DEVICE_NUM 2
#define FSPI0_IRQ_NUM 50
#define FSPI1_IRQ_NUM 51

#if !defined(__ASSEMBLER__)
    /* I2C */
    typedef enum
    {
        I2C_INSTANCE_0 = 0,
        I2C_INSTANCE_1,
        I2C_INSTANCE_2,
        I2C_INSTANCE_3,

        I2C_INSTANCE_NUM
    } I2cInstance;
#endif

#define I2C_0_BASEADDR 0x28006000
#define I2C_1_BASEADDR 0x28007000
#define I2C_2_BASEADDR 0x28008000
#define I2C_3_BASEADDR 0x28009000

#define I2C_0_INTR_IRQ 44
#define I2C_1_INTR_IRQ 45
#define I2C_2_INTR_IRQ 46
#define I2C_3_INTR_IRQ 47

#define I2C_REF_CLK_HZ 48000000 /* 48MHz */

#if !defined(__ASSEMBLER__)
    /* WDT */
    typedef enum
    {
        FWDT_INSTANCE_0 = 0,
        FWDT_INSTANCE_1,

        FWDT_INSTANCE_NUM
    } FWdtInstance;
#endif

#define FWDT0_REFRESH_BASE 0x2800a000
#define FWDT0_CONTROL_BASE 0x2800b000
#define FWDT1_REFRESH_BASE 0x28016000
#define FWDT1_CONTROL_BASE 0x28017000

#define FWDT0_INTR_IRQ 48
#define FWDT1_INTR_IRQ 49

#define FWDT_CLK 48000000 /* 48MHz */

#if !defined(__ASSEMBLER__)
    /* SDCI */
    enum
    {
        FSDMMC_HOST_INSTANCE_0 = 0,

        FSDMMC_HOST_INSTANCE_NUM
    };
#endif

#define FSDMMC_HOST_0_BASEADDR 0x28207C00

#define FSDMMC_HOST_0_DMA_INTR_IRQ 52
#define FSDMMC_HOST_0_CMD_INTR_IRQ 53
#define FSDMMC_HOST_0_ERR_INTR_IRQ 54

#define FSDMMC_CLK_FREQ_HZ 600000000 /* 600 MHz */

/* GMAC */
#define GMAC_PUB_REG_BASE_ADDR 0x2820B000 /* 公共寄存器基地址 */

#if !defined(__ASSEMBLER__)
    enum
    {
        GMAC_INSTANCE_0 = 0,
        GMAC_INSTANCE_1,

        GMAC_INSTANCE_NUM
    };
#endif

#define GMAC_INSTANCE_0_BASE_ADDR 0x2820C000
#define GMAC_INSTANCE_1_BASE_ADDR 0x28210000

#define GMAC_INSTANC_0_IRQ 81
#define GMAC_INSTANC_1_IRQ 82

#define GMAC_DMA_MIN_ALIGN 128
#define GMAC_MAX_PACKET_SIZE 1600

/* rtc base address */
#define RTC_CONTROL_BASE 0x2800D000

#define FT_CPUS_NR CORE_NUM



/* can */
#define FCAN_REF_CLOCK 600000000

#define FCAN_REG_LENGTH 0x1000
#define FCAN0_BASEADDR 0x28207000
#define FCAN1_BASEADDR 0x28207400
#define FCAN2_BASEADDR 0x28207800
#define FCAN0_IRQNUM 119
#define FCAN1_IRQNUM 123
#define FCAN2_IRQNUM 124

#if !defined(__ASSEMBLER__)
typedef enum
{
    FCAN_INSTANCE_0 = 0,
    FCAN_INSTANCE_1 = 1,
    FCAN_INSTANCE_2 = 2,

    FCAN_INSTANCE_NUM
} FCanInstance;
#endif

#ifdef __cplusplus
}
#endif

#endif // !