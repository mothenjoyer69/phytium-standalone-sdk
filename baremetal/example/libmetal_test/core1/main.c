/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-08-31 09:56:32
 * @LastEditTime: 2021-09-01 17:10:55
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#include "sys_init.h"
#include "ft_types.h"


#include "ft_debug.h"
#define LIBMETAL_MAIN_DEBUG_TAG "LIBMETAL_MAIN"
#define LIBMETAL_MAIN_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)

extern int shmem_demod() ;
extern int atomic_shmem_demod() ;
int main(void)
{
    s32 ret ;

    ret = SysInit() ;
    if(ret)
    {
        LIBMETAL_MAIN_DEBUG_E("Failed to initialize system.\n");
		return ret;
    }
    shmem_demod() ;
    atomic_shmem_demod() ;
}