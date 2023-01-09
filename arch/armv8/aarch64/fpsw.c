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
 * FilePath: fpsw.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:34:20
 * Description:  This files is for Processor Status Word
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdint.h>
#include "faarch64.h"
#include "fpsw.h"

/** Disable interrupt at CPU level
    @ param [in] pswp Processor status word return area before interrupt disabled
 */
void psw_disable_and_save_interrupt(psw_t *pswp)
{
    psw_t psw;

    __save_psw(psw);
    psw_disable_interrupt();
    *pswp = psw;
}

/** Restore interrupt status at CPU level
    @ param [in] pswp Processor status word return area
 */
void psw_restore_interrupt(psw_t *pswp)
{
    psw_t psw;

    psw = *pswp;
    __restore_psw(psw);
}
