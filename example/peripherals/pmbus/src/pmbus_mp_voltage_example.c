/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: pmbus_mp_voltage_example.c
 * Date: 2023-10-08 17:15:16
 * LastEditTime: 2023-10-08 17:15:16
 * Description:  This file is for pmbus mp chip voltage example function implementation.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------    --------------------------------------
 *  1.0  liqiaozhong  2023/10/08   add mp detect and voltage examples
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fio_mux.h"
#include "fparameters.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fi2c.h"
#include "fi2c_hw.h"
#include "pmbus_mp_voltage_example.h"
/************************** Constant Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define GET_REG16_BITS(x, a, b)                  (u16)((((u16)(x)) & BIT_MASK(a + 1UL)) >> b)

/*
 * MP29xx chip register addresses
 */
#define PAGE                   0X00 /* [5:0] Page set */
#define OPERATION              0X01 /* [7:0] operation set */
#define MFR_VR_MULTI_CONFIG_R1 0X0D /* [4] selects the rail 1 VID resolution */
#define MFR_VR_MULTI_CONFIG_R2 0X1D /* [4] selects the rail 2 VID resolution */
#define VOUT_COMMAND           0X21 /* [8:0] set the VREF VID during PMBus override mode */
#define MFR_DC_LOOP_CTRL       0X59 /* [15] vout in VID or direct */
#define MFR_VR_CONFIG2         0X5e /* [11] PVID mode [9] PMBUS mode */
#define STATUS_BYTE            0X78 /* [7] MTP idle; [6] VOUT is off */
#define READ_VOUT              0X8b /* [11:0] pmbus VONSE-VORTN voltage */

#define SVID_PRODUCT_ID        0x9A /* [7:0] */

#define PMBUS_COMTROLLER_ID    FI2C1_ID /* 为了保护主机芯片，暂时只能使用1号控制器 */
#define PMBUS_SLAVE_ADDR       0x50


#define FPMBUS_EXAMPLE_TAG "FPMBUS_EXAMPLE"
#define FPMBUS_ERROR(format, ...)   FT_DEBUG_PRINT_E(FPMBUS_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FPMBUS_WARN(format, ...)    FT_DEBUG_PRINT_W(FPMBUS_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FPMBUS_INFO(format, ...)    FT_DEBUG_PRINT_I(FPMBUS_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FPMBUS_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FPMBUS_EXAMPLE_TAG, format, ##__VA_ARGS__)

/* for user */
#define TARGET_VOLTAGE_1      1.2 /* voltage that rail 1 will set, unit：V */
#define TARGET_VOLTAGE_2      1.2 /* voltage that rail 2 will set, unit：V */
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FI2c pmbus_instance;
static FI2cConfig pmbus_config;
/******************************** Function ***********************************/
static int PmbusInit(void)
{
    FError ret = FT_SUCCESS;
    const FI2cConfig *config_p = NULL;

    config_p = FI2cLookupConfig(PMBUS_COMTROLLER_ID);
    pmbus_config = *config_p;

    FI2cDeInitialize(&pmbus_instance);
    ret = FI2cCfgInitialize(&pmbus_instance, &pmbus_config);
    if (ret != FT_SUCCESS)
    {
        FPMBUS_ERROR("FI2cCfgInitialize() fail.");
        return ret;
    }
    /*set the i2c parameters */
    ret = FI2cSetAddress(&pmbus_instance, FI2C_MASTER, PMBUS_SLAVE_ADDR);
    if (FI2C_SUCCESS != ret)
    {
        printf("set mio slave parameters failed, ret: 0x%x\r\n", ret);
        return ret;
    }

    ret = FI2cSetSpeed(&pmbus_instance, FI2C_SPEED_STANDARD_RATE, TRUE);
    if (FI2C_SUCCESS != ret)
    {
        printf("set mio slave parameters failed, ret: 0x%x\r\n", ret);
        return ret;
    }

    return 0;
}

static int MpchipInfoGet(void)
{
    u8 data_buf[2]; /* [0] for low 8-bits and [1] for high 8-bits */

    /* set to Page 0 */
    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8));

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, SVID_PRODUCT_ID, 1, data_buf, sizeof(u8));
    if (data_buf[0] != 0x78 && data_buf[0] != 0x75)
    {
        FPMBUS_ERROR("Detect error!!!, svid product id: 0x%x", data_buf[0]);
        return -1;
    }
    printf("Detected a mpchip with svid product id: 0x%x\r\n", data_buf[0]);

    return 0;
}

