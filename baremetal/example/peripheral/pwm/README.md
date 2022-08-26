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
# PWM 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了baremetal环境中的PWM功能使用。

- 使用 PWM7控制器的channel0和channel1（也就是PWM14_OUT和PWM15_OUT）输出波形，验证模块链路正常；
- 此例程已在E2000D开发板上完成测试, 在C板上，J152的18脚对应PWM14_OUT，20脚对应PWM15_OUT；

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板(E2000D)
- [Phytium Standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)
- [驱动使用说明](../../../../doc/reference/driver/fpwm.md)
- 示波器

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- E2000D

对应的配置项是，

- CONFIG_TARGET_E2000D

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要，

- 使能PWM `CONFIG_USE_PWM`， 然后选择FPWM驱动 `CONFIG_USE_FPWM`

- 使能GIC `CONFIG_USE_GIC`， 然后使能GICV3 `CONFIG_ENABLE_GICV3`

- 使能Letter Shell `CONFIG_USE_LETTER_SHELL`, 然后选择UART驱动 `CONFIG_LS_PL011_UART`

对应的配置项是，

- Use FPWM
- Use Generic Interrupt Controller v3
- Use Letter Shell

本例子已经提供好具体的编译指令，以下进行介绍:
- make 将目录下的工程进行编译
- make clean  将目录下的工程进行清理
- make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
- make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
- make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
- make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
- make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
- make menuconfig   配置目录下的参数变量
- make backup_kconfig 将目录下的sdkconfig 备份到./configs下

具体使用方法为：
 - 在当前目录下
 - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
配置成e2000d，对于其它平台，使用对应的默认配置
```
$ make load_e2000d_aarch32 
$ make menuconfig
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

- 依次执行2.4.1-2.4.3命令，可以完成pwm默认配置和波形输出；
- 2.4.4用于使能中断；
- 2.4.5-2.4.7命令用于使能pwm和单独设置占空比；
- 2.4.8命令用于一键化测试

### 2.4.1 查看pwm命令

- 输入以下命令
```
$ pwm
```

### 2.4.2 初始化指定pwm控制器

```
$ pwm probe 7
```

### 2.4.3 配置指定pwm控制器的参数

```
$ pwm config
```
配置的默认值详见例程代码，配置完成后，波形开始输出，使用示波器测量PWM15_OUT和PWM15_OUT的波形即可；
默认周期是100ms,占空比分别为20%和80%；

### 2.4.4 中断使能

```
$ pwm intr-init
```
pwm的中断包含计数和fifo_empty两种
从使用的角度来说，计数中断的作用不大；
当duty值的来源配置为fifo时，fifo_empty的中断能够起到一定的提示作用；

### 2.4.5 pwm波形输出打开

```
$ pwm start
```
默认是channel 0
### 2.4.6 pwm波形输出关闭

```
$ pwm stop
```
默认是channel 0
### 2.4.7 设置pwm占空比

```
$ pwm pulse 0 5000
```
设置pwm的占空比，注意本例程中设置的channel的默认周期为10000，占空比设置的值需小于10000

### 2.4.8 一键化测试

```
$ pwm auto 7
```
使用pwm模块7开始一键化测试，默认使能db死区，输入源为channel0，默认周期为10000，占空比初值为2000且周期性变化


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- DB_ENABLE表示是否使能死区测试，TRUE为使能，FALSE为不使能

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.18  合入pwm
v0.2.1   适配e2000