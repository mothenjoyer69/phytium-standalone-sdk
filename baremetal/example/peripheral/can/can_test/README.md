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

# CAN 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了baremetal环境中的CAN功能使用。

- 使用CAN0、CAN1与CAN盒收发数据，验证模块链路正常
- 此例程已在FT2000-4/D2000/E2000开发板上完成测试
- FT2000-4/D2000有3个can控制器，支持can2.0协议
- E2000有2个can控制器，支持canfd协议

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板（FT2000-4/D2000/E2000）
- CAN盒

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000-4/D2000/E2000平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000-4/D2000/E2000开发板
- 以FT2000/4开发板为例，将J3的CAN0和CAN1信号线接入外部CAN盒(开发板上只引出了CAN0和CAN1,CAN2暂时无法测试)

![can_board](./fig/can_board.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- CAN组件，依赖CONFIG_USE_FCAN
- CANFD选择，依赖CONFIG_FCAN_USE_CANFD，E2000支持
- GIC组件，依赖CONFIG_ENABLE_GICV3

对应的配置项是，

- Use FCAN
- Use FIOMUX
- Use CanFD
- Use Generic Interrupt Controller v3

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    9. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    10. make menuconfig   配置目录下的参数变量
    11. make build_all    编译目录下的项目工程
    12. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
>配置成FT2004，对于其它平台，使用对于的默认配置，如D2000 `make load_d2000_aarch32`
```
$ make load_ft2004_aarch32 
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


### 2.4.1 查看can命令

- 输入以下命令
```
$ can
```

![cmd](./fig/can_cmd.png)


### 2.4.2 初始化指定的can控制器
默认是初始化can0，波特率为1000kbps，配置为正常模式
```
$ can probe
```

![probe](./fig/can_probe.png)

### 2.4.3 发送报文

```
$ can send 0 2 0
```

can盒接收到的报文，最后一个参数为0时发送标准帧，为1时发送扩展帧
![can_send_bus](./fig/can_send_bus.png)

### 2.4.4 接收报文

```
$ can recv 0 2
```
can盒发送的报文
![can_recv_bus](./fig/can_recv_bus.png)

开发板收到的报文

![can_recv](./fig/can_recv.png)

### 2.4.5 中断使能

```
$ can intrinit
```
使能can中断，在can的send和recv过程中，会触发中断处理函数

![can_intrinit](./fig/can_intrinit.png)

### 2.4.6 自动测试
将can0和can1的H和L分别短接
```
$ can auto
```
初始化can0和can1，使能can接收中断，can0和can1分别进行收发

![can_auto](./fig/can_auto.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- 如要在E2000下测试canfd的收发，需要将menuconfig中的CONFIG_FCAN_USE_CANFD组件选定;
- 对于can的ts1,ts2等参数的配置，例程中提供了两种方式；一种是根据设定的波特率和采样点自动计算，需要将AUTO_CALCULATE_BAUDRATE_TIMING置为1；另一种是用户指定各参数进行设置，需要将AUTO_CALCULATE_BAUDRATE_TIMING置为0；

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.0.1  合入can
v0.0.2  重构can
v0.0.3  支持e2000的canfd