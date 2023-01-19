# SDMMC 存储卡读写测试

## 1. 例程介绍

>介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

FSDIO 和 FSDMMC 控制器提供了SD卡总线通信能力，通过三种数据格式：命令包，响应包，数据包，可以访问SDMMC卡，控制器实现功能一方面是提供上层管理控制读写 SD 卡设备内部寄存器，获取设备信息；另一方面是管理 SD 卡设备与系统外部 MEMORY 的数据交互任务；同时将处理过程生成的正常异常中断传送到系统通用中断单元，供应用层读取

SDMMC相关的协议实现较为复杂，本例程通过移植ESP32的SDMMC协议组件，实现了SD卡的初始化和读写功能

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在 E2000 Q Demo板和 FT2000/4 测试板完成测试，支持的硬件平台包括

- E2000
- FT2000/4 和 D2000

- 在 E2000 平台，测试需要一张 SDHC/SDXC 存储卡，也可以用板载的 eMMC 颗粒完成，在 E2000 Q Demo 板上，SD-0 控制器连接 eMMC 颗粒，SD-1 控制器连接 MicroSD 卡槽
- 在 FT2000/4 平台，测试需要一张 SDHC/SDXC 存储卡，SD-0 控制器连接 MicroSD 卡槽

对应的配置项是，

- CONFIG_TARGET_E2000
- CONFIG_TARGET_D2000
- CONFIG_TARGET_FT2004

![](./figs/board_ft2004.png)

![](./figs/board_e2000.jpg)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要，

- 使能Shell
- 使能SPI
- 使能SDMMC

对应的配置项是，

- CONFIG_USE_LETTER_SHELL
- CONFIG_ENABLE_FSDIO
- CONFIG_USE_SDMMC_CMD

本例子已经提供好具体的编译指令，以下进行介绍:
- make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
- make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
- make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
- make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
- make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
- make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
- make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
- make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
- make 将目录下的工程进行编译
- make clean  将目录下的工程进行清理
- make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
- make menuconfig   配置目录下的参数变量
- make backup_kconfig 将目录下的sdkconfig 备份到./configs下

具体使用方法为:
- 在当前目录下
- 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

#### 2.3.1 构建过程

- 在host侧完成配置
> 配置成 e2000d，对于其它平台，使用对于的默认配置，如,

- 选择目标平台
```
make load_e2000d_aarch64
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
tftpboot 0xa0100000 baremetal.elf
bootelf -p 0xa0100000
```

### 2.4 输出与实验现象 (E2000)

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 使用tf卡

- 系统进入后，初始化tf卡

```
sd init 1 tf
```

- 写tf卡的第3块和第4块，写完后读

![tf_probe](./figs/tf_probe_e2000.png)

```
sd write tf 3 2
sd read tf 3 2
```

![tf_wr](./figs/tf_wr_e2000.png)

#### 2.4.2 使用emmc卡

- 系统进入后，初始化emmc卡

```
sd init 0 emmc
```

![emmc_probe](./figs/emmc_probe_e2000.png)

- 写emmc卡的第7块和第8块，写完后读


```
sd write emmc 7 2
sd read emmc 7 2
```

![emmc_wr](./figs/emmc_wr_e2000.png)

- 运行 auto 一键测试
```
sd auto
```

### 2.5 输出与实验现象 (FT2004/D2000)

![](./figs/sd_cmd.png)

- 系统进入后，初始化tf卡

```
sd init 0 tf dma irq
```

![](./figs/tf_probe_ft2004.png)

- 写tf卡的第3块和第4块，写完后读

```
sd write tf 3 2
sd read tf 3 2
```

![](./figs/tf_wr_ft2004.png)

- 运行 auto 一键测试，注意 sd auto 每次上电后只能运行一次
```
sd auto
```

![](./figs/auto_ft2004.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: SDSC 卡读写失败
A: 建议使用常见的 SDXC 卡，容量大于 4GB

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2022-06-07 ：v0.1.18 首次合入
- 2022-11-25 : v0.4.0 合并 D2000/FT2004 的 sd 例程

