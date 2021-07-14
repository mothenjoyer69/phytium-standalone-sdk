/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-12 22:36:34
 * @LastEditTime: 2021-07-13 08:48:06
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#include "f_gpio.h"
#include "parameters.h"

extern FGpioConfig f_gpio_config[F_GPIO_GROUP_NUM];

/**
 * @name: Ft_Uart_LookupConfig
 * @msg:  获取串口的基本配置
 * @param {u16} instance_id FT_UARTX_ID
 * @return {*}
 */
FGpioConfig *FGpioLookupConfig(u32 instance_id)
{
    FGpioConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)F_GPIO_GROUP_NUM; index++)
    {
        if (f_gpio_config[index].instance_id == instance_id)
        {
            ptr = &f_gpio_config[index];
            break;
        }
    }

    return (FGpioConfig *)ptr;
}
