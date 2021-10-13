/*
 * Copyright (c) 2021 Phytium Information Technology, Inc.
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-14 22:50:11
 * @LastEditTime: 2021-10-12 13:20:26
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */



 #ifndef BSP_DRIVERS_E_IOMUX_H
 #define BSP_DRIVERS_E_IOMUX_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "parameters.h"
#include "ft_types.h"

#define FEIOMUX_CONTROL_DRIVER_CAPACITY_OFFSET 4
#define FEIOMUX_CONTROL_DRIVER_CAPACITY0 (0UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY1 (1UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY2 (2UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY3 (3UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY4 (4UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY5 (5UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY6 (6UL )
#define FEIOMUX_CONTROL_DRIVER_CAPACITY7 (7UL )

#define FEIOMUX_CONTROL_RESISTOR_OFFSET 8
#define FEIOMUX_CONTROL_NONE_RESISTOR (0UL )
#define FEIOMUX_CONTROL_PULL_DOWN_RESISTOR (1UL )
#define FEIOMUX_CONTROL_PULL_UP_RESISTOR (2UL )

#define FEIOMUX_CONTROL_FUN0    0UL
#define FEIOMUX_CONTROL_FUN1    1UL
#define FEIOMUX_CONTROL_FUN2    2UL
#define FEIOMUX_CONTROL_FUN3    3UL
#define FEIOMUX_CONTROL_FUN4    4UL
#define FEIOMUX_CONTROL_FUN5    5UL
#define FEIOMUX_CONTROL_FUN6    6UL
#define FEIOMUX_CONTROL_FUN7    7UL

#define FEIOMUX_LATENCY_INPUT_OFFSET 0
#define FEIOMUX_LATENCY_OUTPUT_OFFSET 8

#define FEIOMUX_ROARSE_LATENCY_OFFSET 4
#define FEIOMUX_ROARSE_LATENCY0 0UL
#define FEIOMUX_ROARSE_LATENCY1 1UL
#define FEIOMUX_ROARSE_LATENCY2 2UL
#define FEIOMUX_ROARSE_LATENCY3 3UL
#define FEIOMUX_ROARSE_LATENCY4 4UL
#define FEIOMUX_ROARSE_LATENCY5 5UL
#define FEIOMUX_ROARSE_LATENCY6 6UL
#define FEIOMUX_ROARSE_LATENCY7 7UL

#define FEIOMUX_FRAC_LATENCY_OFFSET 1
#define FEIOMUX_FRAC_LATENCY0 0UL
#define FEIOMUX_FRAC_LATENCY1 1UL
#define FEIOMUX_FRAC_LATENCY2 2UL
#define FEIOMUX_FRAC_LATENCY3 3UL
#define FEIOMUX_FRAC_LATENCY4 4UL
#define FEIOMUX_FRAC_LATENCY5 5UL
#define FEIOMUX_FRAC_LATENCY6 6UL
#define FEIOMUX_FRAC_LATENCY7 7UL

void FEiomuxControlRegionSet(u32 base ,u32 gpio_num, u32 driver_capacities ,u32 pull,u32 func);
void FEiomuxInputLatencySet(u32 base ,u32 gpio_num,u32 frac_latency,u32 frac_roarse);
void FEiomuxOutputLatencySet(u32 base ,u32 gpio_num,u32 frac_latency,u32 frac_roarse);

#ifdef __cplusplus
}
#endif

#endif


