<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-10-09 10:25:53
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# Test with Letter Shell

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程通过Letter-shell命令的形式，完成各类模块的测试,新增的驱动以命令的形式提供测试入口。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

通过`menu "Test Component"`选择测试项目，导出对应的cmd

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

#### 2.3.1 构建过程

- 在host侧完成配置
>配置成D2000，对于其它平台，使用对于的默认配置，如FT2000-4 `make config_ft2004_configs`
```
$ make config_d2000_aarch32 
$ make menuconfig
```

- 在host侧完成构建
```
$ make
```

#### 2.3.2 下载过程

##### 2.3.2.1 使用PC作为host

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

##### 2.3.2.2 使用树莓派作为host

- 配置ip，预留一块网卡(eth0)与开发板直连
```
$ sudo ifconfig eth0 192.168.4.50 netmask 255.255.255.0
$ sudo route add default gw 192.168.4.1
```

- 在host（树莓派）侧[安装samba](https://recursiveengineering.com/2019/07/04/how-to-share-a-folder-from-raspberry-pi-to-windows-10-using-samba/)

- 挂载host目录到windows，`192.168.3.73`是host的ip，`DELL`和`test1234`是windows PC的账号和密码
```
$ sudo mount -t cifs //192.168.3.73/tftboot /mnt/tftboot -o username=DELL,password=test1234,vers=2.0
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />


#### 2.4.1 mmc命令实验

##### 查看`mmc`命令帮助信息
```
$ mmc
usage:
    mmc probe
        -- print mmcsd card info
    mmc set [target_blk] [string]
        -- set a string to target mmc block
    mmc get [source_blk]
        -- get a string from source mmc block
    mmc read [start_blk] [blk_num]
        -- read blk_num blocks from start_blk
    mmc write [start_blk] [blk_num] [string]
        -- write blk_num blocks from start_blk with the same string
    mmc pattern [start_blk] [blk_num] [string]
        -- fill blk_num blocks from start_blk with pattern string

```

##### 检查`sd/mmc`卡是否存在
```
$ mmc probe
    Name:
    Type: SDHC/SDXC
    Speed: 400 kHz
    Size: 1793MB
    Return: 0, 0x00000000

```

##### 写`sd/mmc`卡，block 0
```
$ mmc set 0 "hello"
    Name:
    Type: SDHC/SDXC
    Speed: 400 kHz
    Size: 1793MB
    Return: 0, 0x00000000
```

##### 读`sd/mmc`卡，block 0
```
$ mmc get 0
    Name:
    Type: SDHC/SDXC
    Speed: 400 kHz
    Size: 1793MB
    0x8100f11c: 68 65 6C 6C 6F 00 00 00 00 00 00 00 00 00 00 00  hello...........
    0x8100f12c: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  ................
```

##### 写`sd/mmc`卡，写block 0、1、2
```
$ mmc write 0 3 "blk 0" "blk 1" "blk 2"
    Name:
    Type: SDHC/SDXC
    Speed: 400 kHz
    Size: 1793MB
    num: 3, str1: blk 0, str2: blk 1
    Return: 0, 0x00000000
```

##### 读`sd/mmc`卡，写block 0、1、2
```
$ mmc read 0 3
    Name:
    Type: SDHC/SDXC
    Speed: 400 kHz
    Size: 1793MB
    0x8100f11c: 62 6C 6B 20 30 00 00 00 00 00 00 00 00 00 00 00  blk 0...........
    ...
    0x8100f31c: 62 6C 6B 20 31 00 00 00 00 00 00 00 00 00 00 00  blk 1...........
    ...
    0x8100f51c: 62 6C 6B 20 32 00 00 00 00 00 00 00 00 00 00 00  blk 2...........
```

##### 填充`sd/mmc`卡
```
$ mmc pattern 0 2 "foo""
    Name:
    Type: SDHC/SDXC
    Speed: 400 kHz
    Size: 1793MB
    Return: 0, 0x00000000
```

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: 如何新增一个测试项目

A: 
- 1. 在当前目录的Kconfig下新增一个`"Test Component"`
- 2. 新建一个cmd文件夹
- 3. 在makefile中关联`"Test Component"`和cmd文件夹

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-09-07 ：v0.1.0 添加example


