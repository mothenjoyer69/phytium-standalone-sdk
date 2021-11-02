/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-04-07 09:53:07
 * @LastEditTime: 2021-10-25 09:42:08
 * @Description:  This files is for uart static init
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "fpl011.h"
#include "parameters.h"

extern FPl011Config FPl011ConfigTable[FUART_NUM];

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/*****************************************************************************/
/**
 * @name: FPl011LookupConfig
 * @msg:  Initializes a specific FPl011 instance such that it is ready to be used.
 * @param  contains the ID of the device
 * @return {FPl011Config *}  A pointer to the configuration structure or NULL if the
 *		specified device is not in the system.
 */
const FPl011Config *FPl011LookupConfig(u32 instance_id)
{
    const FPl011Config *cfg_ptr = NULL;
    u32 index;
    
    for (index = 0; index < (u32)FUART_NUM; index++)
    {
        if (FPl011ConfigTable[index].instance_id == instance_id)
        {
            cfg_ptr = &FPl011ConfigTable[index];
            break;
        }
    }

    return (const FPl011Config *)cfg_ptr;
}
