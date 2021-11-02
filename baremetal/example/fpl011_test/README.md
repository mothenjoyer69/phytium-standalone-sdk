<!--
 * @Author: your name
 * @Date: 2021-09-06 08:43:35
 * @LastEditTime: 2021-10-27 14:37:32
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\baremetal\example\libmetal_test\README.md
-->


<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-09-03 14:19:17
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# uart 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

1. 基于 串口驱动

2. 基于loopback模式对 串口0 驱动的轮询与中断接收发送模式进行测试


## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

1. 准备一块ft2000/4 或者d2000 开发板
2. 将串口连接好电脑，波特率设为 115200-8-1-N

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />
- 本例子已经提供好具体的编译指令，以下进行介绍：

    1. make clean               清理已经编译好的工程
    2. make                     编译例程代码
    3. make boot                将编译好的测试bin和elf 文件，拷贝至$(USR_BOOT_DIR) 变量的路径下
    4. make config_d2000_aarch64_default 将预设64bit d2000 下的配置加载至工程例子中
    5. make config_d2000_aarch32_default 将预设32bit d2000 下的配置加载至工程例子中
    6. make config_ft2004_aarch64_default 将预设64bit ft2004 下的配置加载至工程例子中
    7. make config_ft2004_aarch32_default 将预设32bit ft2004 下的配置加载至工程例子中
    

- 具体使用方法为：
    - 在baremetal/example/uart_test/ 下
    - make + 以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

#### 工程下makefile 介绍

```

# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= . 
export USR_INC_DIR  ?= . 

# 用户定义的编译目标文件上传路径 
USR_BOOT_DIR		?= /mnt/d/tftboot/

# 设置启动镜像名
BOOT_IMG_NAME      ?= baremetal

# 指定编译freertos项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk


.PHONY: boot config_d2000_aarch64_default config_d2000_aarch32_default config_ft2004_aarch32_default config_ft2004_aarch64_default

load_d2000_aarch64_default:
	@cp $(PROJECT_DIR)/default_config/d2000_aarch64_sdkconfig \
	./$(KCONFIG_CONFIG) -f

load_d2000_aarch32_default:
	@cp $(PROJECT_DIR)/default_config/d2000_aarch32_sdkconfig \
	./$(KCONFIG_CONFIG) -f

load_ft2004_aarch64_default:
	@cp $(PROJECT_DIR)/default_config/ft2004_aarch64_sdkconfig \
	./$(KCONFIG_CONFIG) -f

load_ft2004_aarch32_default:
	@cp $(PROJECT_DIR)/default_config/ft2004_aarch32_sdkconfig \
	./$(KCONFIG_CONFIG) -f

 
# 完成编译
boot:
	make -j
	@cp ./$(CONFIG_TARGET_NAME).elf $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).elf
	@cp ./$(CONFIG_TARGET_NAME).bin $(USR_BOOT_DIR)/$(BOOT_IMG_NAME).bin

config_d2000_aarch64_default: load_d2000_aarch64_default genconfig clean
config_d2000_aarch32_default: load_d2000_aarch32_default genconfig clean
config_ft2004_aarch64_default: load_ft2004_aarch64_default genconfig clean
config_ft2004_aarch32_default: load_ft2004_aarch32_default genconfig clean

```

其中 USR_BOOT_DIR 变量，用户可以自定义结果文件输出的位置
其中 BOOT_IMG_NAME 变量，用户可以自定义结果文件自己的命名


#### 工程自定义配置
![](./figs/裸机测试配置.png)


### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输入，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 编译操作步骤

1. 在开发环境下搭建好tftp 环境
2. 切换至工程所在目录
3. 根据需求，使用 'make config_xxxx_aarchxx_default' 切换至目标芯片与工作模式
4. 使用make clean 命令清空当前工程
5. 执行make boot 对所有工程进行编译，并且输出目标文件


#### 开发板载入步骤
```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载代码 */
```

- 运行结果如下：

![](./figs/实验结果图.png)

- Select UART driver to be initialized 可以选择那个串口驱动进行实例，并且用它进行实验
- Uart baudrate select 填入串口驱动的目标波特率
- Number of data bits  位域长度
- Select UART parity to be initialized 校验方式选择
- Number of stop bits  停止域的位数



## 3. 如何解决问题 (Q&A)

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. api 指南
[pl011](../../../doc/reference/driver/fpl011.md)

## 5. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-10-16 : v0.1.1 增加中断与轮询两种实现