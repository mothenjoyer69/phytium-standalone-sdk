/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-14 19:30:09
 * @LastEditTime: 2021-10-29 22:50:57
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "exception.h"
#include "ft_types.h"
#include "ft_assert.h"
#include <stdio.h>

_WEAK void SerrHandle(exception_frame *exc)
{
    FT_ASSERTVOID(0);
    (void)exc;
    while (1)
    {
    }
}

_WEAK void IrqHandleException(void *value)
{
    FT_ASSERTVOID(0);
    (void)value;
    while (1)
    {
    }
}

void CommonTrapHandler(exception_frame *exc)
{
    if ((exc->exc_type & 0xff) == AARCH64_EXC_SERR_SPX)
    {
        SerrHandle(exc);
    }
    else if ((exc->exc_type & 0xff) == AARCH64_EXC_SYNC_SPX)
    {
        SerrHandle(exc);
    }
    else if ((exc->exc_type & 0xff) == AARCH64_EXC_IRQ_SPX)
    {
        IrqHandleException(exc);
    }

    return;
}
