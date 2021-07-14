/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-15 15:15:14
 * @LastEditTime: 2021-06-29 15:16:15
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_ARMV8_AARCH32_FT2004_PARAMETER_H
#define BSP_ARCH_ARMV8_AARCH32_FT2004_PARAMETER_H

#include "ft_types.h"

#define CORE0_AFF 0x0
#define CORE1_AFF 0x1
#define CORE2_AFF 0x100
#define CORE3_AFF 0x101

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



#define GENERIC_TIMER_CLK_FREQ 48000000
#define COUNTS_PER_SECOND GENERIC_TIMER_CLK_FREQ

// Gic
#define ARM_GIC_NR_IRQS             160
#define ARM_GIC_IRQ_START           0

/****** GIC v3  *****/
#define FT_GICV3_INSTANCES_NUM 1U
#define GICV3_REG_LENGTH 0x00009000

/*
 * The maximum priority value that can be used in the GIC.
 */
#define GICV3_MAX_INTR_PRIO_VAL 240U
#define GICV3_INTR_PRIO_MASK 0x000000f0U

#define ARM_GIC_IPI_COUNT 16 /* MPCore IPI count         */
#define SGI_INT_MAX 16
#define SPI_START_INT_NUM 32 /* SPI start at ID32        */
#define PPI_START_INT_NUM 16 /* PPI start at ID16        */
#define GIC_INT_MAX_NUM 1020 /* GIC max interrupts count */

#define GICV3_BASEADDRESS 0x29900000U
#define GICV3_DISTRIBUTOR_BASEADDRESS (GICV3_BASEADDRESS + 0)
#define GICV3_RD_BASEADDRESS (GICV3_BASEADDRESS + 0x80000U)

#define FT_GICV3_VECTORTABLE_NUM GIC_INT_MAX_NUM

// Timer
#define GENERIC_TIMER_CLK_FREQ      48000000
#define GENERIC_TIMER_CLK_FREQ_KHZ  48000
#define GENERIC_TIMER_CLK_FREQ_MHZ  48
#define COUNTS_PER_SECOND GENERIC_TIMER_CLK_FREQ

#define GEN_TIMER_VIRTUAL_IRQN 27 /**<  Virtual Timer Interrupt */
#define GEN_TIMER_VIRTUAL_NOSECURE_IRQN 28
#define GEN_TIMER_PHYSICAL_IRQn 29
#define GEN_TIMER_PHYSICAL_NOSECURE_IRQN 30 /**< Secure Physical Timer Interrupt */

// UART
#define FT_UART_NUM 4
#define FT_UART_REG_LENGTH 0x18000

#define FT_UART0_ID 0
#define FT_UART0_IRQ_NUM 38
#define FT_UART0_BASE_ADDR 0x28000000
#define FT_UART0_CLK_FREQ_HZ 48000000

#define FT_UART1_ID 1
#define FT_UART1_IRQ_NUM 39
#define FT_UART1_BASE_ADDR 0x28001000
#define FT_UART1_CLK_FREQ_HZ 48000000

#define FT_UART2_ID 2
#define FT_UART2_IRQ_NUM 40
#define FT_UART2_BASE_ADDR 0x28002000
#define FT_UART2_CLK_FREQ_HZ 48000000

#define FT_UART3_ID 3
#define FT_UART3_IRQ_NUM 41
#define FT_UART3_BASE_ADDR 0x28003000
#define FT_UART3_CLK_FREQ_HZ 48000000

#define FT_STDOUT_base_address FT_UART1_BASE_ADDR
#define FT_STDIN_base_address FT_UART1_BASE_ADDR

#endif
