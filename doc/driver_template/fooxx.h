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


#ifndef  DRIVERS_模块名_FOOXX_H
#define  DRIVERS_模块名_FOOXX_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_assert.h"

/************************** Constant Definitions *****************************/

/* Configuration options */
#define FOOXX_OPTION_XX 

/* Operational Mode */

#define FOOXX_OPER_MODE_XX

/**************************** Type Definitions *******************************/

/**
 * This typedef contains configuration information for the device.
 */
typedef struct
{
    u32     instance_id; /**< Device instance id */
    uintptr base_addr; /**< Device base address */
} FooxxConfig; 

/**
 * This typedef contains driver instance data. The user is required to allocate a
 * variable of this type for every device in the system. A pointer
 * to a variable of this type is then passed to the driver API functions.
 */
typedef struct
{
    FooxxConfig config;      /**< Current active configs */
    u32         is_ready;    /**< Device is initialized and ready */
} Fooxx; /**< Device instance */

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
/**
 * @name: FXxxLookupConfig
 * @msg: Get the device instance default configure
 * @return {*}
 * @param {u32} instance_id
 */
const FooxxConfig *FXxxLookupConfig(u32 instance_id);

/*
 * @name: FooxxCfgInitialize
 * @msg:  Initializes a specific instance such that it is ready to be used.
 * @param {Fooxx} *instance_p is a pointer to the driver instance.
 * @param {FooxxConfig} *config_p is a reference to a structure containing information
 *		                about a specific driver.
 * @return SUCCESS if initialization was successful
 *         ERROR 
 */
FError FooxxCfgInitialize(Fooxx *instance_p, const FooxxConfig *cofig_p);

/**
 * @name: FooxxDeInitialize
 * @msg: DeInitialization function for the device instance
 * @return {*}
 * @param {Fooxx} *instance_p
 */
void FooxxDeInitialize(Fooxx *instance_p);

#ifdef __cplusplus
}
#endif


#endif
