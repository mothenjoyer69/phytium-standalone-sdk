/*
 * @[H]: Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-24 11:26:37
 * @LastEditTime: 2021-11-24 11:44:33
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef FSPIM_SFUD_H
#define FSPIM_SFUD_H 

#include "sfud.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "fsleep.h"
#include "ft_debug.h"
#include "fspim.h"
#include "f_iomux.h"
#include "f_gpio.h"

#define FSPIM0_SFUD_NAME "FSPIM0"
#define FSPIM1_SFUD_NAME "FSPIM1"

sfud_err FSpimProbe(sfud_flash *flash);

#endif  

