/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-04-07 09:53:07
 * @LastEditTime: 2021-10-25 09:38:41
 * @Description:  This files is for uart config
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "fpl011.h"
#include "parameters.h"


/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

const FPl011Config FPl011ConfigTable[FUART_NUM] = 
{
    {.instance_id = FUART0_ID,
     .base_address = FUART0_BASE_ADDR,
     .ref_clock_hz = FUART0_CLK_FREQ_HZ,
     .irq_num = FUART0_IRQ_NUM
     },
    {
     .instance_id =FUART1_ID,
     .base_address =FUART1_BASE_ADDR,
     .ref_clock_hz =FUART1_CLK_FREQ_HZ,
     .irq_num =FUART1_IRQ_NUM
     },
    {
     .instance_id =FUART2_ID,
     .base_address =FUART2_BASE_ADDR,
     .ref_clock_hz =FUART2_CLK_FREQ_HZ,
     .irq_num =FUART2_IRQ_NUM
     },
    {
     .instance_id =FUART3_ID,
     .base_address =FUART3_BASE_ADDR,
     .ref_clock_hz =FUART3_CLK_FREQ_HZ,
     .irq_num =FUART3_IRQ_NUM
     }
};
