/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-01 18:40:52
 * @LastEditTime: 2021-07-05 15:02:35
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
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
    Aarch32TimerStart();
    cur_time = Aarch32TimerRead();
    end_time = cur_time + ((u64)seconds * Aarch32TimerFrequecy());
    //printf("%d \r\n", Aarch32TimerFrequecy());
    do
    {
        cur_time = Aarch32TimerRead();
    } while (cur_time < end_time);

    return 0;
}