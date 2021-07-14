/*
 * @ : Copyright (c) 2020 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-05-28 08:48:36
 * @LastEditTime: 2021-07-01 17:39:58
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fsleep.h"
#include "generic_timer.h"
#include "parameters.h"
#include "ft_types.h"
#include <stdio.h>

u32 fsleep_seconds(u32 seconds)
{
    u64 end_time;
    u64 cur_time;
    GenericTimerStart();
    cur_time = GenericTimerRead();
    end_time = cur_time + ((u64)seconds * GenericTimerFrequecy());
    printf("%d \r\n", GenericTimerFrequecy());
    do
    {
        cur_time = GenericTimerRead();
    } while (cur_time < end_time);

    return 0;
}