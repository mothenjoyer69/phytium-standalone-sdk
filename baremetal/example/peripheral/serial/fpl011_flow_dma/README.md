# UART FLOW(流控) DDMA 测试

## 1. 例程介绍

>介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

- 本例程实现了UART 上下位机通信，下位机是E2000 demo开发板的UART2，负责5线串口数据通信,此例程中我们下位机端采用flow、ddma或者两者组合的模式去与上位机通信。
- flow模式，我们需要支持流控的上位机串口通信软件进行，从机先发送数据，上位机打开RTS，接收到数据，然后上位机进行数据回复，我们将上位机发送数据打印出来（10bytes）。
- ddma模式，需要注意的地方是，我们目前ddma支持32位，4bytes的最小传输。由于我们的串口收发寄存器是8位，单字节，存在着位宽不匹配的情况，所以我们需要在数据发送开始之前（单字节->4字节高位填0）或者数据接收完成后（4字节取最低8位->单字节）进行数据的转换。
- mio_ddma模式，采用MIO配置实现3线UART控制器时，需要首先配置MIO寄存器creg_mio_func_sel为 0x01，选择 UART 模式。需要注意，3线UART控制器无流控功能，本例程因为demo板未引出所有MIO的IO口，所以通信操作使用内部回环模式验证。MIO_A = RX | MIO_B = TX。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板（E2000系列demo开发板）

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />


本例程支持的硬件平台包括

- E2000 demo板测试 UART2 使用

![hardware](./figs/hw.png "hw.png")

- E2000 demo板支持MIO15复用三线的uart

![](./figs/mio_15.png)

E2000D对应的配置项是：

- CONFIG_TARGET_E2000D

E2000S对应的配置项是：

- CONFIG_TARGET_E2000S

E2000Q对应的配置项是：

- CONFIG_TARGET_E2000Q

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- FDDMA 驱动，依赖 CONFIG_USE_DMA 和 CONFIG_ENABLE_FDDMA
- SERIAL驱动，依赖 CONFIG_USE_SERIAL

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
    5. make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
    6. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    7. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    8. make load_e2000s_aarch64  将预设64bit e2000s 下的配置加载至工程中
    9. make load_e2000s_aarch32  将预设32bit e2000s 下的配置加载至工程中
    10. make menuconfig   配置目录下的参数变量

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- E2000

对应的配置项是，

- CONFIG_TARGET_E2000D

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 选择目标平台和例程需要的配置,如对Q芯片板进行配置加载

```
make load_e2000d_aarch64
```

- 进行编译

```
make
```

- 将编译出的镜像放置到tftp目录下

```
make clean boot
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

#### 2.4.1 UART控制器

- 连接好串口与电脑上位机（本例程需要支持RTS的串口上位机、以及RS232串口线）
- 测试 flow 传输测试
- 启动 DMA 传输

- 一键测试例程,测试UART2在flow control与ddma开启时的传输，上位机需要提前打开 RTS 才能接收到数据
- 上位机发送同样多的数据，串口来接收打印

```
$ pl011 init
```

![flow_ddma](./figs/DMA_test.png)

- 查看更多指令含义

```
$ pl011
```

![help](./figs/pl011_help.png)

- 仅仅开启flow control,'2'表示串口号,'1'表示模式仅仅使用流控，使用完请'deinit'
- 只接收10个字节，打印输出

```
$ pl011 init 2 1
```
```
$ pl011 deinit
```

![flow](./figs/pl011_flow_uart.png)
![Xcom](./figs/XCOM_tools.png)

- 仅仅开启ddma，不开flow control,模式'2'

```
$ pl011 init 2 2
```

![ddma](./figs/pl011_ddma_uart.png)

#### 2.4.1 MIO控制器

- 连接好MIO15串口与电脑上位机（本例程需要三线串口线）
- 启动 DMA 传输，看串口上位机显示,由于我们开启内回环模式，TX直接发送给RX，所以此实验不需要上位机发送数据就能完成通信
- 注意我们demo板由于只引出mio15，为了保证验证完全，在mio传输测试时采用FPL011_OPER_MODE_LOCAL_LOOP模式，开启控制器内回环。正常使用请采用 FPL011_OPER_MODE_NORMAL

```
$ pl011 initmio 15
```

![mio_ddma_tx](./figs/mio_ddma_tx.png)

![mio_ddma_rx](./figs/mio_ddma_rx.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2022-09-26 ：v0.1.0 首次合入
- 2023-06-12 ：v0.1.1 修改DDMA的最大传输量
- 2023-06-15 : v0.1.2 增加MIO_DDMA的测试