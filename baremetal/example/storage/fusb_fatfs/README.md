# FUSB FATFS 大容量存储器（Mass storage Device）测试 (尚未测试完成)

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了，
- 通过USB设备驱动和FATFS文件系统框架，格式化U盘为exFAT格式，支持超过4G的大容量存储器
- 可以创建、读写U盘中的文件，显示U盘中所有的文件
- 支持USB Hub, 可以通过外挂Hub连接U盘

USB是Universal Serial BUS的缩写，中文含义是"通用串行总线", USB的角色包括, USB主机和USB设备，按照USB设备功能的不同，可以把其分为两大类：集线器和功能设备，集线器(Hub)是USB系统的关键部件，它提供了USB设备和主机之间的电气接口，功能设备(Function)为USB系统提供特定的功能，大容量存储器是一类常用的功能设备

大容量存储器协议，即USB Mass storage Device，适用于硬盘，U盘等大容量存储设备，该设备类包含6个独立的子类以及3种传输协议


 | bInterfaceSubClass | 命令集	 | 描述  | 
 | ---------------|-------|-------- | 
 | 01h | 	RBC	 | 通常，FlashDevice使用RBC，事实上所有大容量存储设备都可使用RBC |
 | 02h | 	SFF-8020i,MMC-2(ATAPI) | 适用硬盘，C/DVD |
 | 03h | 	QIC-157 | 	适用磁盘 |
 | 04h | 	UFI	 | 适用软盘 |
 | 05h | 	SFF-8070i | 适用移动存储设备 |
 | 06h | 	SCSI | 	目前绝大多数USB Mass Storage设备都使用SCSI指令集 |


 |bInterfaceProtocol |	协议实现 |	描述 |
  | --------------|------|-------- | 
 |00h |	Control/Bulk/Interrupt protocol（含命令完成中断） |	USB海量存储类CBI传输，只适用于全速 |
 |01h |	Control/Bulk/Interrupt protocol（不含命令完成中断） |	USB海量存储类CBI传输，只适用于全速 |
 |50h |	Bulk-Only传输 |	Bulk-Only传输 |

U盘就是遵循的是SCSI子类下Bulk-Only的传输协议，U盘不仅仅是USB设备，它还是一种存储设备，类似硬盘，USB协议本身没有定义对存储设备操作的指令，所以需要通过SCSI来完成读写等操作

U盘的接口描述符如下

- bInterfaceClass = 0x08
- bInterfaceSubClass = 0x06
- bInterfaceProtocol = 0x50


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

#### 2.2.1 使用FXHCI-PCIE USB控制器

本例程需要的配置包括，
- FATFS组件（以FUSB作为底层实现），依赖 USE_FATFS 和 SELECT_FATFS_USB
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

### 2.4.1 格式化U盘

- 将U盘格式化为exFAT，如果之前已经是exFAT格式，此步骤可以跳过
```
$ fatfs_usb format
```

![format](./figs/format.png)

### 2.4.2 将FATFS挂载在U盘上

- 将FATFS挂载在U盘上，启动后第一次使用FATFS前，需要执行此步骤
```
$ fatfs_usb mount
```

![mount](./figs/mount.png)

### 2.4.3 创建一个文件"hello.txt"

- 在FATFS根目录下创建一个文件"hello.txt"
```
$ fatfs_usb create "hello.txt"
```

### 2.4.4 向文件"hello.txt"写入一段字符串

- 向"hello.txt"写入一段字符串，偏移量为5
```
$ fatfs_usb write "hello.txt" "write something into hello.txt for test at offset 5" 5
```

### 2.4.5 读文件"hello.txt"的一段

- 从"hello.txt"读一段字符串，长度为64
```
$ fatfs_usb read "hello.txt" 64
```

![use](./figs/use_file.png)

### 2.4.6 列举FATFS中的所有文件

- 创建几个文件，然后list文件系统中所有的文件和目录
```
$ fatfs_usb create "1.txt"
$ fatfs_usb create "2.txt"
$ fatfs_usb create "3.txt"
$ fatfs_usb create "4.txt"
$ fatfs_usb list
```

![list](./figs/list_file.png)

### 2.4.7 拔出U盘插入电脑进行验证

- 可以看到U盘的文件系统类型为exFAT
- U盘的可用容量为57.9G
- 之前创建的文件都存在
- "hello.txt"中有之前写入的内容
![usb-disk](./figs/usb_disk.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.15, 首次合入


