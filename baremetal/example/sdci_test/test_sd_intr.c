/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-09 09:52:18
 * @LastEditTime: 2021-08-09 15:23:45
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <string.h>
#include "ft_types.h"
#include "ft_assert.h"
#include "parameters.h"
#include "fsleep.h"
#include "sdci.h"
#include "sdci_hw.h"

void SdciCardRemovedCB(void *pParam)
{
    FT_ASSERTVOID(pParam);
    SdciHostCtrl *pHost = pParam;
    printf("sdci : %d, card removed !!!\r\n", pHost->config.instanceId);
}

static SdciHostCtrl sdciIrq;
void SdcardCardRemoveIntrTest()
{
    u32 ret = SDCI_SUCCESS;
    u32 loop;
    u32 cnt = 0;

    memset(&sdciIrq, 0, sizeof(sdciIrq));
    sdciIrq.config = *SdciLookupConfig(SDCI_HOST_INSTANCE_0);

    sdciIrq.config.enableIrq[SDCI_NORMAL_INTR] = TRUE;
    sdciIrq.config.enableIrq[SDCI_DMA_BD_INTR] = FALSE;
    sdciIrq.config.enableIrq[SDCI_ERROR_INTR] = FALSE;

    ret = SdciHostInit(&sdciIrq, &sdciIrq.config);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("init failed 0x%x", ret);
        return;
    }

    SdciRegisterNormalEvtCallback(&sdciIrq, 
                                   SDCI_NORMAL_EVT_CARD_REMOVE, 
                                   SdciCardRemovedCB);

    ret = SdciSetClk(&sdciIrq, 25*1000*1000);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("set clock failed 0x%x", ret);
        return;
    }

    ret = SdciCardDetect(&sdciIrq);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("detect card failed 0x%x", ret);
        return;
    }

    printf("SD Card Discovered 0x%x size of long: 0x%x\r\n", ret, BITS_PER_LONG);
    SdciSetIntrMask(&sdciIrq, SDCI_NORMAL_INTR, SDCI_NORMAL_INT_STATUS_CR, TRUE);
    return;
}