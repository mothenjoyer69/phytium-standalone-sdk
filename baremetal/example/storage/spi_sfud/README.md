
# Sfud Nor-Flash 读写操作

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

[SFUD](https://gitee.com/Armink/SFUD) 是一款串行 SPI Flash 通用驱动库，设计的主要目标是屏蔽不同串行 Flash 的规格和命令差异，使用 SFUD 的接口可以在一套驱动和应用程序的基础上支持多种 Flash, 同时简化新增 Flash 的复杂度

本例程实现了通过SPI主设备驱动和SFUD SPI通用协议框架，实现了Nor Flash的读写功能

## 1.1 FT2000/4

本例程在FT2000/4开发板上完成测试，开发板需要带有SPI Flash插槽

例程中使用的Nor Flash介质型号是GD25B257D，容量为32MB

## 1.2 E2000

本例程在E2000D测试板-A上完成测试，使用 SPIM-2 插槽

例程中使用的Nor Flash介质型号是BY25Q64BS，容量为8MB

> E2000 Demo 板上没有板载 SPI Flash 插槽，不能使用本例程

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在FT2000/4和E2000D上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

#### 2.1.1 FT2000/4

- FT2000/4或者D2000开发板
- GD25B257D或其它16脚封装的Nor-Flash芯片

![board](./figs/board.jpg)


#### 2.1.2 E2000

本例程需要用到
- Phytium开发板（E2000）
- [Phytium FreeRTOS SDK](https://gitee.com/phytium_embedded/phytium-free-rtos-sdk)
- [Phytium Standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)

- 本例程在 E2000 A测试板完成测试，默认使用 SPI-2 插槽，如果需要使用其他插槽，需要确保片选开关SW打开，然后修改代码中对应位置
> E2000 Demo 板上没有板载 SPI Flash 插槽，不能使用本例程

![board](./figs/board_e2000.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 选择FT2000/4 64位平台
```
make config_ft2004_aarch64
```

使能以下配置

- CONFIG_USE_SPI，使能SPI驱动组件
- CONFIG_USE_FSPIM，选择FSPIM驱动
- CONFIG_USE_IOMUX，使能IO复用驱动组件
- CONFIG_ENABLE_FIOMUX，选择FIOMUX驱动
- CONFIG_USE_GPIO，使能GPIO驱动组件
- CONFIG_ENABLE_F_GPIO，选择FGPIO驱动
- CONFIG_USE_SFUD，选择SFUD协议框架
- CONFIG_SFUD_CTRL_F_SPIM，关联SFUD框架和FSPIM驱动

从以下三个配置中选择一个作为SFUD的运行模式

- CONFIG_SFUD_TRANS_MODE_POLL_BYTE, SFUD框架运行在轮询模式，按字节传输
- CONFIG_SFUD_TRANS_MODE_POLL_FIFO, SFUD框架运行在轮询模式，使用FIFO
- CONFIG_SFUD_TRANS_MODE_INTRRUPT, SFUD框架运行在中断模式，使用FIFO

- 本例子已经提供好具体的编译指令，以下进行介绍：
    - make 将目录下的工程进行编译
    - make clean  将目录下的工程进行清理
    - make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    - make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    - make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    - make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    - make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    - make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    - make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    - make menuconfig   配置目录下的参数变量
    - make build_all    编译目录下的项目工程
    - make backup_kconfig 将目录下的sdkconfig 备份到./configs下

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 完成平台选择和配置后，输入以下命令完成构建烧录，观察串口返回

```
make load_ft2004_aarch32
make menuconfig
make clean boot
```

#### 开发板载入步骤

```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载代码 */
```

### 2.4 输出与实验现象 (FT2000/4)

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 检测Nor-flash芯片

```
$ sf probe
```

![probe](./figs/probe.png)

#### 2.4.2 读写Nor-flash

- 从0x25位置写一列字符串，然后读取
```
$ sf write 0x25 "write whatever u like to 0x25"
$ sf read 0x25 20
```

![rw](./figs/rw.png)

#### 2.4.3 Nor-flash 全盘擦除、读写测试

- 对整个nor flash进行一轮擦除和写读操作，并计算操作的耗时
```
$ sf bench yes
```

![bench](./figs/bench.png)

- 芯片手册给出的数据是
```
- Chip Erase time: 70s typical (single die)
- Page Program time: 0.4ms typical (32M = 26s)
```

### 2.5 输出与实验现象 (E2000)

#### 2.5.1 检测Nor-flash芯片

```
$ sf probe
```

![probe](./figs/probe_e2000.png)


#### 2.5.2 读写Nor-flash

- 从0x25位置写一列字符串，然后读取
```
$ sf write 0x25 "write whatever u like to 0x25"
$ sf read 0x25 20
```

![rw](./figs/rw_e2000.png)

#### 2.5.3 Nor-flash 全盘擦除、读写测试

- 对整个nor flash进行一轮擦除和写读操作，并计算操作的耗时
```
$ sf bench yes
```

![bench](./figs/bench_e2000.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: 测试的Nor-flash芯片型号和例程不同
A: 理论上支持SFDP的Nor-flash芯片在sf probe过程中可以自适应获取flash的容量，擦除命令等，如果测试中发现不支持，可以参考Sfud文档，自行添加flash芯片支持

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.11 2021-11-9 首次合入例程
v0.1.17 2022-4-13 修改例程，只用于测试sfud，去除了 FSPIM 驱动组件的直接耦合，在sf bench过程使用更快的时钟，提高 bench 成绩
v0.2.0  2022-7-22 支持E2000

