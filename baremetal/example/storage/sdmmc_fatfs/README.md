<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-12-06 10:08:39
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# SDMMC FATFS测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

文件系统是一类负责管理和存储文件信息的软件机构，在磁盘上组织文件的方法。作为常用的文件系统，FATFS免费开源，专门为小型嵌入式系统设计。

本例程通过SDMMC实现FATFS的存储媒介读／写接口（disk I/O），支持文件系统格式化加载，文件创建读写和遍历等基本操作。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000/4和D2000平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000/4或D2000开发板
- 一张SDHC/SDXC存储卡

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- FATFS组件（以SDMMC作为底层实现），依赖 USE_FATFS 和 SELECT_FATFS_FSDMMC
- SDMMC组件，依赖 SDMMC_CMD_FSDMMC_POLL 或 SDMMC_CMD_FSDMMC_IRQ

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


使用例程的一般过程为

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

### 2.4.1 格式化SD卡

- 将SD格式化为FAT，如果之前已经是FAT格式，此步骤可以跳过
```
$ fatfs_sd format
```

![format](./figs/format.png)

### 2.4.2 将FATFS挂载在SD卡上

- 将FATFS挂载在SD卡上，启动后第一次使用FATFS需要执行此步骤
```
$ fatfs_sd mount
```

![mount](./figs/mount.png)


### 2.4.3 创建一个文件"hello.txt"

- 在FATFS根目录下创建一个文件"hello.txt"
```
$ fatfs_sd create "hello.txt"
```

### 2.4.4 向文件"hello.txt"写入一段字符串

- 向"hello.txt"写入一段字符串，偏移量为5
```
$ fatfs_sd write "hello.txt" "write something into hello.txt for test at offset 5" 5
```

### 2.4.5 读文件"hello.txt"的一段

- 从"hello.txt"读一段字符串，长度为64
```
$ fatfs_sd read "hello.txt" 64
```

### 2.4.6 列举FATFS中的所有文件

- 创建几个文件，然后list文件系统中所有的文件和目录
```
$ fatfs_sd create "1.txt"
$ fatfs_sd create "2.txt"
$ fatfs_sd create "3.txt"
$ fatfs_sd create "4.txt"
$ fatfs_sd list
```

### 2.4.7 开机重启后观察文件是否存在

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

V0.1.4 首次合入