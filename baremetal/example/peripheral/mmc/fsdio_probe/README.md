<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-12-03 16:03:30
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# SDIO 存储卡检测测试 

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

FSDIO控制器可以访问安全数字输入输出卡 (SDIO)、MMC 卡和 CE-ATA 设备，本例程利用FSDIO控制器，实现SD卡的检测，完成SD卡初始化，打通控制器和SD卡的数据和命令链路。

由于真实的SD卡数据交互依赖一系列协议，本例程仅实现了SD卡的检测和初始化，更多协议内容请参考sdmmc组件相关的例程

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程用于E2000平台，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- E2000开发板
- 一张SDHC/SDXC存储卡

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

选择E2000平台(32位/64位)，设置默认配置

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- FSDIO驱动，依赖 USE_SDMMC 和 ENABLE_FSDIO
### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 选择目标平台
```
make config_e2000_aarch32
```

- 选择例程需要的配置
```
make menuconfig
```

- 进行编译
```
make
```

- 将编译出的镜像放置到tftp目录下
```
make boot
```

- 烧录镜像并进入开发板shell界面
```
make flash monitor
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

> 由于缺少硬件，暂时没有完成测试

- 检查sd卡，完成初始化
```
fsdio probe
```

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.14 首次合入