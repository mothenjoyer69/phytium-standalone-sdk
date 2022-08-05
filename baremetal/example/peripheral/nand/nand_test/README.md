<!--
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
 * FilePath: README.md
 * Date: 2022-06-09 13:29:21
 * LastEditTime: 2022-06-09 13:29:21
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
-->

# Nand 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了baremetal环境中的nand功能使用。

- 支持nand flash 的toggle 模式进行 读/写/擦/坏块管理功能
- 暂未在E2000开发板上完成测试；

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板(E2000)
- [Phytium Standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)
- [驱动使用说明](../../../../../doc/reference/driver/fnand.md)
### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- E2000

对应的配置项是，

- CONFIG_TARGET_E2000D

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要，

- 使能NAND `CONFIG_ENABLE_FNAND`， 然后选择FNAND驱动 `CONFIG_ENABLE_FNAND`

- 使能GIC `CONFIG_USE_GIC`， 然后使能GICV3 `CONFIG_ENABLE_GICV3`

- 使能Letter Shell `CONFIG_USE_LETTER_SHELL`, 然后选择UART驱动 `CONFIG_LS_PL011_UART`

对应的配置项是，

- Use FNAND
- Use Generic Interrupt Controller v3
- Use Letter Shell

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的q工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make build_all    编译目录下的项目工程
    8.  make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
>配置成e2000q，对于其它平台，使用对应的默认配置
```
$ make load_e2000q_aarch32 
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

### 2.4.1 查看nand命令

- 输入以下命令
```
$ fnand
```
![](./figs/fnand.png)


### 2.4.2 初始化fnand控制器并且获取

```
$ fnand init
```

![](./figs/fnand_init.png)


- 操作其他命令之前，先输入此命令进行初始化
- 用户设置ecc 纠错能力的时候，需要注意hw_ecc_length的值，此参数是硬件纠错算法存储于oob 中的参数，存储的位置位于oob靠后的位置。也就是说如果oob 的长度为64 byte ，hw_ecc_length 的长度为52 ，则用户可用的oob 空间为 0 ~ 11 字节处，长度为12 。

### 2.4.3 进行一组完整nand flash 操作

-  包括坏块处理，读/写/擦的操作 ，当遇到坏块时将会跳过坏块进行测试
 
```
$ fnand skip
```

![](./figs/fnand_skip1.png)
![](./figs/fnand_skip2.png)

### 2.4.4 擦除特定块

```
$ fnand erase n
```
- n 为块号

![](./figs/fnand_erase.png)

### 2.4.5 页oob读操作

```
$ fnand r_oob <page>
```
- page 为页号
- 默认读取出spare space 中 64 个字节数据

![](./figs/fnand_r_oob.png)


### 2.4.6 页oob写操作

```
$ fnand w_oob <page>
```

- page 为页号
- 默认写入page spare space 的内容为 "abc"

![](./figs/fnand_w_oob.png)

### 2.4.7 使用硬件ecc页写操作

```
$ fnand w_hw_ecc <page>
```

![](./figs/fnand_w_hw_ecc.png)

- page 为页号
- 默认写入page 的内容为 "TEST COED IS WRITE IN THIS SPACE"
- 默认写入page spare space 的内容为 "TEST OOB COED IS WRITE IN THIS SPACE"

### 2.4.8 使用硬件ecc页读操作

```
$ fnand r_hw_ecc <page>
```
- page 为页号
- 默认page读取512字节数据
- 默认page中spare space 读取1024字节数据（如果spare space 长度小于1024 则采用实际最大长度）

![](./figs/fnand_r_hw_ecc.png)

### 2.4.9 坏块管理操作

```
$ fnand bbm 
```

![](./figs/fnand_bbm.png)

### 2.4.10 测试纠错功能

```
$ fnand ecc_check 
```

![](./figs/fnand_ecc_check.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

1. 目前E2000 测试的平台为 TESTC 板，验证芯片为E2000D/S

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

1. 2022-07-29 合入example 例程
