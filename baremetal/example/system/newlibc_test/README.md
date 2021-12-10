<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-10-19 14:10:07
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# Newlib

## 1. 例程介绍

> <font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

Newlib 是一个面向嵌入式系统的 C 运行库。最初是由 Cygnus Solutions 收集组装的一个源代码集合，取名为 newlib，现在由 Red Hat 维护，本 SDK 中使用的是 4.1.0 版本，newlib 可移植性强，具有可重入特性、功能完备等特点，已广泛应用于各种嵌入式系统中，相比于 Glibc，newlib 对嵌入式应用的支持更好

## 2. 如何使用例程

> <font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

在 Library Configuration 中选择 Use New Lib

### 2.1 硬件配置方法

> <font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些 IO 口相关等（建议附录开发板照片，展示哪些 IO 口被引出）</font><br />

- FT2000/4
- D2000

### 2.2 SDK 配置方法

> <font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 依赖本 SDK 提供的交叉编译链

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

> <font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- host 侧设置重启 host 侧 tftp 服务器

```
sudo service tftpd-hpa restart
```

- 开发板侧使用 bootelf 命令跳转

```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50
setenv gatewayip 192.168.4.1
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

> <font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 通过 u-boot 启动，完成浮点打印

```
# bootelf -p 0x90100000
## Starting application at 0x80100000 ...
hello baremetal phytium 3.141500

```

## 3. 如何解决问题

> <font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

> <font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- v0.1.6，2021/10/19 首次合入
