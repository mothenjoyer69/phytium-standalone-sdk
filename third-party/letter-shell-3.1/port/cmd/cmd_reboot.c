/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-30 14:06:47
 * @LastEditTime: 2021-08-30 14:24:03
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "../src/shell.h"
#include "ft_types.h"
#include "psci.h"

int RebootCmdEntry()
{
    PsciCpuReset();
    return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), reboot, 
                 RebootCmdEntry, reboot board by psci);