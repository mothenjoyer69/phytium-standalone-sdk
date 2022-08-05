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
 * FilePath: fgpio_ops.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:29
 * Description:  This files is for gpio common functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/3/28    init commit
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "interrupt.h"
#include "parameters.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "cpu_info.h"

#include "fgpio.h"
#include "fgpio_ops.h"
#include "fpinctrl.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGPIO_DEBUG_TAG "FGPIO-OPS"
#define FGPIO_ERROR(format, ...) FT_DEBUG_PRINT_E(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_WARN(format, ...)  FT_DEBUG_PRINT_W(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_INFO(format, ...)  FT_DEBUG_PRINT_I(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_DEBUG(format, ...) FT_DEBUG_PRINT_D(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static FGpio gpio[FGPIO_NUM];
static FGpioPin gpio_pins[FGPIO_PORT_NUM][FGPIO_PIN_NUM];
static boolean gpio_init[FGPIO_NUM] = {FALSE};
static boolean irq_setup = FALSE;
static boolean irq_recv = FALSE;
static boolean irq_one_time = FALSE;

/*****************************************************************************/
static inline FGpioPin *FGpioOpsGetPinInstance(FGpioOpsIndex pin)
{
	return &gpio_pins[pin.pin_id.port][pin.pin_id.pin];
}

/**
 * @name: FGpioOpsGetPinIndex
 * @msg: 从字符串解析获得GPIO引脚索引
 * @return {int} FGPIO_OPS_OK 表示操作成功
 * @param {char} *str 输入字符串
 * @param {FGpioOpsIndex} *pin 输出GPIO引脚索引
 */
