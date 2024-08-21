/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: main.c
 * Created Date: 2023-06-16 13:26:03
 * Last Modified: 2024-06-28 17:18:41
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0     huanghe     2023-06-16          init code
 */



#include <stdio.h>
#include "sdkconfig.h"
#include "ftypes.h"
#if defined(CONFIG_USE_LETTER_SHELL)
#include "shell_port.h"
#endif
#include "fsleep.h"
#include "psci_test.h"


int main(void)
{
    fsleep_seconds(6) ;/*wait slave core shutdown*/
#if defined(CONFIG_USE_LETTER_SHELL)
    LSUserShellLoop();
#else
    int ret;
    FPsciFeatureTest() ;
    fsleep_seconds(6) ;
    ret = FPsciHotplugTest() ;
    fsleep_millisec(10) ;/*等待从核启动打印完成*/
    if (ret < 0)
    {
        printf("\n%s@%d: FPsciHotplugTest example [failure] !!!, err = %d \r\n", __func__, __LINE__, ret);
    }
    else
    {
        printf("\n%s@%d: FPsciHotplugTest example [success].\r\n", __func__, __LINE__);
    }
#endif

    return 0;
}



