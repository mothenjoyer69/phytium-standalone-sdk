/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-30 18:28:14
 * @LastEditTime: 2021-06-30 18:33:11
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_ARCH_ARMV8_AARCH32_QEMU_PARAMETER_H
#define BSP_ARCH_ARMV8_AARCH32_QEMU_PARAMETER_H

// Timer
#define GENERIC_TIMER_CLK_FREQ      24000000
#define GENERIC_TIMER_CLK_FREQ_KHZ  24000
#define GENERIC_TIMER_CLK_FREQ_MHZ  24

// Gic
#define ARM_GIC_NR_IRQS             160
#define ARM_GIC_IRQ_START           0

#endif