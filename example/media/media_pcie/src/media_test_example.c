/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
 * All Rights Reserved.
 *
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
 *
 *
 * FilePath: media_test_example.c
 * Date: 2023-08-05 16:05:49
 * LastEditTime: 2023-08-10 16:05:49
 * Description:  This file is for lighting up the screen  and providing a example
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2023/08/10   Modify the format and establish the version
 */

/***************************** Include Files *********************************/
#include <string.h>
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fdebug.h"
#include "fio.h"
#include "fsleep.h"
#include "fassert.h"
#include "fmmu.h"
#include "fdc.h"
#include "fdp_hw.h"
#include "fdc_hw.h"
#include "fdc_common_hw.h"
#include "media_test_example.h"
#include "fpcie_ecam.h"
#include "fpcie_ecam_common.h"
#include "fpcie_ecam_msi.h"
#include "fdcdpx100.h"
/************************** Constant Definitions *****************************/
#define PCIE_MSI_DEVICE_MAX_NUM 32
/************************** Variable Definitions *****************************/
static uintptr bar_addr;
static FX100DcDp dcdp_config;
static GraphicsTest blt_buffer;
static FPcieEcam pcie_device;
static u8 static_frame_buffer_address[1920 * 1080 * 4] __attribute__((aligned(128))) = {0};/*Framebuffer 大小 (字节) = 屏幕宽度 (像素) × 屏幕高度 (像素) × 每像素位数 (bpp) / 8*/
/************************** Function Prototypes ******************************/

/**
 * @name: PhyFramebufferWrite
 * @msg:  write the rgb to the dc
 * @param {FDcCtrl} *instance_p is the struct of dc
 * @param {uintptr} offset is the addr
 * @param {u32} length is the length of the pixel
 * @param {void*} config is rgb value
 * @return Null
 */
static void PhyFramebufferWrite(FDcCtrl *instance_p, uintptr offset, u32 length,  void *config)
{
    u32 Index;
    for (Index = 0; Index < length; Index++)
    {
        FtOut32(dcdp_config.user_config->fb_virtual + offset + Index * 4, *((u32 *)(config + Index * 4))) ;
    }

    return;
}

/**
 * @name: BltVideoToFill
 * @msg:  fill the rgb into the dc
 * @param {FDcCtrl} *instance_p is the struct of dc
 * @param {GraphicsTest} config is the RGB value
 * @param {u32} width is the width of screen
 * @return Null
 */
static void BltVideoToFill(FDcCtrl *instance_p, GraphicsTest *config, u32 width, u32 height)
{
    FASSERT(instance_p  != NULL);
    FASSERT(config  != NULL);

    u32  Stride;
    u32  I;
    u32  J;
    u32  Blt;

    Stride = FDcWidthToStride(width, 32, 1);
    memcpy(&Blt, config, sizeof(GraphicsTest));
    for (I = 0; I < (height); I++)
    {
        for (J = 0; J < (width * 2); J++)
        {
            PhyFramebufferWrite(instance_p, I * Stride + J * 4, 1, &Blt);
        }
    }
}

/**
 * @name: FMediaCtrlProbe
 * @msg:  init the media control
 * @return ret,FMEDIA_DP_SUCCESS means success
 */
FError FMediaCtrlProbe(void)
{
    FError ret = FMEDIA_DCDP_SUCCESS;
    u32 index;
    FX100DcDpCfgInitialize(&dcdp_config);

    for (index = 0; index < FDCDP_INSTANCE_NUM; index ++)
    {
        dcdp_config.dc_instance_p[index].config = *FtX100DcLookupConfig(index, bar_addr);
        dcdp_config.dp_instance_p[index].config = *FtX100DpLookupConfig(index, bar_addr);
    }
    return ret;
}

/**
 * @name: FMediaDisplayDemo
 * @msg:  the demo for testing the media
 * @return Null
 */
void FMediaDisplayDemo(void)
{
    for (u32 index = 0; index < 3; index ++)
    {
        blt_buffer.Red = 0xff;
        blt_buffer.Green = 0xff;
        blt_buffer.Blue = 0x0;
        blt_buffer.reserve = 0;
        BltVideoToFill(&dcdp_config.dc_instance_p[index], &blt_buffer, 640, 480);
    }
    return ;
}

/**
 * @name: FMediaChannelDeinit
 * @msg:  deinit the dc
 * @param {u32} id is the channel_num of dc
 * @return Null
 */
FError FMediaChannelDeinit(u32 id)
{
    FError ret;
    ret = FX100DcDpDeInitialize(&dcdp_config, id);
    return ret;
}

