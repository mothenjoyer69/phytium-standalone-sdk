/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: slave_core_sgi.c
 * Date: 2023-04-26 08:37:22
 * LastEditTime: 2022-04-27 11:00:53
 * Description:  This file is for slave core sgi functions.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   liqiaozhong   2023/4/27    first commit and add spi, sgi, spi functions
 */

#include <stdio.h>

#include "ftypes.h"
#include "finterrupt.h"
#include "fcache.h"

#include "gic_common.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static u32 *share_flg_pointor;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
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


