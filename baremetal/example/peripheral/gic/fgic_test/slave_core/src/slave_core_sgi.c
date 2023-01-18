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
 * FilePath: slave_core_sgi.c
 * Date: 2022-04-11 10:25:12
 * LastEditTime: 2022-04-11 10:25:12
 * Description: This file is for software generated interrupts test of slave core.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/11   init commit
 */

#include "ftypes.h"
#include "finterrupt.h"
#include "share_resource.h"
#include "fcache.h"
#include "stdio.h"


static u32 *share_flg_pointor ;

static void FSgiTestIrqHandler(s32 vector, void *param)
{
    printf("Slave is received %d \r\n", vector);
    *share_flg_pointor = SHARE_BUFFER_FLG_FROM_SLAVE;
    FCacheDCacheFlushLine((intptr)share_flg_pointor);
}

void SlaveCoreSgiEarlyInit(void)
{
    share_flg_pointor = (u32 *)SHARE_BUFFER_BASE;
    InterruptSetPriority(FGIC_OTHER_SGI_VECT, 0);
    InterruptInstall(FGIC_OTHER_SGI_VECT, FSgiTestIrqHandler, NULL, "sgi_0");
    InterruptUmask(FGIC_OTHER_SGI_VECT);
}


