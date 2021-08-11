/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-09 16:59:16
 * @LastEditTime: 2021-08-10 08:31:46
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "ft_assert.h"
#include "fsleep.h"
#include "mci_hw.h"
#include "mci.h"

u32 MciSendCmd(MciHostCtrl *pHost, u32 cmd, u32 arg)
{
    FT_ASSERTZERONUM(pHost);
    int retries = MCI_TIMEOUT;

    MCI_WRITE_REG(pHost, MCI_CMDARG, arg);

    /* wait card not busy */
    while ((MCI_READ_REG(pHost, MCI_STATUS) & MCI_STATUS_CARD_BUSY) && 
           (0 < --retries))
    {
        fsleep_microsec(1);
    }

    if (0 == retries)
    {
        MCI_ERROR("wait card busy timeout");
        return MCI_ERR_TIMEOUT;
    }

    cmd |= MCI_CMD_START;
    MCI_WRITE_REG(pHost, MCI_CMD, cmd);

    /* wait cmd start */
    retries = MCI_TIMEOUT;
    while ((MCI_READ_REG(pHost, MCI_CMD) & MCI_CMD_START) &&
           (0 < --retries))
    {
        fsleep_microsec(1);
    }
    
    if (0 >= retries)
    {
        MCI_ERROR("cmd start timeout");
        return MCI_ERR_TIMEOUT;
    }

    return MCI_SUCCESS;  
}

void MciRest(MciHostCtrl *pHost)
{
    FT_ASSERTVOID(pHost);
    u32 resetBits = MCI_CNTRL_FIFO_RESET | MCI_CNTRL_DMA_RESET;
    int retries = MCI_TIMEOUT;
    u32 ret = MCI_SUCCESS;

    MCI_SET_BIT(pHost, MCI_CNTRL, resetBits);

    while ((MCI_READ_REG(pHost, MCI_CNTRL) & resetBits) && 
           (0 < --retries)) /* do reset */
    {
        fsleep_microsec(1);
    }

    if (0 >= retries)
    {
        MCI_ERROR("send cmd timeout");
        return;
    }

    if (MCI_SUCCESS != MciSendCmd(pHost, MCI_CMD_UPD_CLK, 0)) /* update clk */
    {
        MCI_ERROR("update clock failed");
    }

    return;
}