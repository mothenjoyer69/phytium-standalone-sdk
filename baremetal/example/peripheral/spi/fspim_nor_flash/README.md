<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-11-09 10:14:53
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# SPI Master Nor-Flash 读写操作

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程实现了通过SPI主设备驱动和SFUD SPI通用协议框架，实现了Nor Flash的读写功能
- 本例程在FT2000/4开发板上完成测试，开发板需要带有SPI Flash插槽
- 例程中使用的Nor Flash介质型号是GD25B257D，容量为32MB

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在FT2000/4上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

#### 2.1.2 硬件需求

- FT2000/4或者D2000开发板
- GD25B257D或其它16脚封装的Nor-Flash芯片

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

#### 2.2.1 选择目标平台

- 选择FT2000/4 64位平台
```
make config_ft2004_aarch64
```

[目标平台的SPI Flash](./fig/board.png)

#### 2.2.2 选择特定配置

使能以下配置

- CONFIG_USE_SPI，使能SPI驱动组件
- CONFIG_USE_FSPIM，选择FSPIM驱动
- CONFIG_USE_IOMUX，使能IO复用驱动组件
- CONFIG_ENABLE_FIOMUX，选择FIOMUX驱动
- CONFIG_USE_GPIO，使能GPIO驱动组件
- CONFIG_ENABLE_F_GPIO，选择FGPIO驱动
- CONFIG_USE_SFUD，选择SFUD协议框架
- CONFIG_SFUD_CTRL_F_SPIM，关联SFUD框架和FSPIM驱动

从以下三个配置中选择一个作为SFUD的运行模式

- CONFIG_SFUD_TRANS_MODE_POLL_BYTE, SFUD框架运行在轮询模式，按字节传输
- CONFIG_SFUD_TRANS_MODE_POLL_FIFO, SFUD框架运行在轮询模式，使用FIFO
- CONFIG_SFUD_TRANS_MODE_INTRRUPT, SFUD框架运行在中断模式，使用FIFO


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

- 完成平台选择和配置后，输入以下命令完成构建烧录，观察串口返回
```
make load_ft2004_aarch32
make boot flash monitor
```

![启动过程](./fig/boot_flash.png)

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.5 Probe

- 检测Nor-flash芯片
```
$ sf probe
```

![检测芯片](./fig/probe.png)

### 2.5 Write and Read

- 从0x25位置写一列字符串，然后读取
```
$ sf write 0x25 "write whatever u like to 0x25"
$ sf read 0x25 20
```

![读写](./fig/write_and_read.png)


### 2.5 Erase & Write & Read Bench

- 对整个nor flash进行一轮擦除和写读操作，并计算操作的耗时
- 使能配置 CONFIG_USE_SYS_TICK

```
$ sf bench yes
```

![IO测试](./fig/boot_flash.png)

- 芯片手册给出的数据是
```
- Chip Erase time: 70s typical (single die)
- Page Program time: 0.4ms typical (32M = 26s)
```

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.11 2021-11-9 首次合入例程


