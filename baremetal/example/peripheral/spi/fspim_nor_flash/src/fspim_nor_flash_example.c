/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: fspim_nor_flash_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:48:02
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <string.h>
#include "ft_debug.h"
#include "fsleep.h"
#include "fspim.h"
#include "fspim_hw.h" /* include low-level header file for internal probe */
#include "fpinctrl.h"
#include "fgpio.h"
#include "interrupt.h"
#include "fsleep.h"
#include "fspim_nor_flash_example.h"

/* definition of cmd for s25fs */
#define S25FS_ENABLE_WR             0x06
#define S25FS_DISABLE_WR            0x04
#define S25FS_READ_ID               0x9F
#define S25FS_READ_4BYTE_ADD        0x13
#define S25FS_ERASE_4BYTE_ADD       0x21
#define S25FS_READ_STATUS_1         0x05
#define S25FS_READ_FLASH_PARAM      0x5A

#define FSPIM_NOR_FLASH_CS_ON       TRUE
#define FSPIM_NOR_FLASH_CS_OFF      FALSE 

#define FSPIM_DEBUG_TAG "SPIM-FLASH"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)   FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

static FSpim spim;
static FGpio gpio;
static boolean rx_done = FALSE;
static const FGpioPinIndex cs_pin =
{
    .port = FGPIO_PORT_A,
    .pin = FGPIO_PIN_5
};

void FSpimInternalProbe(uintptr base_addr)
{
    typedef struct 
    {
        uintptr     offset;
        const char *name;
    } FSpimRegisterMap;

    static FSpimRegisterMap reg_info[] =
    {
        /* offset map of SPI register */
        {FSPIM_CTRL_R0_OFFSET       ,"CTRLR0"},
        {FSPIM_CTRL_R1_OFFSET       ,"CTRLR1"},
        {FSPIM_SSIENR_OFFSET        ,"SSIENR"},
        {FSPIM_MWCR_OFFSET          ,"MWCR"},
        {FSPIM_SER_OFFSET           ,"SER"},
        {FSPIM_BAUD_R_OFFSET        ,"BAUDR"},
        {FSPIM_TXFTL_R_OFFSET       ,"TXFTLR"},
        {FSPIM_RXFTL_R_OFFSET       ,"RXFTLR"},
        {FSPIM_TXFLR_OFFSET         ,"TXFLR"},
        {FSPIM_RXFLR_OFFSET         ,"RXFLR"},
        {FSPIM_SR_OFFSET            ,"SR"},
        {FSPIM_IMR_OFFSET           ,"IMR"},
        {FSPIM_ISR_OFFSET           ,"ISR"},
        {FSPIM_RIS_R_OFFSET         ,"RISR"},
        {FSPIM_TXOI_CR_OFFSET       ,"TXOICR"},
        {FSPIM_RXOI_CR_OFFSET       ,"RXOICR"},
        {FSPIM_RXUI_CR_OFFSET       ,"RXUICR"},
        {FSPIM_MSTI_CR_OFFSET       ,"MSTICR"},
        {FSPIM_ICR_OFFSET           ,"ICR"},
        {FSPIM_DMA_CR_OFFSET        ,"DMACR"},
        {FSPIM_DMA_TDLR_OFFSET      ,"DMATDLR"},
        {FSPIM_DMA_RDLR_OFFSET      ,"DMARDLR"},
        {FSPIM_IDR_OFFSET           ,"IDR"},
        {FSPIM_DR_OFFSET            ,"DR"},
        {FSPIM_RX_SAMPLE_DLY_OFFSET ,"RX_SAMPLE_DLY"}
    };

    size_t loop;
    const size_t reg_num = sizeof(reg_info) / sizeof(reg_info[0]);

    FSPIM_INFO("===internal probe beg===");

    for (loop = 0; loop < reg_num; loop++)
    {
        FSPIM_INFO("    [%s] : 0x%x", 
                        reg_info[loop].name, 
                        FSPIM_READ_REG32(base_addr, reg_info[loop].offset));
    }

    FSPIM_INFO("===internal probe end===");
}

static int FSpimNorFlashSetupCs()
{
    FGpioConfig input_cfg = *FGpioLookupConfig(FGPIO_ID_1);
    FGpio *gpio_p = &gpio;
    FError ret = FSPIM_SUCCESS;

    memset(gpio_p, 0, sizeof(*gpio_p));

    FPinSetFunc(FIOCTRL_SPI0_CSN0_PAD, FPIN_FUNC1);  /* spi0-csn0: func 1, work as gpio to ctrl cs */
    (void)FGpioCfgInitialize(gpio_p, &input_cfg);
    FGpioSetDirection(gpio_p, cs_pin, FGPIO_DIR_OUTPUT);
    return 0;
}

static void FSpimNorflashSetCs(boolean on)
{
    FGpio *gpio_p = &gpio;

    if (on)
        FGpioSetOutputValue(gpio_p, cs_pin, FGPIO_PIN_LOW);
    else
        FGpioSetOutputValue(gpio_p, cs_pin, FGPIO_PIN_HIGH);

    fsleep_microsec(10);
}

static void FSpimSendRxDoneEvent(void *instance_p, void *param)
{
    FASSERT(instance_p && param);
    FSpim *spim_p = (FSpim *)instance_p;
    boolean *done_flag = (boolean *)param;

    *done_flag = TRUE;
    return;
}

