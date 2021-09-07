/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:43
 * @LastEditTime: 2021-08-30 09:55:03
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include "shell_port.h"

void TestLetterShell()
{
    printf("start letter shell test...\r\n");
    LSUserShellLoop();
}