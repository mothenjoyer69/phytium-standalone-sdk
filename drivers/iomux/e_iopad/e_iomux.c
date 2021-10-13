/*
 * Copyright (c) 2021 Phytium Information Technology, Inc.
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-10-12 09:19:58
 * @LastEditTime: 2021-10-12 11:37:58
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */



#include "e_iomux.h"
#include "parameters.h"
#include "ft_io.h"


void FEiomuxControlRegionSet(u32 base ,u32 gpio_num, u32 driver_capacities ,u32 pull,u32 func)
{
    FtOut32(base + (gpio_num<<2),0) ;
    FtOut32(base + (gpio_num<<2),(driver_capacities<<FEIOMUX_CONTROL_DRIVER_CAPACITY_OFFSET)|
                                    (pull<<FEIOMUX_CONTROL_RESISTOR_OFFSET)|
                                    func) ;
}


void FEiomuxInputLatencySet(u32 base ,u32 gpio_num,u32 frac_latency,u32 frac_roarse)
{
    FtOut32(base + (gpio_num<<2),0) ;
    FtOut32(base + (gpio_num<<2),((u32)1<<FEIOMUX_LATENCY_INPUT_OFFSET)|
                               (((frac_latency << FEIOMUX_FRAC_LATENCY_OFFSET) |(frac_roarse << FEIOMUX_ROARSE_LATENCY_OFFSET))<<FEIOMUX_LATENCY_INPUT_OFFSET)) ;
}

void FEiomuxOutputLatencySet(u32 base ,u32 gpio_num,u32 frac_latency,u32 frac_roarse)
{
    FtOut32(base + (gpio_num<<2),0) ;
    FtOut32(base + (gpio_num<<2),((u32)1<<FEIOMUX_LATENCY_OUTPUT_OFFSET)|
                               (((frac_latency << FEIOMUX_FRAC_LATENCY_OFFSET) |(frac_roarse << FEIOMUX_ROARSE_LATENCY_OFFSET))<<FEIOMUX_LATENCY_OUTPUT_OFFSET)) ;
}

