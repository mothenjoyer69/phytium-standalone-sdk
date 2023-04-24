<!--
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
 * FilePath: README.md
 * Date: 2022-04-12 11:24:36
 * LastEditTime: 2022-04-12 11:24:36
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# Interrupt

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作`</font><br />`

本例程基于GIC中断控制器，验证了中断接口中的以下的特性：

1. 基于通用时钟测试私有外设中断(PPI)
2. 利用软件产生中断(SGI)与从核测试中断抢占与核间中断
3. 利用串口中断测试共享外设中断（SPI）中的亲和路由的特性

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程`</font><br />`

本例程在FT2000/4或D2000 、E2000D 、E2000Q 上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

本例程需要以下硬件：

- FT2000/4或D2000、E2000D、E2000Q 开发板
- 使用串口1 作为调试串口

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

- 本例子已经提供好具体的编译指令，具体功能如下：

  1. make config_project_d2000_aarch64 将预设64bit D2000 下的配置加载至主核与从核的工程中
  2. make config_project_d2000_aarch32 将预设32bit D2000 下的配置加载至主核与从核的工程中
  3. make config_project_ft2004_aarch64 将预设64bit FT2004 下的配置加载至主核与从核的工程中
  4. make config_project_ft2004_aarch32 将预设32bit FT2004 下的配置加载至主核与从核的工程中
  5. make config_project_e2000d_aarch64 将预设64bit E2000D 下的配置加载至主核与从核的工程中
  6. make config_project_e2000d_aarch32 将预设32bit E2000D 下的配置加载至主核与从核的工程中
  7. make config_project_e2000q_aarch64 将预设64bit E2000D 下的配置加载至主核与从核的工程中
  8. make config_project_e2000q_aarch32 将预设32bit E2000D 下的配置加载至主核与从核的工程中
  9. make build_all_core 根据预设的参数，生成的ELF 执行文件拷贝至对应的TFTP目录下，TFTP目录的修改方式为：example/peripheral/gic/fgic_test/makefile 与 baremetal/example/peripheral/gic/fgic_test/slave_core 中的USR_BOOT_DIR 变量
  10. make menuconfig_master 配置主核中的相关参数
  11. make menuconfig_slave 配置从核中的相关参数
- 具体使用方法为：

  - 请在baremetal/example/peripheral/gic/fgic_test路径下
  - 执行以上指令

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令`</font><br />`

使用例程的一般过程为

  加载目标平台和例程需要的配置，如需要编译d2000 aarch64 的代码

```
make config_project_d2000_aarch64
```

- 编译目标代码、将编译出的镜像放置到tftp目录下

```
make build_all_core
```

- 利用串口终端工具,烧录镜像

```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50;setenv gatewayip 192.168.4.1
tftpboot f0000000 fgic_master_test.elf
tftpboot 0xf1000000 fgic_slave_test.elf
bootelf -p f0000000

```

- 项目相关配置参数有以下这些
- CONFIG_SPIN_MEM（Spin-lock shared memory） : 多核打印时自选锁检查的地址
- CONFIG_SHARE_BUFFER_BASE（Destination CPU communication mask） : 主核与从核共享内存地址
- CONFIG_SLAVE_ELF_ADDRESS（Wake up the function address from the core）: 从核ELF 执行问价加载地址
- CONFIG_SLAVE_CORE_ID（Slave target core） : 从核ID
- CONFIG_MASTER_CORE_ID（Master target core）: 主核ID
- CONFIG_FGIC_SPI_UART_INSTANCE_ADDRESS（Share buffer address uart address）:串口寄存器基地址
- CONFIG_USER_INIT_INTERRUPT（Use initialize interrupt）:是否使用中断初始化默认配置

API 具体内容参考

doc/reference/cpu/finterrupt.md
doc/reference/driver/fgic.md

### 2.4 输出与实验现象

> `<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

#### 2.4.1 初始化实例

```
fgic init
```

![init](./figs/测试初始化.png)

#### 2.4.2 ppi 测试

- 基于通用定时器中断，用户输入优先级与中断触发频率，测试PPI中断

```
fgic ppi start 0 2000 /* 中断优先级的值为0 ，频率为2000Hz */
```

![ppi](./figs/ppi_2000_0_test.png)

#### 2.4.3 spi 测试

- 基于串口驱动测试SPI 中断亲和度路由功能

```
fgic spi start 0
```

![spi](./figs/spi_test_0.png)

#### 2.4.4 sgi 测试

- 基于sgi 中断测试，中断抢占与核间中断

```
fgic sgi start
```

![sgi](./figs/sgi_test_o.png)

#### 2.4.5 优先级取值范围

- 查看中断优先级值的有效范围

```
fgic pri
```

![priority value](./figs/优先级取值范围.png)

#### 2.4.5 优先级掩码取值范围

- 查看中断优先级掩码的有效范围

```
fgic pri_mask
```

![priority mask](./figs/优先级掩码.png)

#### 2.4.6 组优先级取值范围

- 查看中断组优先级的有效范围

```
fgic pri_group
```

![group priority](./figs/中断组优先级取值范围.png)

## 3. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案`</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`

v0.1.0 2022/04/15 首次合入
v0.1.1 2022/08/03 根据interrupt 修改 ，更改此例程
