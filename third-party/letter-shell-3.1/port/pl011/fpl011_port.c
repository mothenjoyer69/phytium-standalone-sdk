/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-27 15:00:11
 * @LastEditTime: 2021-10-29 20:06:42
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-30 09:00:59
 * @LastEditTime: 2021-10-27 14:47:12
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
#include "../shell_port.h"
#include "interrupt.h"
#include "fpl011.h"

static FPl011 serial;


/**
 * @brief 用户shell写
 *
 * @param data 数据
 */
void LSUserShellWrite(char data)
{
    FPl011BlockSend(&serial, &data, 1);
}

/**
 * @brief 用户shell读
 *
 * @param data 数据
 * @return char 状态
 */
signed char LSUserShellRead(char *data)
{
    *data = FPl011BlockReceive(&serial);
    return 0;
}

/**
 * @brief 用户shell读
 *
 * @param data 数据
 * @return char 状态
 */

static void LSUartIrqHandler(s32 vector, void *param)
{
    FPl011InterruptHandler(vector,param);
}



void LSSerialConfig(void)
{
    s32 ret = FT_SUCCESS;
    const FPl011Config * config_p;
    FPl011Config config_value;
    memset(&serial, 0, sizeof(serial));
    config_p = FPl011LookupConfig(FUART1_ID) ;
    memcpy(&config_value,config_p,sizeof(FPl011Config)); 
    /* 初始化PL011 */
    ret = FPl011CfgInitialize(&serial, &config_value);
    FT_ASSERTVOID(FT_SUCCESS == ret);
    FPl011SetOptions(&serial, FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_FIFOEN );
    return;
}

void LSSerialWaitLoop(void)
{
    char data;
    while (TRUE)
    {
        data = FPl011BlockReceive(&serial);
        shellHandler(&shell, data);
        // InterruptUmask(38);
    }
}