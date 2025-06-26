/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: fcanspi_intr.c
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for can_spi interrupt handling.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
 */

#include "fcanspi.h"
#include "fmcp2515.h"
#include "fgpio.h"
#include "fgpio_hw.h"
#include "fspim_hw.h"
#include "fdebug.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "stdio.h"
#include "fio_mux.h"  // 新增IOMux头文件
#include "fsleep.h"

/************************** 宏定义 ​*******************************************/
#define FCANSPI_INTR_DEBUG_TAG   "CANSPI-INTR"
#define FCANSPI_INTR_ERROR(format, ...)   FT_DEBUG_PRINT_E(FCANSPI_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCANSPI_INTR_INFO(format, ...)    FT_DEBUG_PRINT_I(FCANSPI_INTR_DEBUG_TAG, format, ##__VA_ARGS__)

/* 硬件特定配置 - 根据实际硬件调整GPIO ID */
#define INTR_GPIO_ID    FGPIO_ID(FGPIO_CTRL_5,  FGPIO_PIN_9) 

/************************** 静态变量 ​*****************************************/
static FCanSpiRxCallback rx_callback = NULL;
static FGpio intr_gpio;            /* 中断GPIO实例 */
static boolean is_intr_enabled = FALSE;
static u32 canspi_irq_num = 0;     /* 中断号 */

/************************** 函数实现 ​*****************************************/

/**
 * @brief MCP2515中断服务函数
 * @param vector 中断向量号
 * @param param 用户参数(未使用)
 */
static void FCanSpiIntrHandler(s32 vector, void *param)
{
    u8 intf_reg;

    FSpimCsOnOff(FALSE);

    /* 读取中断标志寄存器 */
    
    intf_reg = FMcp2515ReadByte(FMCP2515_CANINTF);
    FCANSPI_INTR_INFO("intf_reg = 0x%02X\r\n", intf_reg);

    
    /* 处理接收中断 */
    if (intf_reg & (FMCP2515_RX0IF | FMCP2515_RX1IF))
    {
        FCanSpiMsg msg;
        
        /* 读取所有待处理消息 */
        while (FCanSpiReceive(&msg))
        {
            if (rx_callback != NULL)
            {
                rx_callback(&msg); /* 调用用户回调 */
            }
        }
        
        /* 清除接收中断标志 */
        FMcp2515BitModify(FMCP2515_CANINTF, 
                         (FMCP2515_RX0IF | FMCP2515_RX1IF), 
                         0x00);
    }

    /* 处理错误中断 */
    if (intf_reg & FMCP2515_ERRIF)
    {
        u8 eflg_reg = FMcp2515ReadByte(FMCP2515_EFLG);
        FCANSPI_INTR_ERROR("CAN error detected! EFLG=0x%02X", eflg_reg);
        
        /* 清除错误中断标志 */
        FMcp2515BitModify(FMCP2515_CANINTF, FMCP2515_ERRIF, 0x00);
    }

    /* 清除GPIO中断标志 (关键步骤!) */
    FGpioWriteReg32(intr_gpio.config.base_addr, FGPIO_PORTA_EOI_OFFSET, BIT(intr_gpio.config.pin));
}

/**
 * @brief 初始化CAN SPI中断接收
 * @param cb 接收回调函数指针
 */
void FCanSpiSetupInterrupt(FCanSpiRxCallback cb)
{
    FError ret;
    const FGpioConfig *gpio_cfg = FGpioLookupConfig(INTR_GPIO_ID);
    u32 cpu_id;

    FASSERT(gpio_cfg != NULL);

    FIOMuxInit();
    
    /* 初始化IOMux配置为GPIO功能 */
#if defined(CONFIG_D2000_TEST_BOARD)
    FIOPadSetGpioMux(gpio_cfg->ctrl, gpio_cfg->port, gpio_cfg->pin);
#else
    FIOPadSetGpioMux(gpio_cfg->ctrl, gpio_cfg->pin);
#endif

    /* 初始化GPIO实例 */
    ret = FGpioCfgInitialize(&intr_gpio, gpio_cfg);
    if (ret != FT_SUCCESS)
    {
        FCANSPI_INTR_ERROR("GPIO init failed: 0x%X", ret);
        return;
    }

    /* 配置GPIO方向为输入 */
    FGpioSetDirection(&intr_gpio, FGPIO_DIR_INPUT);

    /* 配置中断类型为下降沿触发 */
    FGpioSetInterruptType(&intr_gpio, FGPIO_IRQ_TYPE_EDGE_FALLING);
    
    /* 注册中断回调 */
    FGpioRegisterInterruptCB(&intr_gpio, FCanSpiIntrHandler, NULL);

    /* 获取中断号并配置中断控制器 */
    canspi_irq_num = intr_gpio.config.irq_num;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(canspi_irq_num, cpu_id);
    InterruptSetPriority(canspi_irq_num, 0); // 最高优先级
    
    /* 安装中断处理程序 */
    InterruptInstall(canspi_irq_num, FGpioInterruptHandler, NULL, NULL);
    InterruptUmask(canspi_irq_num);

    FCanSpiIntrEnable(TRUE);


    rx_callback = cb;
    is_intr_enabled = TRUE;
    
    FCANSPI_INTR_INFO("CAN interrupt initialized on GPIO%d-%c-%d", 
                     gpio_cfg->ctrl, 
                     (gpio_cfg->port == FGPIO_PORT_A) ? 'A' : 'B',
                     gpio_cfg->pin);
}

/**
 * @brief 使能/禁用CAN中断
 * @param enable TRUE-使能, FALSE-禁用
 */
void FCanSpiIntrEnable(boolean enable)
{
    if (is_intr_enabled == enable)
        return;

    if (enable)
    {
        /* 使能GPIO和MCP2515中断 */
        FGpioSetInterruptMask(&intr_gpio, TRUE);
        FMcp2515WriteByte(FMCP2515_CANINTE, FMCP2515_RX0IE | FMCP2515_RX1IE | FMCP2515_ERRIE);
    }
    else
    {
        /* 禁用GPIO和MCP2515中断 */
        FGpioSetInterruptMask(&intr_gpio, FALSE);
        FMcp2515WriteByte(FMCP2515_CANINTE, 0x00);
        /* 清除中断标志 */
        FMcp2515WriteByte(FMCP2515_CANINTF, 0x00); 
    }
    
    is_intr_enabled = enable;
}

/**
 * @brief 获取中断使能状态
 * @return TRUE-中断已使能, FALSE-中断已禁用
 */
boolean FCanSpiIntrIsEnabled(void)
{
    return is_intr_enabled;
}