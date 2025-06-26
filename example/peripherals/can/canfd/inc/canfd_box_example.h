/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: canfd_box_example.h
 * Date: 2023-12-05 14:53:41
 * LastEditTime: 2023-12-05 17:36:39
 * Description:  This file is a sample function definition for a can box test
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huangjin   2023/12/05  first release
 */


#ifndef  CANFD_BOX_EXAMPLE_H
#define  CANFD_BOX_EXAMPLE_H

#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

u32 FCanfdBoxTestExample(u32 can_id, u32 arb_baud, u32 data_baud, boolean ide, u32 send_times, u32 recv_times);

#ifdef __cplusplus
}
#endif

#endif