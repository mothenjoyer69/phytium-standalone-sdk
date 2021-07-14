/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-13 08:25:16
 * @LastEditTime: 2021-07-13 08:44:47
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#include "f_gpio.h"
#include "parameters.h"

FGpioConfig f_gpio_config[F_GPIO_GROUP_NUM] =
    {
        {
            .instance_id = 0,
            .base_address = GPIO0_BASE,
            .irq_num = F_GPIO0_INTR_IRQ,
            .gpio_group = {0},
        },
        {
            .instance_id = 1,
            .base_address = GPIO1_BASE,
            .irq_num = F_GPIO1_INTR_IRQ,
            .gpio_group = {0},
        },
};
