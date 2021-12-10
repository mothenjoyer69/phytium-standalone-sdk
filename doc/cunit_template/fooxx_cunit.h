/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:22:37
 * @LastEditTime: 2021-10-21 13:28:15
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  DRIVERS_模块名_CUNIT_H
#define  DRIVERS_模块名_CUNIT_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "kernel.h"
#include "ft_types.h"
#include "ft_error_code.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/**
 * @name: FooxxCunitRegisterFun
 * @msg: Device register definitions
 * @return {FError} 0: success; others: failed
 * @param {*}
 */
FError FooxxCunitRegisterFun(void);

#ifdef __cplusplus
}
#endif


#endif
