<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-12-06 10:35:31
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# SDMMC 存储卡读写测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

FSDMMC控制器提供了SD卡总线通信能力，通过三种数据格式：命令包，响应包，数据包，可以访问SDMMC卡，控制器实现功能一方面是提供上层管理控制读写 SD 卡设备内部寄存器，获取设备信息；另一方面是管理 SD 卡设备与系统外部 MEMORY 的数据交互任务；同时将处理过程生成的正常异常中断传送到系统通用中断单元，供应用层读取

SDMMC相关的协议实现较为复杂，本例程通过移植ESP32的SDMMC协议组件，实现了SD卡的初始化和读写功能，支持以20MHz的速度，一次读写多块SD卡数据

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000/4和D2000平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000/4或D2000开发板
- 一张SDHC/SDXC存储卡

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- SDMMC组件，依赖 USE_SDMMC_CMD
- FSDMMC驱动, 依赖 SDMMC_CMD_FSDMMC_IRQ (中断方式读写) 或 SDMMC_CMD_FSDMMC_POLL (轮询方式读写)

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

- 选择目标平台和例程需要的配置
```
make load_ft2004_aarch32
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

### 2.4.1 检测SD卡在位，完成SD卡初始化

- 插入SD存储卡，输入以下命令
```
$ fsdmmc probe
```

![probe](./fig/probe.png)


### 2.4.2 单个block的SD卡读写

- 向SD卡的第二个block写入任意字符串
```
$ fsdmmc write 1 1 "write anything to block 1 of sd card"
```
- 读取SD的第二个block
```
$ fsdmmc read 1 1
```

![read_write_1](./fig/read_write_1.png)

### 2.4.3 多个block的SD卡读写

- 向SD卡的第二、三、四个block分别写入字符串，用一条命令（CMD25 MMC_WRITE_BLOCK_MULTIPLE）完成
```
$ fsdmmc write 1 3 "block1: string for blk1" "block2: string for blk2" "block3: string for blk3"
```

- 读取第二、三、四个block的内容，用一条命令（CMD18 MMC_READ_BLOCK_MULTIPLE）完成
```
$ fsdmmc read 1 3
```

![read_write_n](./fig/read_write_n_1.png)
![read_write_n](./fig/read_write_n_2.png)

### 2.4.4 响应SD卡拔出事件

- 在中断模式下，probe sd卡后拔插一次

![remove_evt](./fig/remove_evt.png)
## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: 本例程是否支持热插拔
A: 因为热插拔实现需要考虑较多细节，本例程不支持热插拔，初始化后一系列操作都假定卡一直在位

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.14 首次合入


