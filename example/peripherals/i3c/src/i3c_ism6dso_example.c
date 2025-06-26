/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: i3c_ism6dso_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for i3c ism6dso example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/10/12   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "fsleep.h"
#include "ftypes.h"
#include "i3c_common.h"
#include "fi3c.h"
#include "fi3c_hw.h"
#include "i3c_ism6dso_example.h"

#define ISM6DSO_CLK_FREQ_HZ 6000000
#define ISM6DSO_PIN_CTRL_REG 0x02
#define ISM6DSO_TEST_TIME 50
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
/* data structure used in example */

/************************** Variable Definitions *****************************/
/* variables used in example */
static FI3c i3c_ctrl;

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

/* function of i3c ism6dso example, 
   Note: make sure all resource allocated in FXxxExample has been de-allocated before exit */
int FI3cIsm6dsoExample()
{
    FError ret = 0;
    FI3c *instance_p = &i3c_ctrl;
    const FI3cConfig *i3cconfig_p;
    FI3cConfig i3cconfig;
    u8 dynamic_address;
    u8 read_buf;
    /*i3c mode requires sending the address once first*/
    u8 write_buf[2];
    u32 i;
    /* get standard config of i3c */
    i3cconfig_p = FI3cLookupConfig(FI3C1_ID);
    /* Modify configuration */
    i3cconfig = *i3cconfig_p;
    i3cconfig.bus_mode = MIXED_FASH_BUS_MODE;
    i3cconfig.xmit_mode = FI3C_XMIT_BURST_STATIC_SUBADDR;
    i3cconfig.trans_mode = FI3C_MODE;
    i3cconfig.sub_scba = SUB_ADDRESS_8BIT;
    i3cconfig.i3c_sclrate = ISM6DSO_CLK_FREQ_HZ;
    ret = FI3cCfgInitialize(instance_p, &i3cconfig);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("I3c initialize error.");
        goto exit;
    }
    
    ret = FI3cMasterSendCCC(instance_p, FI3C_ENTDAA_DC_CCC_CMD, 0x0 , 0, 0, NULL, FI3C_ENABLE_SEND_BCH);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("I3c send ccc ENTDAA failed.");
        goto exit;
    }

    ret = FI3cMasterGetSlaveDevInfo(instance_p);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("I3c get dev info failed.");
        goto exit;
    }

    dynamic_address = instance_p->dev[1].dev_cfg.slave_addr;
    printf("ism6dso dynamic_address == 0x%x\n", dynamic_address);
    
    for (i = 0; i < ISM6DSO_TEST_TIME; i++)
    {
        write_buf[0] = i;
        ret = FI3cMasterWriteData(instance_p, dynamic_address, ISM6DSO_PIN_CTRL_REG, &write_buf[0], sizeof(write_buf));
        if (ret != FI3C_SUCCESS)
        {
            I3C_TEST_ERROR("I3c write data failed.");
            goto exit;
        }

        ret = FI3cMasterReadData(instance_p, dynamic_address, ISM6DSO_PIN_CTRL_REG, &read_buf, sizeof(read_buf));
        if (ret != FI3C_SUCCESS)
        {
            I3C_TEST_ERROR("I3c read data failed.");
            goto exit;
        }

        if (read_buf != i)
        {
            I3C_TEST_ERROR("I3c ism6dso read data test failed.");
            ret = FI3C_ERR_FAILURE;
            goto exit;
        }
    }
    printf("I3c ism6dso read data test successfully.\n");

exit:
    /* i3c deinit */
    FI3cDeInitialize(&i3c_ctrl);
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: i3c ism6dso example test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: i3c ism6dso example test [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
