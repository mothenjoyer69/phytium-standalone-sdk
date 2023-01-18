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
 * FilePath: slave_core_host.c
 * Date: 2022-04-07 15:23:58
 * LastEditTime: 2022-04-12 15:23:58
 * Description:  This file is for slave core init.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/12   init commit
 */

#include "ftypes.h"
#include "stdio.h"

extern void SlaveCoreSpiEarlyInit(void);
extern void SlaveCoreSgiEarlyInit(void);

void SlaveInit(void)
{
    SlaveCoreSpiEarlyInit();
    SlaveCoreSgiEarlyInit();
    printf("SlaveInit \r\n");
}
