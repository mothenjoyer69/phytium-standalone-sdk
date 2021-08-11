/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-04 10:57:13
 * @LastEditTime: 2021-08-09 13:49:17
 * @Description:  This files is for static init
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu   2021/8/6    init
 */
#include "ft_assert.h"
#include "parameters.h"
#include "sdci.h"

SdciHostConfig sdciHostCfgTbl[SDCI_HOST_INSTANCE_NUM] = {
    {
        .instanceId = SDCI_HOST_INSTANCE_0,
        .baseAddr = SDCI_HOST_0_BASEADDR,
        .dmaIrqNum = SDCI_HOST_0_DMA_INTR_IRQ,
        .cmdIrqNum = SDCI_HOST_0_CMD_INTR_IRQ,
        .errIrqNum = SDCI_HOST_0_ERR_INTR_IRQ,
        .enableIrq =
            {
                [SDCI_NORMAL_INTR] = FALSE,
                [SDCI_ERROR_INTR] = FALSE,
                [SDCI_DMA_BD_INTR] = FALSE,
            },
        .dmaIrqPriority = 0,
        .cmdIrqPriority = 0,
        .errIrqPriority = 0,
        .dmaIrqName = "SDCI-DMA-IRQ",
        .cmdIrqName = "SDCI-CMD-IRQ",
        .errIrqName = "SDCI-ERR-IRQ"
    }
};

const SdciHostConfig *SdciLookupConfig(u32 instanceId)
{
    const SdciHostConfig *pConfig = NULL;
    u32 index;

    for (index = 0; index < (u32)SDCI_HOST_INSTANCE_NUM; index++)
    {
        if (sdciHostCfgTbl[index].instanceId == instanceId)
        {
            pConfig = &sdciHostCfgTbl[index];
            break;
        }
    }

    return (SdciHostConfig *)pConfig;     
}
