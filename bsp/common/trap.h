/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-30 16:51:57
 * @LastEditTime: 2021-07-01 11:24:10
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_COMMON_TRAP_H
#define BSP_COMMON_TRAP_H
#include "sdkconfig.h"
#include "exception.h"

#ifndef CONFIG_TARGET_ARMV8_AARCH32
void ShowRegister(exception_frame *regs);

/**
 * When comes across an instruction which it cannot handle,
 * it takes the undefined instruction trap.
 *
 * @param regs system registers
 *
 * @note never invoke this function in application
 */
void SerrHandle(exception_frame *regs);
#endif

int InterruptGetIrq(void);
void InterruptAck(int fiq_irq);

void SystemIrqHandler(int ir);
void IrqHandleException(void *value);
void fiq_handle(void);

#endif // !
