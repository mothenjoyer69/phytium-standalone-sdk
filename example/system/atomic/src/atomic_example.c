/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: atomic_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for test atomic functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong   2023/2/17   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "ferror_code.h"
#include "fparameters.h"
#include "fsleep.h"
#include "ftypes.h"
#include "fkernel.h"
#include "fatomic.h"
#include "fassert.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

/************************** Constant Definitions *****************************/

/************************** Variable Definitions *****************************/

/************************** Function *****************************************/

int FAtomicExample(void)
{
    int ret = 0;
    int i = 0;
    u32 count = 0;

    i = 0;
    while (i++ < 10)
    {
        ret = FATOMIC_ADD(count, 1);
    }
    FASSERT_MSG(count == 10, "FATOMIC_ADD [failure].\r\n");

    i = 0;
    while (i++ < 10) 
    {
        ret = FATOMIC_INC(count);
    }
    FASSERT_MSG(count == 20, "FATOMIC_INC [failure].\r\n");

    i = 0;
    while (i++ < 10) 
    {
        ret = FATOMIC_SUB(count, 1);
    }
    FASSERT_MSG(count == 10, "FATOMIC_SUB [failure].\r\n");

    i = 0;
    while (i++ < 10) 
    {
        ret = FATOMIC_DEC(count);
    }
    FASSERT_MSG(count == 0, "FATOMIC_DEC [failure].\r\n");

    i = 0;
    count = 0;
    while (i++ < 16)
    {
        ret = FATOMIC_OR(count, BIT(i-1));
    }
    FASSERT_MSG(count == 0xFFFF, "FATOMIC_OR [failure].\r\n");

    i = 0;
    count = 0xFFFF;
    while (i++ < 16)
    {
        ret = FATOMIC_AND(count, ~BIT(i-1));
    }
    FASSERT_MSG(count == 0, "FATOMIC_AND [failure].\r\n");

    FATOMIC_CAS_BOOL(count, 0, 1);
    FASSERT_MSG(count == 1, "FATOMIC_CAS_BOOL [failure].\r\n");

    FATOMIC_CAS_VAL(count, 0xFF, 0);
    FASSERT_MSG(count == 1, "FATOMIC_CAS_VAL [failure].\r\n");

    FATOMIC_LOCK(count, 1);
    FASSERT_MSG(count == 1, "FATOMIC_LOCK [failure].\r\n");

    FATOMIC_UNLOCK(count);
    FASSERT_MSG(count == 0, "FATOMIC_UNLOCK [failure].\r\n");

    printf("Atomic example test [success].\r\n");

    return ret;
}