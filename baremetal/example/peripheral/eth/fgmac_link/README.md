<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-12-10 14:32:24
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# FGMAC 联网测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了FGMAC的联网功能，包括通过以太网接收数据和检测连通状态，由于没有实现上层的网络协议栈，本例程实现的只是数据链路能力，通过与一台主机相连，开发板侧接收所有以太网上的数据。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程在FT2000/4上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，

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

#### 2.4.1 初始化驱动实例

```
fgmac setup
```

![setup](./fig/setup.png)

#### 2.4.2 接收数据包

- 主机侧发送任意数据包

![send](./fig/send.png)

> 此处发送ping包不会收到回复，因为开发板侧没有实现网络栈，更没有指定ip

- 开发板侧开始接收数据20s
```
fgmac recv 200000
```

- 开发板侧打印出接收到的数据

![recv](./fig/recv.png)

上述接收到的是一个ARP包，如下图所示

![arp](./fig/arp.png)

> 目的MAC地址（FF-FF-FF-FF-FF-FF）：占6字节，如果是ARP请求帧，因为它是一个广播帧，所以要填上广播MAC地址，其目标主机是网络上的所有主机。

> 源MAC地址（2C-EA-7F-37-13-0C）：占6字节，这是发送ARP帧的节点MAC地址。

> 帧类型（08-06）：占两字节，这里用来标识帧封装的上层协议，因为本帧的数据部分是ARP报文，所以直接用ARP的协议号0x0806表示就可以了。

#### 2.4.3 检测链路通断时间

- 插拔一次网线

![hot-plugin](./fig/hot-plugin.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.11 2021/11/15 首次合入
v0.1.12 2021/12/10 修改一些数据错误

