/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-26 11:12:46
 * @LastEditTime: 2021-07-26 11:37:23
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "ft_assert.h"
#include "qspi.h"

u32 FSpiSetOptions(QSpiCtrl *pCtrl, QSpiOptions options, u32 value)
{
    FT_ASSERTNONVOID(NULL != pCtrl);
    FT_ASSERTNONVOID(FT_COMPONENT_IS_READY == pCtrl->isReady); 
    switch (options)
    {

    }

    return QSPI_SUCCESS;
}