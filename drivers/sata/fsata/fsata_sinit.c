/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: fsata_sinit.c
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-18 09:04:15
 * Description:  This files is for sata static init
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "fsata.h"


/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

extern const FSataConfig FSataConfigTbl;

/*****************************************************************************/
/**
 * @name: SataLookupConfig
 * @msg: get rtc configs by id
 * @return {*}
 * @param {u32} instanceId, id of sata ctrl
 */
const FSataConfig *FSataLookupConfig(void)
{
    const FSataConfig *pconfig = NULL;

    pconfig = &FSataConfigTbl;

    return (const FSataConfig *)pconfig;  
}
