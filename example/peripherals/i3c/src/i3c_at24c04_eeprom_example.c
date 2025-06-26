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
 * FilePath: i3c_at24c04_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for i3c at24c04 eeprom example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/10/12   first release
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fi3c.h"
#include "fi3c_hw.h"
#include "i3c_common.h"
#include "i3c_at24c04_eeprom_example.h"

#define AT24C04_ADDR 0x57
#define AT24C04_CLK_FREQ_HZ 400000
#define AT24C04_PAGE_MAX_BYTES 16

static FI3c master_device;

static void FI3cCmddEmpCallback(void *args)
{
    printf("I3C AT24C04 eeprom example.I3C cmd descriptor queun empty intr callback.\n");
}

static void FI3cIrqSet(FI3c *instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);

    /* Enable interrupts*/
    FI3cIntrEventConfig intr_event;
    memset(&intr_event, 0, sizeof(intr_event));
    intr_event.type = FI3C_INTR_EVENT_CMDD_EMP;
    intr_event.handler = FI3cCmddEmpCallback;
    intr_event.param = (void *)instance_p;
    FI3cMasterRegisterIntrHandler(instance_p, &intr_event);
    FI3cInterruptEnable(instance_p, intr_event.type);

    InterruptSetPriority(instance_p->config.irq_num, 0);
    InterruptInstall(instance_p->config.irq_num, FI3cMasterIntrHandler, instance_p, "i3c");
    InterruptUmask(instance_p->config.irq_num);
}

int FAt24c04EepromExample()
{
    FError ret = FI3C_SUCCESS;
    FI3c *instance_p = &master_device;
    const FI3cConfig *i3cconfig_p;
    FI3cConfig i3cconfig;
    u8 read_buf[16];
    u8 write_buf[16];
    for (u32 i = 0; i < 16; i++)
    {
        write_buf[i] = i;
    }
    /* get standard config of i3c */
    i3cconfig_p = FI3cLookupConfig(FI3C1_ID);
    /* Modify configuration */
    i3cconfig = *i3cconfig_p;
    i3cconfig.bus_mode = MIXED_FASH_BUS_MODE;
    i3cconfig.xmit_mode = FI3C_XMIT_BURST_STATIC_SUBADDR;
    i3cconfig.trans_mode = FI2C_MODE;
    i3cconfig.sub_scba = SUB_ADDRESS_8BIT;
    i3cconfig.i2c_sclrate = AT24C04_CLK_FREQ_HZ;
    /* Initialization */
    ret = FI3cCfgInitialize(instance_p, &i3cconfig);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("I3c initialize error.");
        goto exit;
    }

    FI3cIrqSet(instance_p);;

    ret = FI3cMasterManualDevInit(instance_p, 2, AT24C04_ADDR);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("Manual at24c04 eeprom dev failed.");
        goto exit;
    }

    ret = FI3cMasterWriteData(instance_p, AT24C04_ADDR, 0x0, write_buf, sizeof(write_buf));
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("Eeprom write data failed.");
        goto exit;
    }

    ret = FI3cMasterReadData(instance_p, AT24C04_ADDR, 0x0, read_buf, sizeof(read_buf));
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("Eeprom read data failed.");
        goto exit;
    }

    for (int i = 0; i < AT24C04_PAGE_MAX_BYTES; i++)
    {
        if (write_buf[i] != read_buf[i])
        {
            I3C_TEST_ERROR("Unequal reading and writing data from Eeprom!");
            goto exit;
        }
        else
        {
            printf("read_buf[%d] == 0x%x\n",i , read_buf[i]);
        }
    }
exit:
    /* interrupt deinit */
    InterruptMask(master_device.config.irq_num);
    /* i3c deinit */
    FI3cDeInitialize(&master_device);
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: i3c at24c04 eeprom example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: i3c at24c04 eeprom example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
