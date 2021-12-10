/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 22:29:50
 * @LastEditTime: 2021-11-23 16:41:58
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
 */

/***************************** Include Files *********************************/
#include "ft_assert.h"

#include "ft_io.h"
#include "fsdio_hw.h"
#include "fsdio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
u32 FSdioGetInterruptMask(uintptr base_addr, u32 intr_type)
{
    FT_ASSERTZERONUM(FSDIO_MAX_INTR_TYPE > intr_type);
    u32 mask = 0;

    if (FSDIO_GENERAL_INTR == intr_type)
    {
        mask = FSDIO_READ_REG(base_addr, FSDIO_REG_INT_MASK_OFFSET);
    }
    else if (FSDIO_IDMA_INTR == intr_type)
    {
        mask = FSDIO_READ_REG(base_addr, FSDIO_REG_DMAC_INT_ENA_OFFSET);
    }

    return mask;    
}

void FSdioSetInterruptMask(uintptr base_addr, u32 intr_type, u32 set_mask, boolean enable)
{
    FT_ASSERTNONERETURN(FSDIO_MAX_INTR_TYPE > intr_type);
    u32 mask = FSdioGetInterruptMask(base_addr, intr_type);

    if (TRUE == enable)
        mask |= set_mask;
    else
        mask &= (~set_mask);

    if (FSDIO_GENERAL_INTR == intr_type)
    {
        /* value of 0 masks interrupt; 
           value of 1 enables interrupt */
        FSDIO_WRITE_REG(base_addr, FSDIO_REG_INT_MASK_OFFSET, mask);
    }
    else if (FSDIO_IDMA_INTR == intr_type)
    {
        /* when set, a interrupt is enable
        */
       FSDIO_WRITE_REG(base_addr, FSDIO_REG_DMAC_INT_ENA_OFFSET, mask);
    }

    return;    
}

void FSdioInterruptHandler(s32 vector, void *param)
{
    
}