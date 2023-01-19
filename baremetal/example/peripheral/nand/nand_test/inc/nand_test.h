/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: nand_test.h
 * Date: 2022-05-20 15:10:34
 * LastEditTime: 2022-05-20 15:10:35
 * Description:  This file is for api
 *
 * Modify History:
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 * 1.0   huanghe  2022/06/20 first release
 */


#ifndef NAND_TEST_H
#define NAND_TEST_H

#include "ferror_code.h"

#ifdef __cplusplus
extern "C"
{
#endif

FError FNandPageFinishEnd(void *args);
void FnandIrqEventCallBack(void *args, FNAND_CALL_BACK_EVENT event);

#ifdef __cplusplus
}
#endif

#endif // !
