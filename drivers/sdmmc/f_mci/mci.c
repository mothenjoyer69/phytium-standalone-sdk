/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-09 16:59:07
 * @LastEditTime: 2021-08-10 09:17:57
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "ft_assert.h"
#include "mci.h"
#include "mci_hw.h"

extern void MciRest(MciHostCtrl *pHost);
extern void MciDisableIntr(MciHostCtrl *pHost);
extern u32 MciEnableIntr(MciHostCtrl *pHost);

u32 MciHostInit(MciHostCtrl *pHost, const MciHostConfig *pConfig)
{
    FT_ASSERTZERONUM(pHost);
    u32 regVal;
    u32 ret = MCI_SUCCESS;

    MCI_SET_BIT(pHost, MCI_PWREN, MCI_PWREN_ENABLE); /* power on */
    MCI_SET_BIT(pHost, MCI_CLKENA, MCI_CLKENA_CCLK_ENABLE); /* enable CMD clk */

    /* set voltage */
    regVal  = MCI_READ_REG(pHost, MCI_UHS_REG);
    regVal &= (~MCI_UHS_REG_VOLT); /* clear voltage bits */
    regVal |= MCI_UHS_3_3_VDD; /* select 3.3 V */
    MCI_WRITE_REG(pHost, MCI_UHS_REG, regVal);

    MciRest(pHost);

    /* enable card */
    MCI_SET_BIT(pHost, MCI_CARD_RESET, MCI_CARD_RESET_ENABLE);

    /* disable intrrupts */
    MciDisableIntr(pHost);

    /* enable card intrrupt */
    ret = MciEnableIntr(pHost);

    /* set timeout */
    regVal = MCI_DEFAULT_RESP_TMOUT | 
            (MCI_DEFAULT_DATA_TMOUT << MCI_DATA_TMOUT_SHIFT);
    MCI_WRITE_REG(pHost, MCI_TMOUT, regVal);

    MCI_INFO("HW initialization has been done.");
    return ret;
}

void MciHostDeInit(MciHostCtrl *pHost)
{
    /* power off and disable cmd clk */
    MCI_CLR_BIT(pHost, MCI_PWREN, MCI_PWREN_ENABLE); 
    MCI_CLR_BIT(pHost, MCI_CLKENA, MCI_CLKENA_CCLK_ENABLE);

    /* disable intrrupts */
    MciDisableIntr(pHost);    
}