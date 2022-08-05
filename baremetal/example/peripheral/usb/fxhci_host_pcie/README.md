# XHCI USB 设备操作 (尚未测试完成)

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了，
- 初始化PCIe连接的XHCI USB控制器驱动，创建Root hub
- 支持USB hub和Usb Mass Storage设备，可以获取设备信息
- 支持对Usb Mass Storage设备进行块读、块写
- 支持USB Hub, 可以通过外挂Hub连接USB设备

USB是Universal Serial BUS的缩写，中文含义是"通用串行总线", USB的角色包括, USB主机和USB设备，按照USB设备功能的不同，可以把其分为两大类：集线器和功能设备，集线器(Hub)是USB系统的关键部件，它提供了USB设备和主机之间的电气接口，功能设备(Function)为USB系统提供特定的功能。

XHCI(eXtensible Host Controller Interface)，即可扩展的主机控制器接口，是英特尔公司开发的一个USB主机控制器接口，主要是面向USB 3.0的，同时它也支持USB 2.0及以下的设备

一个完整的USB系统主要分为四个层次，USB物理设备、USB主控制器、USB主控制器驱动和USB系统软件，前两者主要是硬件，后两者用于驱动USB主机和USB设备

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000/4平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000/4开发板
- 通用USB集线器
- Sandisk Ultra U盘
- 瑞萨 μPD720201 系列 USB-PCIE 卡 (兼容XHCI 1.0)

![hardware](./figs/usb-pcie-usb-disk.jpg)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- USB组件 (以FXHCI作为底层实现)，依赖 USE_USB 和 ENABLE_USB_FXHCI
- PCIE组件 (以FPCIE作为底层实现)，依赖 USE_PCIE 和 ENABLE_F_PCIE
- SHELL组件, 依赖 USE_LETTER_SHELL

- 本例子已经提供好如下的编译指令：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的 elf 复制到目标地址
    4. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    5. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量

- 使用方法为在当前目录下执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 使用例程的一般过程为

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

#### 开发板载入步骤

```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载代码 */
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 本例程支持的命令如下，`[]`中的为必填参数，`()`中的为选填参数
![commands](./figs/cmds.png)


## 2.4.1 启动USB主控制器

- 扫描PCIe总线上的设备，发现XHCI设备后，进行初始化，创建USB主控制器实例
```
$ usb start
```

![start_usb](./figs/start_usb.png)

## 2.4.2 插入USB设备后更新设备状态

- 插入USB HUB后，轮询一次USB设备，打印USB设备状态，发现了ROOT HUB和HUB两个设备
```
$ usb poll
$ usb list-dev
```
![poll_usb](./figs/poll_usb.png)

- 再在USB HUB上插入U盘，轮询一次USB设备
```
$ usb poll
$ usb list-dev
```
![poll_usb_2](./figs/poll_usb2.png)

## 2.4.3 获取U盘的信息

- 由`usb list-dev`可以获得U盘的地址为0x2
- 输入下列命令，获取U盘容量、块大小和总块数等信息
```
$ usb disk-info 0x2
```
![disk_info](./figs/disk_info.png)

## 2.4.4 对U盘进行块读块写

- 写入第200块后读取
```
$ usb disk-write 0x2 200 "write something to usb disk device"
$ usb disk-read 0x2 200 1
```
![rw_usb](./figs/rw_usb.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: USB hub上一次加入多个设备，如何全部识别
A: 目前一次`usb poll`只能完成一个设备的枚举，如果一次加入或者移除多个设备，需要多次运行`usb poll`，枚举所有的设备

Q: USB hub上加入复合设备，如果完成设备枚举
A: 复合设备是指一个USB设备上有多个功能，如有些USB hub还支持插SD卡作为大容量存储设备，对于复合设备，需要多次运行`usb poll`，完成设备上全部功能的枚举

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.15, 首次合入
