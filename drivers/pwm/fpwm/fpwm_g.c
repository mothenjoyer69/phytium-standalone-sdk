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
 * FilePath: fpwm_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-25 11:45:05
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "parameters.h"
#include "fpwm.h"
#include "fpwm_hw.h"

/* default configs of pwm ctrl */
const FPwmConfig FPwmConfigTbl[FPWM_INSTANCE_NUM] =
{
    {
        .instance_id = FPWM_INSTANCE_0,
        .db_base_addr = FPWM0_BASE_ADR,
        .pwm_base_addr = FPWM0_BASE_ADR + FPWM_OFFSET,
        .base_clk = FPWM_CLK,
        .irq_num = FPWM0_INTR_IRQ,
        .irq_prority = 0,
        .instance_name = "PWM0",
    },

    {
        .instance_id = FPWM_INSTANCE_1,
        .db_base_addr = FPWM1_BASE_ADR,
        .pwm_base_addr = FPWM1_BASE_ADR + FPWM_OFFSET,
        .base_clk = FPWM_CLK,
        .irq_num = FPWM1_INTR_IRQ,
        .irq_prority = 0,
        .instance_name = "PWM1"
    }

    
};