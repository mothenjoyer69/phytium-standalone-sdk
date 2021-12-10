/*
 * Copyright (c) 2020 SummerGift (summergift2019@gmail.com)
 *
 * MIT License
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-11-27     SummerGift   first version
 */

#include <stdio.h>
#include <stdlib.h>

#include "ft_types.h"

#include "parameters.h"
#include "generic_timer.h"

typedef unsigned char    mp_u8;
typedef unsigned short   mp_u16;
typedef unsigned int     mp_u32;
typedef float            mp_f32;

#define NSECS_PER_SEC          (GenericTimerFrequecy())
#define CORETIMETYPE           u64
#define MYTIMEDIFF(fin,ini)    ((fin)-(ini))
#define GETMYTIME(_t)          (*_t=GenericTimerRead())

void start_time_mp(void);
void stop_time_mp(void);
CORETIMETYPE get_time_mp(void);
