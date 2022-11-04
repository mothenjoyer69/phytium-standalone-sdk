
# SPI 环回测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程实现了 SPI 主设备控制器的两种环回测试
> 测试一. 利用 SPI 主设备控制器的测试模式，内部连接 Tx FIFO 和 Rx FIFO，实现环回测试

> 测试二. 利用 SPI 主设备控制器的正常模式，短接 SPI 的 MOSI 和 MSIO引脚，实现环回测试

- 第一种测试方式常用于开发板没有引出 SPI 接口的场景，可以快速简单验证 SPI 主控制器驱动的初始化和收发功能，在 E2000D 的 SPI2 控制器完成测试
- 第二种测试方法使用与开发板引出 SPI 接口的场景，可以用于验证 SPI 驱动功能，观测 SPI 信号，在 E2000D 的 SPI2 控制器完成测试

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在 E2000 Q Demo 板上完成测试，测试使用 SPI-2，测试前需要按照下图短接 SPI-2 的 RX 脚和 TX 脚
> RX 脚是 CPU_IO (J30) 第二列的第三个引脚，TX 脚是第二列的第五个引脚

![](./figs/board.jpg)

![](./figs/spi2_pin.jpg)


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

#### 2.1.1 硬件需求

- E2000 开发板
- 杜邦线若干

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- USE_LETTER_SHELL, 使能 Letter Shell 组件
- USE_SPI USE_FSPIM, 使能 FSPIM 驱动组件 
- USE_GPIO ENABLE_FGPIO, 使能 FGPIO 驱动组件

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    9. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    10. make menuconfig   配置目录下的参数变量
    11. make build_all    编译目录下的项目工程
    12. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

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

- 以下是例程支持的所有命令

![spim_cmd](./figs/spim_cmd.png)

#### 2.4.1 完成测试一，测试模式的内部回环

- 按照测试一进行初始化spi
- 在轮询模式下，利用FIFO传输，传送默认的32个字节
- 在中断模式下，利用FIFO传输，传送默认的32个字节
```
spim init 2 1
spim loopback 0 
spim loopback 1
```
![spim_test1](./figs/spim_test1.png)

- 完成去初始化
```
spim deinit
```

![spim_deinit](./figs/spim_deinit.png)

#### 2.4.2 初始化为测试二，短接 MOSI 和 MISO

- 用杜邦线短接 MOSI 和 MISO 引脚
- 按照测试二进行初始化spi
- 在轮询模式下，利用FIFO传输，传送默认的32个字节
- 在中断模式下，利用FIFO传输，传送默认的32个字节
```
spim init 2 0
spim loopback 0
spim loopback 1
```
![spim_test2](./figs/spim_test2.png)

- 完成去初始化
```
spim deinit
```

![spim_deinit](./figs/spim_deinit.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.17 首次合入
v0.3.2  支持 E2000 Q Demo板