static int FSpimWaitRxDone(int timeout)
{
    while (TRUE != rx_done)
    {
        fsleep_microsec(2);

        if (0 >= --timeout)
            break;
    }

    if (0 >= timeout)
    {
        FSPIM_ERROR("wait rx timeout \r\n");
        return -1;
    }

    return 0;
}

FError FSpimSetupInterrupt(FSpim *instance_p)
{
	FASSERT(instance_p);
    FSpimConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 evt;
    u32 mask;

	if (FT_COMPONENT_IS_READY != instance_p->is_ready)
	{
		FSPIM_ERROR("device is already initialized!!!");
		return FSPIM_ERR_NOT_READY;
	}

	if (TRUE == instance_p->is_busy)
	{
		FSPIM_ERROR("device is busy!!!");
        return FSPIM_ERR_BUS_BUSY;
    }

    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);

    /* register intr callback */
    InterruptInstall(config_p->irq_num, 
                     FSpimInterruptHandler, 
                     instance_p, 
                     NULL);

    /* enable tx fifo overflow / rx overflow / rx full */
    FSpimMaskIrq(base_addr, FSPIM_IMR_ALL_BITS);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FSPIM_SUCCESS;    
}

int FSpimNorflashInit()
{
    FSpimConfig input_cfg = *FSpimLookupConfig(0);
    FSpim *spim_p = &spim;
    FError ret = FSPIM_SUCCESS;
    u8 tx_cmd = S25FS_READ_ID;
    u8 id_buf[3] = {0};
    u32 slave_dev = FSPIM_SLAVE_DEV_0;
    fsize_t loop;

    memset(spim_p, 0, sizeof(*spim_p));

    if (0 != FSpimNorFlashSetupCs())
        return -1;
    else
        FSPIM_INFO("cs pin setup done");

    input_cfg.slave_dev_id = FSPIM_SLAVE_DEV_0;
    input_cfg.cpha = FSPIM_CPHA_2_EDGE;
    input_cfg.cpol = FSPIM_CPOL_LOW;
    input_cfg.n_bytes = 1;

    ret = FSpimCfgInitialize(spim_p, &input_cfg);
    if (FSPIM_SUCCESS != ret)
        return -2;
    else
        FSPIM_INFO("spi init successed");

    ret = FSpimSetupInterrupt(spim_p);
    if (FSPIM_SUCCESS != ret)
        return -6;
    else
        FSPIM_INFO("init intrrupt success");    
   
    FSpimRegisterIntrruptHandler(spim_p, FSPIM_INTR_EVT_RX_DONE, FSpimSendRxDoneEvent, &rx_done);

    if (FSPIM_SUCCESS != FSpimSetOptions(spim_p, FSPIM_SET_OPTION_SELECT_SLAVE, (void *)(uintptr)slave_dev, sizeof(slave_dev)))
        return -5;

    FSpimNorflashSetCs(FSPIM_NOR_FLASH_CS_ON);
    
    rx_done = FALSE;
    ret = FSpimTransferIntrrupt(spim_p, &tx_cmd, NULL, 1);
    if (FSPIM_SUCCESS != ret)
        return -3; 

    /* wait rx done */
    if (0 != FSpimWaitRxDone(100))
        return -6;
    else
        FSPIM_INFO("spi transfer done");

    rx_done = FALSE;
    ret = FSpimTransferIntrrupt(spim_p, NULL, id_buf, sizeof(id_buf));
    if (FSPIM_SUCCESS != ret)
        return -4; 

    /* wait rx done */
    if (0 != FSpimWaitRxDone(100))
        return -7;
    else
        FSPIM_INFO("spi transfer done");

    FSpimNorflashSetCs(FSPIM_NOR_FLASH_CS_OFF);

    printf("get id: ");
    for (loop = 0; loop < sizeof(id_buf); loop++)
    {
        printf("0x%x ", id_buf[loop]);
    }
    printf("\r\n");

    return 0;
}

int FSpimNorflashDeInit()
{
    FSpim *spim_p = &spim;
    FError ret = FSPIM_SUCCESS;

    FSpimDeInitialize(spim_p);

    return 0;
}

int FSpimDriverInfo()
{
    printf("Error code \r\n");
    printf("    prefix: 0x%x\r\n", FSPIM_ERR_CODE_PREFIX);
    printf("    num: %d\r\n", FSPIM_NUM_OF_ERR_CODE);
    printf("    ==========\r\n");
    printf("        [0x%x] %s \r\n", FSPIM_SUCCESS, FSpimErrorToMessage(FSPIM_SUCCESS));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_INVAL_STATE, FSpimErrorToMessage(FSPIM_ERR_INVAL_STATE));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_NOT_READY, FSpimErrorToMessage(FSPIM_ERR_NOT_READY));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_INVAL_PARAM, FSpimErrorToMessage(FSPIM_ERR_INVAL_PARAM));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_BUS_BUSY, FSpimErrorToMessage(FSPIM_ERR_BUS_BUSY));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_NOT_SUPPORT, FSpimErrorToMessage(FSPIM_ERR_NOT_SUPPORT));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_TIMEOUT, FSpimErrorToMessage(FSPIM_ERR_TIMEOUT));
    printf("        [0x%x] %s \r\n", FSPIM_ERR_TRANS_FAIL, FSpimErrorToMessage(FSPIM_ERR_TRANS_FAIL));
    printf("    ==========\r\n");

    return 0;
}