static int MpchipRail1Voltage(void)
{
    int vid_step;
    int vid_offset;
    float voltage;
    u8 data_buf[2]; /* [0] for low 8-bits and [1] for high 8-bits */
    u16 register_p;

    /* rail 1 operation */
    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8)); /* set to PAGE 0 */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, MFR_VR_CONFIG2, 1, data_buf, sizeof(u16));
    data_buf[1] |= BIT(1);
    data_buf[1] &= ~BIT(3);
    FI2cMasterWritePoll(&pmbus_instance, MFR_VR_CONFIG2, 1, data_buf, sizeof(u16)); /* disable PVID mode and 
                                                                                       enable PMBus override mode */

    data_buf[0] = 0x80;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, OPERATION, 1, data_buf, sizeof(u8)); /* disable AVSBus mode, set into Normal on */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, MFR_DC_LOOP_CTRL, 1, data_buf, sizeof(u16));
    if (!GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 15, 15))
    {
        printf("\r\nRail 1 voltage will show in direct format, 1mV/LSB.\r\n");
    }

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, READ_VOUT, 1, data_buf, sizeof(u16)); /* read voltage */
    register_p = GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 11, 0);
    voltage = (float)register_p / 1000.0f;
    printf("Rail 1 initial reference voltage: %.2fV\r\n", voltage);

    data_buf[0] = 0x2;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8)); /* set to PAGE 2 */
    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, MFR_VR_MULTI_CONFIG_R1, 1, data_buf, sizeof(u16));
    if (GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 4, 4)) /* get VID resolution and offset */
    {
        vid_step = 5;
        vid_offset = 49; /* defalut offset used in voltage formula */
    }
    else
    {
        vid_step = 10;
        if (GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 13, 13))
        {
            vid_offset = 29;
        }
        else
        {
            vid_offset = 49;
        }
    }

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8)); /* set to PAGE 0 */

    printf("Try setting rail 1 reference voltage to %.2fV\r\n", TARGET_VOLTAGE_1);
    data_buf[0] = (u8)(((TARGET_VOLTAGE_1 * 1000) / vid_step) - vid_offset); /* voltage formula */
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, VOUT_COMMAND, 1, data_buf, sizeof(u16)); /* set output reference voltage */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, READ_VOUT, 1, data_buf, sizeof(u16)); /* read output voltage */
    register_p = GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 11, 0);
    voltage = (float)register_p / 1000.0f;
    if (voltage + 0.1 >= TARGET_VOLTAGE_1 && voltage - 0.1 <= TARGET_VOLTAGE_1)
    {
        printf("Successfully set rail 1 reference voltage to %.2fV\r\n", voltage);
    }
    else
    {
        printf("Set rail 1 reference voltage fail, present reference voltage: %.2fV\r\n", voltage);
        return -1;
    }

    return 0;
}

static int MpchipRail2Voltage(void)
{
    int vid_step;
    int vid_offset;
    float voltage;
    u8 data_buf[2]; /* [0] for low 8-bits and [1] for high 8-bits */
    u16 register_p;

    /* rail 2 operation */
    data_buf[0] = 0x1;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8)); /* set to PAGE 1 */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, MFR_VR_CONFIG2, 1, data_buf, sizeof(u16));
    data_buf[1] |= BIT(1);
    data_buf[1] &= ~BIT(3);
    FI2cMasterWritePoll(&pmbus_instance, MFR_VR_CONFIG2, 1, data_buf, sizeof(u16)); /* disable PVID mode and 
                                                                                       enable PMBus override mode */

    data_buf[0] = 0x80;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, OPERATION, 1, data_buf, sizeof(u8)); /* disable AVSBus mode, set into Normal on */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, MFR_DC_LOOP_CTRL, 1, data_buf, sizeof(u16));
    if (!GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 15, 15))
    {
        printf("\r\nRail 2 voltage will show in direct format, 1mV/LSB.\r\n");
    }

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, READ_VOUT, 1, data_buf, sizeof(u16)); /* read voltage */
    register_p = GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 11, 0);
    voltage = (float)register_p / 1000.0f;
    printf("Rail 2 initial reference voltage: %.2fV\r\n", voltage);

    data_buf[0] = 0x2;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8)); /* set to PAGE 2 */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, MFR_VR_MULTI_CONFIG_R2, 1, data_buf, sizeof(u16));
    if (GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 3, 3)) /* get VID resolution and offset */
    {
        vid_step = 5;
        vid_offset = 49;
    }
    else
    {
        vid_step = 10;
        if (GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 12, 12))
        {
            vid_offset = 29;
        }
        else
        {
            vid_offset = 49;
        }
    }

    data_buf[0] = 0x1;
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, PAGE, 1, data_buf, sizeof(u8)); /* set to PAGE 1 */

    printf("Try setting rail 2 reference voltage to %.2f\r\n", TARGET_VOLTAGE_2);
    data_buf[0] = (u8)(((TARGET_VOLTAGE_2 * 1000) / vid_step) - vid_offset); /* voltage formula */
    printf("set output vol: 0x%x\r\n", data_buf[0]);
    data_buf[1] = 0;
    FI2cMasterWritePoll(&pmbus_instance, VOUT_COMMAND, 1, data_buf, sizeof(u16)); /* set output reference voltage */

    data_buf[0] = 0;
    data_buf[1] = 0;
    FI2cMasterReadPoll(&pmbus_instance, READ_VOUT, 1, data_buf, sizeof(u16)); /* read output voltage */
    register_p = GET_REG16_BITS((u16)(data_buf[0] + (data_buf[1] << 8)), 11, 0);
    voltage = (float)register_p / 1000.0f;
    if (voltage + 0.1 >= TARGET_VOLTAGE_2 && voltage - 0.1 <= TARGET_VOLTAGE_2)
    {
        printf("Successfully set rail 2 reference voltage to %.2fV\r\n", voltage);
    }
    else
    {
        printf("Set rail 2 reference voltage fail, present reference voltage: %.2fV\r\n", voltage);
        return -1;
    }

    return 0;
}

/* example function used in cmd */
int FPmbusMpVoltageExample(void)
{
    int ret = 0;
    int err = 0;

    ret = PmbusInit();
    if (ret)
    {
        err = -1;
        goto end;
    }
    
    ret = MpchipInfoGet();
    if (ret)
    {
        err = -1;
        goto end;
    }

    ret = MpchipRail1Voltage();
    if (ret)
    {
        err = -1;
        goto end;
    }

    ret = MpchipRail2Voltage();
    if (ret)
    {
        err = -1;
        goto end;
    }

end:
    FI2cDeInitialize(&pmbus_instance);
    if (0 == err)
    {
        printf("\r\n%s@%d: PMBus MP-chip voltage change example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("\r\n%s@%d: PMBus MP-chip voltage change example [failure].\r\n", __func__, __LINE__);
    }
   
    return err;
}