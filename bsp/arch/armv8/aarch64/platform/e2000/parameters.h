#ifndef BSP_ARCH_ARMV8_AARCH64_PLATFORM_FT2004_H
#define BSP_ARCH_ARMV8_AARCH64_PLATFORM_FT2004_H

#ifdef __cplusplus
extern "C"
{
#endif

    // timer
#define GENERIC_TIMER_NS_IRQ_NUM 30
#define GENERIC_TIMER_NS_CLK_FREQ 2000000
#define COUNTS_PER_SECOND GENERIC_TIMER_NS_CLK_FREQ

    // UART

#define FT_UART_NUM 4
#define FT_UART_REG_LENGTH 0x18000

#define FT_UART0_ID 0
#define FT_UART0_IRQ_NUM (85 + 30)
#define FT_UART0_BASE_ADDR 0x2800c000
#define FT_UART0_CLK_FREQ_HZ 100000000

#define FT_UART1_ID 1
#define FT_UART1_IRQ_NUM (86 + 30)
#define FT_UART1_BASE_ADDR 0x2800d000
#define FT_UART1_CLK_FREQ_HZ 100000000

#define FT_UART2_ID 2
#define FT_UART2_IRQ_NUM (87 + 30)
#define FT_UART2_BASE_ADDR 0x2800e000
#define FT_UART2_CLK_FREQ_HZ 100000000

#define FT_UART3_BASE_ADDR 0x2800f000
#define FT_UART3_ID 3
#define FT_UART3_IRQ_NUM (88 + 30)
#define FT_UART3_CLK_FREQ_HZ 100000000

#define FT_STDOUT_base_address FT_UART1_BASE_ADDR
#define FT_STDIN_base_address FT_UART1_BASE_ADDR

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

#define GICV3_BASEADDRESS 0x30800000U
#define GICV3_DISTRIBUTOR_BASEADDRESS (GICV3_BASEADDRESS + 0)
#define GICV3_RD_BASEADDRESS (GICV3_BASEADDRESS + 0x80000U)

#define FT_GICV3_VECTORTABLE_NUM GIC_INT_MAX_NUM

#ifdef __cplusplus
}
#endif

#endif // !