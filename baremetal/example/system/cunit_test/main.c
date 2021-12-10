/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-10-15 18:29:13
 * @Description:  This files is for phytium baremetal hello world
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <stdlib.h>
#include "shell_port.h"

int main(void)
{
    LSUserShellLoop();
    return 0;
}