/**
 * @name: FMediaDebug
 * @msg:  debug the dc
 * @param {u32} id is the channel_num of dc
 * @return Null
 */
void FMediaDebug(u32 id)
{
    u32 index;
    if (id == FDCDP_INSTANCE_NUM)
    {
        for (index = 0; index < FDCDP_INSTANCE_NUM; index ++)
        {
            FDcDump(dcdp_config.dc_instance_p[index].config.dcch_baseaddr);
            FDpDump(dcdp_config.dp_instance_p[index].config.dp_channe_base_addr);
        }
    }
    else
    {
        FDcDump(dcdp_config.dc_instance_p[id].config.dcch_baseaddr);
        FDpDump(dcdp_config.dp_instance_p[id].config.dp_channe_base_addr);
    }
}

static FError FPcieInit(FPcieEcam *pcie_device)
{
    FError ret = FT_SUCCESS;

    FPcieEcamCfgInitialize(pcie_device, FPcieEcamLookupConfig(FPCIE_ECAM_INSTANCE0), NULL);
    printf("\n");
    printf("	PCI:\n");
    printf("	B:D:F			VID:PID			parent_BDF			class_code\n");
    FPcieEcamEnumerateBus(pcie_device, 0) ;

    return ret;
}


FError FMediaPcieInit()
{
    FError ret = FMEDIA_DCDP_SUCCESS;

    s32 host;
    u32 class;
    const u32 class_code = 0x38000;
    u8 bus, device, function;
    u32 config_data ;
    ret = FPcieInit(&pcie_device);
    if (FMEDIA_DCDP_SUCCESS != ret)
    {
        printf("FPcieInit failed.\n");
    }

    /* find xhci host from pcie instance */
    for (host = 0; host < pcie_device.scans_bdf_count; host++)
    {

        bus     = pcie_device.scans_bdf[host].bus;
        device  = pcie_device.scans_bdf[host].device;
        function = pcie_device.scans_bdf[host].function;

        FPcieEcamReadConfigSpace(&pcie_device, bus, device, function, FPCIE_CCR_REV_CLASSID_REGS, &config_data) ;
        class =  config_data >> 8;

        if (class == class_code)
        {
            FPcieEcamReadConfigSpace(&pcie_device, bus, device, function, FPCIE_CCR_ID_REG, &config_data) ;

            printf("AHCI-PCI HOST found !!!, b.d.f = %x.%x.%x\r\n", bus, device, function);

            FPcieEcamReadConfigSpace(&pcie_device, bus, device, function, FPCIE_CCR_BAR_ADDR0_REGS, (u32 *)&bar_addr) ;

            if (0x0 == bar_addr)
            {
                printf("Bar address: 0x%lx\r\n", bar_addr);
            }
        }
    }
    return ret;
}

FError FMediaExample(void)
{
    FError ret = FMEDIA_DCDP_SUCCESS;
    u32 index;
    u32 start_index;
    u32 end_index;

    /*init sata and pcie*/
    ret = FMediaPcieInit();

    /*设置用户参数*/
    u32 channel = 2;/* 0 or 1 or 2*/
    if (channel == FDCDP_PCIE_NUM)
    {
        start_index = 0;
        end_index = FDCDP_PCIE_NUM;
    }
    else
    {
        start_index = 0;
        end_index = 2;
    }
    for (index = start_index; index < end_index; index ++)
    {
        dcdp_config.user_config[index].color_depth = 32;
        dcdp_config.user_config[index].width = 640;
        dcdp_config.user_config[index].height = 480;
        dcdp_config.user_config[index].refresh_rate = 60;
        dcdp_config.user_config[index].multi_mode = 0;
        dcdp_config.user_config[index].fb_phy = (uintptr)static_frame_buffer_address;
        dcdp_config.user_config[index].fb_virtual = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/
        dcdp_config.dc_instance_p[index].version = FDC_USE_PCIE;
    }
    ret = FMediaCtrlProbe();

    if (ret != FMEDIA_DCDP_SUCCESS)
    {
        printf("FMediaCtrlProbe probe error!\n");
        goto err;
    }

    ret = FX100DcDpInitialize(&dcdp_config, channel);
    if (ret != FMEDIA_DCDP_SUCCESS)
    {
        printf("FDcDpInitialize  error!\n");
        goto err;
    }

    FMediaDisplayDemo();

err:
    /* print message on example run result */
    if (FMEDIA_DCDP_SUCCESS == ret)
    {
        printf("%s@%d: Serial poll example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Serial poll example failed !!!, ret = %d \r\n", __func__, __LINE__, ret);
    }
    return ret;
}
