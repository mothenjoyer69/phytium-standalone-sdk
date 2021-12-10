<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-11-15 14:04:15
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# FGMAC LWIP TFTP 文件传输测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程通过对接FGMAC驱动和LWIP网络协议栈，支持TFTP客户端功能，使得开发板可以通过TFTP协议从网络主机获取文件，

本例程在LWIP的基础上，移植了LWIP-contrib包的tftp功能，并实现了其中的tftp-client功能

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在FT2000/4上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程需要以下硬件，
- FT2000/4或D2000开发板
- 一台可以连接以太网口的主机
- 以太网线

本例程中使用GMAC0口，PHY是选择的是AR8035

![board](./fig/board.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- FGMAC驱动，依赖 USE_ETH 和 ENABLE_FGMAC
- Letter Shell组件，依赖 USE_LETTER_SHELL
- Lwip网络协议组件, 依赖 USE_LWIP LWIP_FGMAC 和 USE_LWIP_APP_TFTP
- Lwip网络协议需要打开tick时钟，依赖 USE_SYS_TICK
- 如果需要打印更多运行信息，可以打开 LOG_INFO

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

- 选择目标平台
```
make load_ft2004_aarch32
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

- 下载镜像，启动开发板，进入shell界面，查看tftpclient命令

```
$ tftpclient
```

![all_cmds](./fig/all_cmds.png)

#### 2.4.1 初始化TFTP服务

- 指定本地ip, 子网掩码和网关，设置TFTP服务器ip，完成TFTP服务器配置
```
$ tftpclient setup 192.168.4.20 192.168.4.50 255.255.255.0 192.168.4.1 5000
```

#### 2.4.2 通过TFTP服务获取文件

- 在TFTP服务器根目录创建一个文件

![tftp_files](./fig/tftp_files.png)

- 拉取刚刚创建的文件
```
$ tftpclient get test.txt
```

![tftp_data](./fig/tftp_data.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.11 2021/11/15 首次合入


