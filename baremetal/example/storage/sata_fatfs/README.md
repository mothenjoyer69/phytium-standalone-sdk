# Sata FATFS测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

文件系统是一类负责管理和存储文件信息的软件机构，在磁盘上组织文件的方法。作为常用的文件系统，FATFS免费开源，专门为小型嵌入式系统设计。

本例程在Sata上实现FATFS的存储媒介读／写接口（disk I/O），支持文件系统格式化加载，文件创建读写和遍历等基本操作。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000_4/D2000/E2000D平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境
- FT2000_4/D2000/E2000D开发板，以FT2000_4开发板为例，利用PCIE-SATA完成例程测试
- 由于FT2000_4/D2000平台无Sata接口，使用Marvell 88SE9215芯片通过PCIE接口转接Sata，外接Sata硬盘, 将转接板插入J7的PCIE插槽，接入sata硬盘至转接板的CN2(也就是port 1)
- E2000D平台有Sata接口，可直接使用
- 本例程以E2000D demo板通过PCIE接口转接Sata为例

![hardware](./fig/hardware.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- Letter Shell组件，依赖 USE_LETTER_SHELL
- FATFS组件，依赖 USE_FATFS 和 SELECT_FATFS_FSATA
- PCIE组件，作为转接接口，依赖USE_PCIE
- SATA组件，依赖 USE_SATA

本例子已经提供好具体的编译指令，以下进行介绍：
- make 将目录下的工程进行编译
- make clean  将目录下的工程进行清理
- make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
- make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
- make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
- make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
- make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
- make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
- make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
- make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
- make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
- make menuconfig   配置目录下的参数变量
- make backup_kconfig 将目录下的sdkconfig 备份到./configs下

具体使用方法为：
- 在当前目录下
- 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />


使用例程的一般过程为

- 选择目标平台和例程需要的配置
```
make load_e2000d_aarch32
```

- 进行编译
```
make
```

- 将编译出的镜像放置到tftp目录下
```
make boot
```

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

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

### 2.4.1 查看sata命令

- 输入以下命令
```
$ fatfs_sata
```

![cmd](./fig/cmd.png)

### 2.4.2 格式化sata

- 将sata格式化为FAT，如果之前已经是FAT格式，此步骤可以跳过；如果sata的容量比较大，Format时间会稍长；
```
$ fatfs_sata format
```

![format](./fig/format.png)

### 2.4.3 将FATFS挂载在Sata上

- 将FATFS挂载在Sata上，启动后第一次使用FATFS需要执行此步骤，只接了一块硬盘
```
$ fatfs_sata mount
```
![mount](./fig/mount.png)

### 2.4.3 创建一个文件"hello.txt"

- 在FATFS根目录下创建一个文件"hello.txt"
```
$ fatfs_sata create "hello.txt"
```
![create](./fig/create.png)

### 2.4.4 向文件"hello.txt"读写一段字符串

- 向"hello.txt"写入一段字符串，偏移量为5
```
$ fatfs_sata write "hello.txt" "write something into hello.txt for test at offset 5" 5
```

- 从"hello.txt"读一段字符串，长度为64
```
$ fatfs_sata read "hello.txt" 64
```
![read_write](./fig/read_write.png)

### 2.4.6 列举FATFS中的所有文件

- 创建几个文件，然后list文件系统中所有的文件和目录
```
$ fatfs_sata create "1.txt"
$ fatfs_sata create "2.txt"
$ fatfs_sata create "3.txt"
$ fatfs_sata list
```
![list](./fig/list.png)

### 2.4.6 sata fatfs的自动读写

- 自动测试sata fatfs，此命令需在上电后直接执行，不能在上述命令执行完后再执行
```
$ fatfs_sata auto
```

![auto](./fig/auto.png)


### 2.4.7 开机重启后观察文件是否存在

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- 如果使用E2000开发板，还可以选择使用sata控制器，只需要在fatfs的介质选择中使能SELECT_FATFS_FSATA_CONTROLLER
![menuconfig](./fig/menuconfig.png)

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

V0.0.1 首次合入
V0.0.2 支持E2000 sata控制器
V0.0.3 支持E2000 demo板