int FGpioOpsGetPinIndex(const char *str, FGpioOpsIndex *const pin)
{
	FASSERT(str && pin);
	u32 id_num = 0;
	char port = '0';
	u32 pin_num = 0;

	if (3 != sscanf(str, "%d-%c-%d", &id_num, &port, &pin_num))
	{
		FGPIO_ERROR("Parse as %d-%c-%d", id_num, port, pin_num);
		return FGPIO_OPS_INVALID_INPUT;
	}

	if ((id_num >= FGPIO_NUM) || 
	    ((port != 'a') && (port != 'b')) ||
		( pin_num >= FGPIO_PIN_NUM))
	{
		FGPIO_ERROR("Wrong pin index");
		return FGPIO_OPS_INVALID_INPUT;
	}

	pin->ctrl_id = id_num;
#if defined(FGPIO_VERSION_1) /* FT2000-4, D2000 */
	pin->pin_id.port = (('a' == port) ? FGPIO_PORT_A : FGPIO_PORT_B);
#elif defined(FGPIO_VERSION_2) /* E2000 GPIO 3 ~ 5 */
	pin->pin_id.port = FGPIO_PORT_A;
#else
	#error "Invalid GPIO version !!!"
#endif
	pin->pin_id.pin = (FGpioPinIndex)pin_num;

	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsSetPinMux
 * @msg: 设置引脚复用为GPIO
 * @return {int} FGPIO_OPS_OK 表示操作成功
 * @param {FGpioOpsIndex} pin GPIO 引脚
 * @param {boolean} enabled TRUE: 使能 GPIO 引脚, FALSE: 去使能 GPIO 引脚
 * @param {FPinPull} pull 引脚上下拉设置
 */
#if defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
static int FGpioOpsSetPinMux(const FGpioOpsIndex pin, boolean enabled, FPinPull pull)
{
	int ret = FGPIO_OPS_OK;
	u32 id = pin.ctrl_id;
	FGpioPortIndex port_num = pin.pin_id.port;
	FGpioPinIndex pin_num = pin.pin_id.pin;

	/* 对于暂不支持的引脚，返回错误码 */
	if (FGPIO_ID_0 == id)
	{
		if (FGPIO_PORT_A == port_num)
		{
			switch (pin_num)
			{
				case FGPIO_PIN_0:
					FPinSetFunc(FIOCTRL_CRU_CLK_OBV_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0); /* gpio0_porta_0 */
					FPinSetPull(FIOCTRL_CRU_CLK_OBV_PAD, pull);
					break;
				default:
					ret = FGPIO_OPS_PIN_NOT_SUPPORT;
					break;
			}
		}
		else if (FGPIO_PORT_B == port_num)
		{
			ret = FGPIO_OPS_PIN_NOT_SUPPORT;
		}
	}
	else if (FGPIO_ID_1 == id)
	{
		if (FGPIO_PORT_A == port_num)
		{
			switch (pin_num)
			{
			case FGPIO_PIN_5:
				FPinSetFunc(FIOCTRL_SPI0_CSN0_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0); /* gpio1_porta_5 */
				FPinSetPull(FIOCTRL_SPI0_CSN0_PAD, pull);
				break;
			case FGPIO_PIN_6:
				FPinSetFunc(FIOCTRL_SPI0_SCK_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0);  /* gpio1_porta_6 */
				FPinSetPull(FIOCTRL_SPI0_SCK_PAD, pull);
				break;
			case FGPIO_PIN_7:
				FPinSetFunc(FIOCTRL_SPI0_SO_PAD, enabled ? FPIN_FUNC1: FPIN_FUNC0);   /* gpio1_porta_7 */
				FPinSetPull(FIOCTRL_SPI0_SO_PAD, pull);
				break;
			default:
				ret = FGPIO_OPS_PIN_NOT_SUPPORT;
				break;
			}
		}
#if defined(FGPIO_VERSION_1) /* FT2000-4, D2000 */
		else if (FGPIO_PORT_B == port_num)
		{
			ret = FGPIO_OPS_PIN_NOT_SUPPORT;
		}
#endif
	}

	return ret;
}

#endif

/**
 * @name: FGpioOpsSetupPin
 * @msg: 设置GPIO引脚
 * @return {int} FGPIO_OPS_OK 表示操作成功
 * @param {FGpioOpsIndex} pin GPIO 引脚
 * @param {boolean} is_input TRUE: 引脚设置为输入，FALSE: 引脚设置为输出
 */
int FGpioOpsSetupPin(const FGpioOpsIndex pin, boolean is_input)
{
	FGpio *const instance = &gpio[pin.ctrl_id];
	FGpioPin *const pin_instance = FGpioOpsGetPinInstance(pin);
	int ret = FGPIO_OPS_OK;

	if (FALSE == gpio_init[pin.ctrl_id])
		return FGPIO_OPS_NOT_INITED;
	/* 去初始化引脚 */
	FGpioPinDeInitialize(pin_instance);
	/* 初始化引脚 */
	FError err = FGpioPinInitialize(instance, pin_instance, pin.pin_id);
	if (FGPIO_SUCCESS != err)
	{
		FGPIO_ERROR("init pin %d-%d failed, err: 0x%x", 
					pin.pin_id.port, pin.pin_id.pin, 
					err);
		return FGPIO_OPS_INIT_FAILED;
	}

	/* 设置引脚复用 */
#if defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
	int ret = FGpioOpsSetPinMux(pin, TRUE, FPIN_PULL_NONE);
	if (FGPIO_OPS_OK != ret)
	{
		return ret;
	}

#else
	FIOPadSetGpioMux(pin.ctrl_id, pin.pin_id.pin);
#endif

	/* 设置引脚输入输出方向 */
	if (TRUE == is_input)
	{
		FGpioSetDirection(pin_instance, FGPIO_DIR_INPUT);
	}
	else
	{
		FGpioSetDirection(pin_instance, FGPIO_DIR_OUTPUT);
	}

	FGPIO_INFO("Set GPIO-%d-%c-%d direction %s", 
			 pin.ctrl_id, 
			 (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
			 pin.pin_id.pin, 
			 is_input ? "IN" : "OUT");
	return ret;
}

/**
 * @name: FGpioOpsSetPinVal
 * @msg: 设置 GPIO 引脚输出值
 * @return {int} FGPIO_OPS_OK 表示操作成功
 * @param {FGpioOpsIndex} pin GPIO 引脚
 * @param {u8} level 引脚输出电平，0: 低电平, 1: 高电平
 */
int FGpioOpsSetPinVal(const FGpioOpsIndex pin, u8 level)
{
	FGpioPin *const pin_instance = FGpioOpsGetPinInstance(pin);

	if (FALSE == gpio_init[pin.ctrl_id])
		return FGPIO_OPS_NOT_INITED;

	if ((level != 0) && (level != 1))
		return FGPIO_OPS_INVALID_INPUT;

	if (1 == level)
	{
		FGpioSetOutputValue(pin_instance, FGPIO_PIN_HIGH);
	}
	else
	{
		FGpioSetOutputValue(pin_instance, FGPIO_PIN_LOW);
	}

	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsGetPinVal
 * @msg: 设置 GPIO 引脚输入值
 * @return {int} FGPIO_OPS_OK 表示操作成功
 * @param {FGpioOpsIndex} pin GPIO 引脚
 * @param {u8} *level 引脚输入电平，0: 低电平, 1: 高电平
 */
int FGpioOpsGetPinVal(const FGpioOpsIndex pin, u8 *level)
{
	FGpioPin *const pin_instance = FGpioOpsGetPinInstance(pin);

	FASSERT(level);
	if (FALSE == gpio_init[pin.ctrl_id])
		return FGPIO_OPS_NOT_INITED;

	*level = FGpioGetInputValue(pin_instance);
	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsSetIrqStatus
 * @msg: GPIO 中断回调函数
 * @return {*}
 * @param {void} *param 中断输入参数
 */
static void FGpioOpsSetIrqStatus(s32 vector, void *param)
{
	if (FALSE == irq_recv)
		irq_recv = TRUE;

	FGPIO_INFO("irq recv !!!");
	return;
}

/**
 * @name: FGpioOpsConnectIrq
 * @msg: 使能 GPIO 引脚中断，注册中断回调函数
 * @return {*}
 * @param {FGpioOpsIndex} pin GPIO 引脚
 * @param {IrqHandler} handler 中断回调函数
 * @param {void} *handler_param 中断回调函数输入参数
 */
int FGpioOpsConnectIrq(const FGpioOpsIndex pin, FGpioIrqType type)
{
	FGpioPin *const pin_instance = FGpioOpsGetPinInstance(pin);
	FGpio *const instance = &gpio[pin.ctrl_id];
	u32 irq_num;
	u32 irq_priority;
	FGpioPinIndex pin_index = pin.pin_id.pin;
	IrqHandler handler = NULL;
	void *handler_param = NULL;
	FGpioIrqSourceType irq_source = FGpioGetPinIrqSourceType(pin_instance);
    u32 cpu_id;
	boolean irq_one_time = FALSE;

	if (FALSE == gpio_init[pin.ctrl_id])
		return FGPIO_OPS_NOT_INITED;

	if ((FGPIO_IRQ_TYPE_LEVEL_LOW == type) || (FGPIO_IRQ_TYPE_LEVEL_HIGH == type))
		irq_one_time = TRUE;

	FGpioRegisterInterruptCB(pin_instance, FGpioOpsSetIrqStatus, pin_instance, irq_one_time); /* register intr callback */

	if (FGPIO_IRQ_BY_CONTROLLER == irq_source) /* 控制器上报中断 */
	{
		irq_num = instance->config.irq_num[0];
		irq_priority = instance->config.irq_priority;
		handler = FGpioInterruptHandler;
		handler_param = instance;
	}
	else if (FGPIO_IRQ_BY_PIN == irq_source) /* 引脚单独上报中断 */
	{
		irq_num = instance->config.irq_num[pin_index];
		irq_priority = instance->config.irq_priority;
		if (pin_instance->irq_cb)
		{
			handler = pin_instance->irq_cb;
			handler_param = pin_instance->irq_cb_params;
		}
		else
		{
			/* 没有注册引脚中断响应函数，使用默认值 */
			handler = FGpioPinInterruptHandler;
			handler_param = pin_instance;
		}
	}
	else
	{
		return FGPIO_OPS_PIN_NOT_SUPPORT;
	}


    GetCpuId(&cpu_id);
    FGPIO_INFO("cpu_id is cpu_id %d", cpu_id);
	FGPIO_INFO("register func@%p param-0x%0x as handler of interrupt %d", 
				handler, handler_param, irq_num);

    InterruptSetTargetCpus(irq_num, cpu_id);

	/* setup interrupt */
	InterruptSetPriority(irq_num, 0);

	/* register intr handler */
	InterruptInstall(irq_num, 
					handler, 
					handler_param, 
					NULL);

	InterruptUmask(irq_num);

	return FGPIO_OPS_OK;	
}

/**
 * @name: FGpioOpsSetupIrq
 * @msg: 设置 GPIO 输入和输出引脚的中断
 * @return {*}
 * @param {FGpioOpsIndex} out_pin
 * @param {FGpioOpsIndex} in_pin
 */
int FGpioOpsSetupIrq(const FGpioOpsIndex out_pin, const FGpioOpsIndex in_pin, FGpioIrqType type)
{
	if ((FALSE == gpio_init[out_pin.ctrl_id]) || (FALSE == gpio_init[in_pin.ctrl_id]))
		return FGPIO_OPS_NOT_INITED;

	int ret = FGpioOpsSetupPin(out_pin, FALSE);
	if (FGPIO_OPS_OK != ret)
		return ret;

	ret = FGpioOpsSetupPin(in_pin, TRUE);
	if (FGPIO_OPS_OK != ret)
		return ret;

	ret = FGpioOpsConnectIrq(in_pin, type);
	irq_setup = TRUE;

	return ret;
}

/**
 * @name: FGpioOpsEnableIrq
 * @msg: 设置 GPIO 引脚中断屏蔽位
 * @return {*}
 * @param {FGpioOpsIndex} pin
 * @param {boolean} enable
 */
int FGpioOpsEnableIrq(const FGpioOpsIndex pin, boolean enable)
{
	FGpioPin *const pin_instance = FGpioOpsGetPinInstance(pin);

	if (FALSE == gpio_init[pin.ctrl_id])
		return FGPIO_OPS_NOT_INITED;

	if (enable)
		FGpioSetInterruptMask(pin_instance, TRUE);
	else
		FGpioSetInterruptMask(pin_instance, FALSE);
	
	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsSetIrqType
 * @msg: 设置 GPIO 引脚的触发类型
 * @return {*}
 * @param {FGpioOpsIndex} pin
 * @param {FGpioIrqType} type
 */
int FGpioOpsSetIrqType(const FGpioOpsIndex pin, FGpioIrqType type)
{
	FGpioPin *const pin_instance = FGpioOpsGetPinInstance(pin);

	if (FALSE == gpio_init[pin.ctrl_id])
		return FGPIO_OPS_NOT_INITED;

	FGpioSetInterruptType(pin_instance, type);
	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsTriggerIrq
 * @msg: 通过输出 GPIO 引脚触发一次输入 GPIO 引脚的中断
 * @return {*}
 * @param {FGpioOpsIndex} out_pin
 * @param {FGpioOpsIndex} in_pin
 * @param {FGpioIrqType} type
 */
int FGpioOpsTriggerIrq(const FGpioOpsIndex out_pin, const FGpioOpsIndex in_pin, FGpioIrqType type)
{
	FGpioPin *const out_pin_instance = FGpioOpsGetPinInstance(out_pin);
	FGpioPin *const in_pin_instance = FGpioOpsGetPinInstance(in_pin);
	int ret = FGPIO_OPS_OK;
	int timeout = 1000;

	if (FALSE == irq_setup)
		return FGPIO_OPS_IRQ_NOT_SETUP;

	if ((FALSE == gpio_init[out_pin.ctrl_id]) || (FALSE == gpio_init[in_pin.ctrl_id]))
		return FGPIO_OPS_NOT_INITED;

	irq_recv = FALSE;

	switch (type)
	{
	case FGPIO_IRQ_TYPE_EDGE_FALLING:
		FGpioOpsSetPinVal(out_pin, 1);
		fsleep_millisec(100);
		
		FGpioOpsSetIrqType(in_pin, FGPIO_IRQ_TYPE_EDGE_FALLING);
		FGpioOpsEnableIrq(in_pin, TRUE); /* enable pin interrupt */

		FGpioOpsSetPinVal(out_pin, 0); /* 1 --> 0 create falling edge  */
		break;
	case FGPIO_IRQ_TYPE_EDGE_RISING:
		FGpioOpsSetPinVal(out_pin, 0);
		fsleep_millisec(100);
		
		FGpioOpsSetIrqType(in_pin, FGPIO_IRQ_TYPE_EDGE_RISING);
		FGpioOpsEnableIrq(in_pin, TRUE); /* enable pin interrupt */

		FGpioOpsSetPinVal(out_pin, 1); /* 1 --> 0 create rising edge  */	
		break;
	case FGPIO_IRQ_TYPE_LEVEL_LOW:
		FGpioOpsSetPinVal(out_pin, 1);
		fsleep_millisec(100);		

		FGpioOpsSetIrqType(in_pin, FGPIO_IRQ_TYPE_LEVEL_LOW);
		FGpioOpsEnableIrq(in_pin, TRUE); /* enable pin interrupt */

		FGpioOpsSetPinVal(out_pin, 0); /* in low-level */
		break;
	case FGPIO_IRQ_TYPE_LEVEL_HIGH:
		FGpioOpsSetPinVal(out_pin, 0);
		fsleep_millisec(100);
		
		FGpioOpsSetIrqType(in_pin, FGPIO_IRQ_TYPE_LEVEL_HIGH);
		FGpioOpsEnableIrq(in_pin, TRUE); /* enable pin interrupt */

		FGpioOpsSetPinVal(out_pin, 1); /* in high-level  */
		break;
	default:
		break;
	}

	/* wait for irq assert */
	do
	{
		fsleep_microsec(1);
	} while ((timeout-- > 0) && (FALSE == irq_recv));

	if (timeout <= 0)
	{
		FGPIO_ERROR("wait interrupt timeout !!!");
		FGpioOpsDebug(out_pin.ctrl_id);
		ret = FGPIO_OPS_TIMEOUT;
	}

	FGpioOpsEnableIrq(in_pin, FALSE); /* disable pin interrupt */
	return ret;
}

/**
 * @name: FGpioOpsInit
 * @msg: 初始化 GPIO 控制器
 * @return {*}
 * @param {u32} id GPIO 控制器 ID
 */
int FGpioOpsInit(const u32 id)
{
	if (id >= FGPIO_NUM)
	{
		return FGPIO_OPS_INVALID_INPUT;
	}

	if (TRUE == gpio_init[id])
	{
		FGPIO_WARN("GPIO ctrl %d already inited !!!", id);
	}

	FGpio *const instance = &gpio[id];
	FGpioConfig input_cfg = *FGpioLookupConfig(id);
	FError err = FGPIO_SUCCESS;
	FGpioDeInitialize(instance);
	memset(instance, 0, sizeof(*instance));

	err = FGpioCfgInitialize(instance, &input_cfg);
	if (FGPIO_SUCCESS != err)
	{
		return FGPIO_OPS_INIT_FAILED;
	}

	gpio_init[id] = TRUE;
	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsDeinit
 * @msg: 去初始化 GPIO 控制器
 * @return {*}
 * @param {u32} id GPIO 控制器 ID
 */
int FGpioOpsDeinit(const u32 id)
{
	if (id >= FGPIO_NUM)
	{
		return FGPIO_OPS_INVALID_INPUT;
	}

	FGpioDeInitialize(&gpio[id]);
	gpio_init[id] = FALSE;
	return FGPIO_OPS_OK;
}

/**
 * @name: FGpioOpsErrorCode
 * @msg: 打印 GPIO 驱动错误码信息
 * @return {*}
 */
int FGpioOpsErrorCode(void)
{
    printf("- [0x%lx] FGPIO_SUCCESS : success\r\n", FGPIO_SUCCESS);
	printf("- [0x%lx] FGPIO_ERR_INVALID_PARA : invalid input parameters\r\n", FGPIO_ERR_INVALID_PARA);
	printf("- [0x%lx] FGPIO_ERR_INVALID_STATE : invalid state\r\n", FGPIO_ERR_INVALID_STATE);
	return FGPIO_OPS_OK;
}

int FGpioOpsDebug(const u32 id)
{
	if (id >= FGPIO_NUM)
	{
		return FGPIO_OPS_INVALID_INPUT;
	}

	if (FALSE == gpio_init[id])
	{
		FGPIO_ERROR("GPIO ctrl %d not init !!!", id);
		return FGPIO_OPS_NOT_INITED;
	}

	FGpioDumpRegisters(gpio[id].config.base_addr);
	return FGPIO_OPS_OK;
}