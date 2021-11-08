/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-11-03 09:53:07
 * @LastEditTime: 2021-11-3 10:42:08
 * @Description:  This files is for wdt static init
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "fwdt.h"
#include "parameters.h"

extern FWdtConfig FWdtConfigTbl[WDT_INSTANCE_NUM];
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/*****************************************************************************/

/**
 * @name: FWdtLookupConfig
 * @msg: get wdt configs by id
 * @return {*} *FWdtConfig, wdt config address
 * @param {u32} instance_id, id of wdt ctrl
 */
const FWdtConfig *FWdtLookupConfig(u32 instance_id)
{
    const FWdtConfig *pconfig = NULL;
    u32 index;

    if(instance_id >= WDT_INSTANCE_NUM)
    {
        FWDT_ERROR("wdt id is not invalid.\r\n");
        return NULL;
    }
    
    for (index = 0; index < (u32)WDT_INSTANCE_NUM; index++)
    {
        if (FWdtConfigTbl[index].instance_id == instance_id)
        {
            pconfig = &FWdtConfigTbl[index];
            break;
        }
    }

    return (const FWdtConfig *)pconfig;  
}

