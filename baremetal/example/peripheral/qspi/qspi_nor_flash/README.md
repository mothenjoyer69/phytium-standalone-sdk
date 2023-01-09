# QSPI Nor-Flash 读写操作

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程实现了通过QSPI驱动和SFUD SPI通用协议框架，实现了Nor Flash的读写功能
- 本例程在FT2000-4/D2000/E2000D开发板上完成测试，开发板需要带有QSPI Flash插槽
- 例程中FT2000-4/D2000使用的Nor Flash介质型号是GD25Q256，容量为32MB;
- 例程中E2000D使用的Nor Flash介质型号是GD25Q32，容量为4MB;

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在FT2000/4、D2000、E2000D开发板上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

#### 2.1.2 硬件需求

- FT2000/4、D2000、E2000D开发板
- GD25Q256 Nor Flash芯片

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

#### 2.2.1 选择目标平台

- 以FT2000/4为例

![目标平台的QSPI Nor Flash](./fig/board.png)

#### 2.2.2 选择特定配置

使能以下配置
- CONFIG_USE_QSPI，使能SPI驱动组件
- CONFIG_USE_LETTER_SHELL，选择串口shell测试

本例子已经提供好具体的编译指令，以下进行介绍:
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
#### 2.3.1 构建过程

- 在host侧完成配置
配置成d2000，对于其它平台，使用对于的默认配置，如ft2004 `make load_ft2004_aarch32`

- 选择目标平台
```
make load_d2000_aarch32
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

#### 2.3.2 下载过程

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

#### 2.4.1 Probe

- 检测Nor-flash芯片
```
$ qspi probe
```

![检测芯片](./fig/probe.png)

### 2.4.2 Write and Read

- 从指定位置写数据，然后读取，此处选择从CSN0连接flash的3M的位置开始读写
```
$ qspi write 0 0x300000 "1234567890abc"
$ qspi read 0 0x300000 0x3
```
![读写](./fig/write_and_read.png)

### 2.4.3 Write protect

- 对指定芯片分别进行写保护功能的开启与关闭，开启时不可以将数据成功写入，此处对CSN1连接flash进行写保护功能的测试
```
$ qspi wprotect 1 1 
```
![写保护开启](./fig/wp_test1.png)
```
$ qspi wprotect 1 0
```
![写保护关闭](./fig/wp_test2.png)


### 2.4.5 auto测试

- 初始化qspi，从指定位置写数据，然后读取，此处选择从3M的位置开始读写
```
$ qspi auto
```
![读写](./fig/auto.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- 若出现Flash Detect异常，需确认FQSPI_FLASH_INFO_TABLE中是否添加了正确的Norflash型号；

- 由于开发板上的QSPI接口的NorFlash用于固件启动，因此不建议在不了解固件大小的情况下，使用qspi write写数据，一般情况下，固件大小为3M左右，写数据时应避免向0-3M空间内写数据，否则可能导致固件无法正常启动；

- 在使用过程中，建议查阅相关NorFlash的技术手册，了解其读写指令。

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.1 2021-11-23 合入例程
v0.1.2 2022-03-25 完善例程，主要是修改了读写的测试功能
v0.2.1 2022-07-22 完善例程，在e2000d上完成测试
