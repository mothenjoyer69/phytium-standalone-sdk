/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: i2c_master_slave_example.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:41:25
 * Description:  This file is for i2c master_slave communication defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming 2022/02/17    first commit
 */

#ifndef  I2C_MASTER_SLAVE_EXAMPLE_H
#define  I2C_MASTER_SLAVE_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ftypes.h"
#include "ferror_code.h"
#include "sdkconfig.h"

#define VIRTUAL_EEPROM_MEM_BYTE_LEN 1 /*1->8bit ~ 4->32bit*/

#define IO_BUF_LEN 256  /*virtual i2c io buffer length*/

#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD) || defined(CONFIG_PD2308_DEMO_BOARD)
FError FI2cMasterSlaveExample(void);
#endif

#ifdef __cplusplus
}
#endif

#endif