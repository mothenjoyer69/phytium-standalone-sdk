/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-11-04 16:53:07
 * @LastEditTime: 2021-11-04 17:42:08
 * @Description:  This files is for rtc static init
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "frtc.h"

extern const FRtcConfig FRtcConfigTbl;
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/*****************************************************************************/
/**
 * @name: RtcLookupConfig
 * @msg: get rtc configs by id
 * @return {*}
 * @param {u32} instanceId, id of rtc ctrl
 */
const FRtcConfig *FRtcLookupConfig(void)
{
    const FRtcConfig *pconfig = NULL;

    pconfig = &FRtcConfigTbl;

    return (const FRtcConfig *)pconfig;  
}
