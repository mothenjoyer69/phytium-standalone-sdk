<!--
 * @Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * @FilePath: README.md
 * @Date: 2022-05-05 15:20:23
 * @LastEditTime: 2022-05-18 13:53:52
 * @Description:  This file is for 
 * 
 * @Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
-->
# ADC 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了baremetal环境中的ADC功能使用。

- 使用ADC0采集数据，验证模块链路正常。
- 暂未在E2000开发板上完成测试

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板(E2000)
- [Phytium Standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- E2000

对应的配置项是，

- CONFIG_TARGET_E2000Q

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要，

- 使能ADC `CONFIG_USE_ADC`， 然后选择FADC驱动 `CONFIG_USE_FADC`

- 使能GIC `CONFIG_USE_GIC`， 然后使能GICV3 `CONFIG_ENABLE_GICV3`

- 使能Letter Shell `CONFIG_USE_LETTER_SHELL`, 然后选择UART驱动 `CONFIG_LS_PL011_UART`

对应的配置项是，

- Use FADC
- Use Generic Interrupt Controller v3
- Use Letter Shell

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make menuconfig   配置目录下的参数变量
    9. make build_all    编译目录下的项目工程
    10. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
>配置成e2000q，对于其它平台，使用对应的默认配置
```
$ make load_e2000q_aarch32 
```

- 在host侧完成构建
```
$ make boot
```

- host侧设置重启host侧tftp服务器
```
sudo service tftpd-hpa restart
```

- 开发板侧使用bootelf命令跳转
```
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

依次执行2.4.1-2.4.6命令，可以完成通道转换结果的读取；
2.4.7用于使能某个特定通道；
### 2.4.1 查看adc命令

- 输入以下命令
```
$ adc
```

### 2.4.2 初始化指定adc控制器

```
$ adc probe
```
默认是初始化adc0

### 2.4.3 配置指定adc控制器的参数和具体通道的阈值

```
$ adc config
```
配置的默认值详见例程代码

### 2.4.4 中断使能

```
$ adc intr-init
```
使能adc中断，后续会根据转换完成中断来实现adc读取；
本例程是将adc的所有中断全部使能；

### 2.4.5 adc转换开始

```
$ adc start
```

### 2.4.6 读取adc通道的转换结果

```
$ adc read 0
```
每个adc控制器有8个通道，读取之前需确认其通道已使能，且转换完成中断已使能

### 2.4.7 使能adc通道，配置高低阈值

```
$ adc chan-enable 2 800 10
```
使能通道2，并设置其高低阈值分别为800和10；
注意在使能通道后，需依次调用adc stop和adc start重启adc转换，使通道使能生效；

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.18  合入adc