# FATFS 文件系统测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 文件系统是一类负责管理和存储文件信息的软件机构，在磁盘上组织文件的方法。作为常用的文件系统，FATFS免费开源，专门为小型嵌入式系统设计
- 本例程支持 FT2000/4 、 D2000 和 E2000 平台
    - 在 FT2000/4、D2000 平台，支持在 TF 卡 、SATA硬盘和 RAM Disk 上建立 FATFS
    - 在 E2000 平台，支持 TF 卡、eMMC、U 盘、SATA硬盘和 RAM Disk 上建立 FATFS


## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000/4、D2000 和 E2000平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000/4、D2000 和 E2000 开发板
- 一张SDHC/SDXC存储卡
- U 盘

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- FATFS组件
- SDMMC组件
- FUSB组件
- FSATA组件

- 本例子已经提供好具体的编译指令，以下进行介绍：
- make 将目录下的工程进行编译
- make clean  将目录下的工程进行清理
- make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
- make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
- make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
- make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
- make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
- make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
- make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
- make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
- make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
- make menuconfig   配置目录下的参数变量
- make build_all    编译目录下的项目工程
- make backup_kconfig 将目录下的sdkconfig 备份到./configs下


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

- 将镜像加载到开发板
```
setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
setenv gatewayip 192.168.4.1          /* 设置网关ip */
tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
bootelf -p f0000000                   /* 加载代码 */
```

### 2.4 输出与实验现象 （FT2000/4 和 D2000）

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

![](./figs/cmd_ft2004.png)

- 初始化 RAM disk 和 TF 卡，如果没有文件系统，会进行格式化，其中 RAM disk 是将内存中的一个区域作为 FATFS 的空间，TF 卡会默认被格式化成 exFAT 格式， RAM disk 和 TF 卡的文件系统会挂载在两个盘符下（0:/ 和 3:/），可以同时使用

```
fatfs ram init
fatfs tf init
fatfs tf info
```

![](./figs/init_fs_ft2004.png)

- 随后对文件系统进行一系列读写操作

```
fatfs tf write test.txt
fatfs tf read test.txt
fatfs tf list
```

![](./figs/write_ft2004.png)

- 尝试在文件系统中创建一个大文件，大小为 2GB

```
fatfs tf mega big.txt 2000 
fatfs tf list
```

### 2.4 输出与实验现象 (E2000)

- 初始化 RAM disk 、TF 卡、eMMC 和 U 盘，分别挂载在不同的盘符下

```
fatfs ram init
fatfs tf init
fatfs emmc init
fatfs usb init
fatfs tf info
```

![](./figs/init_fs_e2000.png)


- 后续读写操作的步骤及现象和 2.4 节的描述一致

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.4 首次合入
v0.4.0 合并多个介质的 FATFS


