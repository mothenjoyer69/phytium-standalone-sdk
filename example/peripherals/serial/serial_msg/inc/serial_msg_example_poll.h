/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: serial_msg_example_poll.h
 * Created Date: 2024-10-17 16:32:56
 * Last Modified: 2025-06-09 16:34:33
 * Description:  This file is for
 * 
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0     LiuSM     2024-10-17   first version
 */

#ifndef SERIAL_MSG_EXAMPLE_POLL_H
#define SERIAL_MSG_EXAMPLE_POLL_H

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "fsleep.h"
#include "ftypes.h"

#include "fparameters.h"
#include "fuart_msg.h"
#include "fuart_msg_hw.h"

#ifdef __cplusplus
extern "C" 
{
#endif
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/
/* entry function for serial poll example */
int FSerialMsgPollExample(void);

#ifdef __cplusplus
}
#endif

#endif /* SERIAL_MSG_EXAMPLE_POLL_H */
