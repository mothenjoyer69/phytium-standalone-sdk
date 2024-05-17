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
 * FilePath: fgpio_sinit.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:29
 * Description:  This files is for GPIO static variables implementation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/3/1     init commit
 * 2.0   zhugengyu  2022/7/1     support e2000
 * 3.0   zhugengyu  2024/5/7     modify interface to use gpio by pin
 */


/***************************** Include Files *********************************/
#include "fparameters.h"

#include "fgpio_hw.h"
#include "fgpio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
extern FGpioConfig fgpio_cfg_tbl[FGPIO_NUM];

/*****************************************************************************/
/**
 * @name: FGpioLookupConfig
 * @msg: 获取GPIO引脚的默认配置
 * @return {const FGpioConfig *} GPIO引脚的参数和默认配置
 * @param {u32} gpio_id, GPIO引脚号, 0 ~ FGPIO_NUM，可以通过宏 FGPIO_ID 获取编码
 */
const FGpioConfig *FGpioLookupConfig(u32 gpio_id)
{
    FGpioConfig *ptr = NULL;
    u32 index;
    FASSERT_MSG((gpio_id < FGPIO_NUM), "Instance_id is invalid.");

    for (index = 0; index < FGPIO_NUM; index++) /* find configs of GPIO */
    {
        if (fgpio_cfg_tbl[index].id == gpio_id)
        {
            ptr = &fgpio_cfg_tbl[index];
            break;
        }        
    }

    return ptr;
}
