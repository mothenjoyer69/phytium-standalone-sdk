# QSPI Nor-Flash 读写操作

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程实现了通过QSPI驱动和SFUD SPI通用协议框架，实现了Nor Flash的读写功能
- 本例程在FT2000-4/D2000/E2000D开发板上完成测试，开发板需要带有QSPI Flash插槽
- 例程中FT2000-4/D2000使用的Nor Flash介质型号是GD25;
- 例程中E2000D使用的Nor Flash介质型号是GD25或者BOYA;

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在FT2000-4/D2000/E2000D上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

#### 2.1.2 硬件需求

- FT2000-4/D2000/E2000D开发板
- GD25或者BOYA Nor Flash芯片

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

#### 2.2.1 选择目标平台

- 以FT2000/4为例

![目标平台的QSPI Nor Flash](./fig/board.png)

#### 2.2.2 选择特定配置

使能以下配置

- CONFIG_USE_QSPI，使能SPI驱动组件
- CONFIG_USE_SFUD，选择SFUD协议框架
- CONFIG_SFUD_CTRL_FQSPI，关联SFUD框架和FQSPI驱动
- CONFIG_USE_LETTER_SHELL，选择串口shell测试

从以下三个配置中选择一个作为SFUD下NorFlash的读取速度
- CONFIG_SFUD_QSPI_READ_MODE_READ, SFUD框架下运行普通读
- CONFIG_SFUD_QSPI_READ_MODE_DUAL_READ, SFUD框架下运行双线读
- CONFIG_SFUD_QSPI_READ_MODE_QUAD_READ, SFUD框架下运行四线读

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

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
>配置成FT2004，对于其它平台，使用对于的默认配置，如D2000 `make load_d2000_aarch32`
```
$ make load_ft2004_aarch32 
```

- 在host侧完成构建
```
$ make boot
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

#### 2.5 Probe

- 检测Nor-flash芯片，由于开发板上的spi flash接口上未放置flash，sfud会初始化spi的flash失败
```
$ sf probe
```

![检测芯片](./fig/probe.png)

### 2.5 Write and Read

- 从0x360000位置写一列字符串，然后读取
```
$ sf write 0x360000 "123456789"
$ sf read 0x360000 0x10
```

![读写](./fig/write_and_read.png)

### 2.6 Auto test

- 初始化sfud和qspi，从指定位置写数据，然后读取，比较数据是否一致
```
$ sf auto
```

![读写](./fig/auto.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- 若出现Flash Detect异常，需确认FQSPI_FLASH_INFO_TABLE中是否添加了正确的Norflash型号；

- 由于开发板上的QSPI接口的NorFlash用于固件启动，因此不建议在不了解固件大小的情况下，使用sf erase擦除固件数据；
严禁使用sf bench擦除全flash，这将导致固件无法正常启动。

- 在使用过程中，建议查阅相关NorFlash的技术手册，了解其读写指令。

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.1 2021-11-23 合入例程
v0.4.0 2022-11-3  增加e2000描述

