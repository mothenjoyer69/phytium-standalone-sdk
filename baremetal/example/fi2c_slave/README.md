<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-10-28 18:44:24
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# I2C Master-Slave 通信测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了I2C主从（Master-Slave）通信，主机侧是ESP32开发板的I2C0，负责发起I2C数据读写，从机侧是FT2000/4开发板的I2C1，负责响应I2C数据读写，从机侧实现了一个虚拟的EEPROM缓冲区，模拟主机侧写入和读取数据的过程。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本example在FT2000/4上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，

### 2.1 硬件配置方法

#### 2.1.2 硬件需求
本example需要一下硬件
- ESP32开发板，作为I2C主机
- FT2000/4开发板, 作为I2C从机
- USB线, 用于连接ESP32开发板，下载程序
- 杜邦线若干，用于连接ESP32和FT2000/4

#### 2.1.2 硬件连接

按照如图所示的引脚，完成硬件连接ESP32和FT2000/4对应引脚的连接，
|                           | SDA         | SCL    |
| ------------------------- | ------      | ------ |
| ESP32/ESP32-S2 I2C Master | I2C0 GPIO18 | I2C0 GPIO19 |
| FT2000/4 I2C Slave        | I2C1 SDA    | I2C1 SCL    |

![输入图片说明](https://images.gitee.com/uploads/images/2021/1026/172354_e0c0402b_8736513.png "屏幕截图.png")

#### 2.2.2 ESP32 i2c_tool

- I2C Tools是ESP32 IDF提供的官方例程，通过ESP32命令，提供了I2C主机协议支持，包括I2C从机发现（`i2cdetect`）、I2C主机向从机读和写（`i2cset`, `i2cget`）

![输入图片说明](https://images.gitee.com/uploads/images/2021/1026/172808_bb49aef3_8736513.png "屏幕截图.png")

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 使能I2C `CONFIG_USE_I2C`， 然后选择FI2C驱动 `CONFIG_USE_FI2C`

![选择I2C驱动](https://images.gitee.com/uploads/images/2021/1028/092139_e5fd5fff_8736513.png "屏幕截图.png")

- 使能IOMUX `CONFIG_USE_IOMUX`, 然后选择FIOMUX驱动 `CONFIG_ENABLE_FIOMUX`

- 使能Letter Shell `CONFIG_USE_LETTER_SHELL`

![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/092627_eb1f89ad_8736513.png "屏幕截图.png")

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 切换到目标平台，`make config_ft2004_aarch32`

- 按照2.2 选择配置，`make menuconfig`

- 完成编译构建，将编译出来的镜像复制到Tftp目录下，`make`

- 在FT2000/4侧的u-boot命令行输入以下命令，下载镜像
```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 开发板加载镜像启动后，可以通过ESP32的`i2c_tool`进行下列实验，

#### 主机搜索发现从机

- i2c从机的地址被设置为0x28

![输入图片说明](https://images.gitee.com/uploads/images/2021/1026/173304_a1489584_8736513.png "屏幕截图.png")

#### 主机向从机写

- 通过i2c_tool写入10个字节
```
i2cset -c 0x28 -r 0x00 0x00
i2cset -c 0x28 -r 0x01 0x11
i2cset -c 0x28 -r 0x02 0x22
i2cset -c 0x28 -r 0x03 0x33
i2cset -c 0x28 -r 0x04 0x44
i2cset -c 0x28 -r 0x05 0x55
i2cset -c 0x28 -r 0x06 0x66
i2cset -c 0x28 -r 0x07 0x77
i2cset -c 0x28 -r 0x08 0x88
i2cset -c 0x28 -r 0x09 0x99
```

- 在从机侧观察写入的值
![输入图片说明](https://images.gitee.com/uploads/images/2021/1026/173505_5eafd45d_8736513.png "屏幕截图.png")


#### 主机读从机的值

- 通过i2c_tool写入10个字节
```
i2cget -c 0x28 -r 0x05 -l 1
i2cget -c 0x28 -r 0x09 -l 1
```
![输入图片说明](https://images.gitee.com/uploads/images/2021/1026/173753_ea56e976_8736513.png "屏幕截图.png")

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: I2C从机发送数据时，在中断内调用打印log导致发送数据失败
A: I2C的标准速率为400Kb/s，在中断中使用打印（假设串口波特率为115200）会阻塞I2C传输，导致I2C协议不正常

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-10-28 ：v0.1.8 添加example


