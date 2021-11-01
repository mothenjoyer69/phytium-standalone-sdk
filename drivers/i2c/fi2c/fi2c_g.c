/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:56:23
 * @LastEditTime: 2021-10-29 14:42:25
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/*  - This file contains a configuration table that specifies the configuration
- 驱动全局变量定义，包括静态配置参数 */

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "parameters.h"
#include "fi2c.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
/**
 * @name: FI2C_CONFIG_TBL
 * @msg: I2C驱动的默认配置参数
 */
const FI2cConfig FI2C_CONFIG_TBL[I2C_INSTANCE_NUM] =
{
    [I2C_INSTANCE_0] = 
    {
        .instance_id  = I2C_INSTANCE_0, 
        .base_addr = I2C_0_BASEADDR,
        .irq_num  = I2C_0_INTR_IRQ,
        .irq_prority = 0,
        .ref_clk_hz = I2C_REF_CLK_HZ,
        .work_mode = FI2C_MASTER,
        .slave_addr = 0,
        .slave_addr_len = 1,
        .use_7bit_addr = TRUE,
        .speed_rate = FI2C_SPEED_STANDARD_RATE
    },

    [I2C_INSTANCE_1] =
    {
        .instance_id  = I2C_INSTANCE_1, 
        .base_addr = I2C_1_BASEADDR,
        .irq_num  = I2C_1_INTR_IRQ,
        .irq_prority = 0,
        .ref_clk_hz = I2C_REF_CLK_HZ,        
        .work_mode = FI2C_MASTER,
        .slave_addr = 0,
        .slave_addr_len = 1,        
        .use_7bit_addr = TRUE,
        .speed_rate = FI2C_SPEED_STANDARD_RATE        
    },

    [I2C_INSTANCE_2] =
    {
        .instance_id  = I2C_INSTANCE_2, 
        .base_addr = I2C_2_BASEADDR,
        .irq_num  = I2C_2_INTR_IRQ,
        .irq_prority = 0,
        .ref_clk_hz = I2C_REF_CLK_HZ,
        .work_mode = FI2C_MASTER,
        .slave_addr = 0,
        .slave_addr_len = 1,        
        .use_7bit_addr = TRUE,
        .speed_rate = FI2C_SPEED_STANDARD_RATE        
    },    

    [I2C_INSTANCE_3] =
    {
        .instance_id  = I2C_INSTANCE_3, 
        .base_addr = I2C_3_BASEADDR,
        .irq_num  = I2C_3_INTR_IRQ,
        .irq_prority = 0,
        .ref_clk_hz = I2C_REF_CLK_HZ,        
        .work_mode = FI2C_MASTER,
        .slave_addr = 0,
        .slave_addr_len = 1,        
        .use_7bit_addr = TRUE,
        .speed_rate = FI2C_SPEED_STANDARD_RATE        
    }
};


/*****************************************************************************/
