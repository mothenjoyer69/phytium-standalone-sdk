# XHCI USB 设备操作

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了，
- 初始化板载XHCI USB控制器驱动，创建Root hub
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

本例程在E2000D Demo板 通过验证，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- E2000D Demo板
- 通用USB集线器
- 通用U盘
- 通用鼠标/键盘

![board](./figs/board.png)

![connect](./figs/connect.png)


### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- USB组件 (以FXHCI作为底层实现)，依赖 USE_USB 和 ENABLE_USB_FXHCI
- SHELL组件, 依赖 USE_LETTER_SHELL

- 本例子已经提供好如下的编译指令：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的 elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量

- 使用方法为在当前目录下执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 使用例程的一般过程为

- 选择目标平台和例程需要的配置
```
make load_e2000d_aarch64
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
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />


## 2.4.1 启动USB主控制器

- 对于E2000开发板
- 初始化XHCI设备，创建USB主控制器实例
- 插入USB HUB后，轮询一次USB设备，打印USB设备状态，发现了一系列USB设备，包括hub、鼠标、键盘和U盘

```
$ usb init 0
$ usb list-dev
```

![init_usb](./figs/init_usb.png)

- 对于USB-1口，连接设备后，也可以进行类似的操作
```
$ usb init 1
$ usb list-dev
```

## 2.4.2 获取键盘输入

- 输入下列命令，发起一次键盘输入检查，同时按下键盘的几个键位
```
$ usb input
```

![usb_input](./figs/usb_input.png)


## 2.4.3 获取U盘的信息，进行块读块写

- 由`usb list-dev`可以获得U盘的地址为0x3
- 输入下列命令，获取U盘容量、块大小和总块数等信息
```
$ usb disk-info 0x3
```

- 写入第200块后读取
```
$ usb disk-write 0x3 200 "write something to usb disk device"
$ usb disk-read 0x3 200 1
```
![usb_disk](./figs/usb_disk.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: USB hub上一次加入多个设备，如何全部识别
A: 目前一次`usb poll`只能完成一个设备的枚举，如果一次加入或者移除多个设备，需要多次运行`usb poll`，枚举所有的设备

Q: USB hub上加入复合设备，如果完成设备枚举
A: 复合设备是指一个USB设备上有多个功能，如有些USB hub还支持插SD卡作为大容量存储设备，对于复合设备，需要多次运行`usb poll`，完成设备上全部功能的枚举

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.15, 首次合入

v0.3.1, 支持E2000

v0.3.2, 支持E2000 Q Demo板