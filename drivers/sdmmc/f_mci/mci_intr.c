/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-10 08:36:48
 * @LastEditTime: 2021-08-10 09:11:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "ft_assert.h"
#include "mci.h"
#include "mci_hw.h"

void MciDisableIntr(MciHostCtrl *pHost)
{
    FT_ASSERTVOID(pHost);
    u32 regVal;

    /* disable all intrrupts */
    MCI_WRITE_REG(pHost, MCI_INT_MASK, 0x0);
    MCI_WRITE_REG(pHost, MCI_DMAC_INT_ENA, 0x0);

    /* clear intrrupt status */
    regVal = MCI_READ_REG(pHost, MCI_RAW_INTS);
    MCI_WRITE_REG(pHost, MCI_RAW_INTS, regVal);
    regVal = MCI_READ_REG(pHost, MCI_DMAC_STATUS);
    MCI_WRITE_REG(pHost, MCI_DMAC_STATUS, regVal);
}

u32 MciEnableIntr(MciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);
    u32 ret = MCI_SUCCESS;

    /* enable card detect intr */
    MCI_SET_BIT(pHost, MCI_INT_MASK, MCI_INT_MASK_CD); 

    /* enable mci intr and use internal DMA */
    MCI_SET_BIT(pHost, MCI_CNTRL, MCI_CNTRL_INT_ENABLE |
		                          MCI_CNTRL_USE_INTERNAL_DMAC);

    return ret;
}