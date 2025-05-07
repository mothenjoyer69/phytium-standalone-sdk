# MCP2515（SPI转CAN模块）测试


## 1. MCP2515介绍

- 实现spi转can，为无CAN功能或CAN接口不够的MCU快速扩展CAN通信能力。

- 通过SPI与主控MCU通信。

![Alt text](./fig/mcp2515.png)

内部结构：

- SPI接口模块：负责与主控MCU通信，通过spi传输控制命令，进行寄存器读写、参数配置和数据传输（帧ID、数据长度、数据）。

- 发送/接收缓冲器：在mcu端将数据封装成一帧can消息，发送到接收缓冲器。使用环形队列管理发送/接收数据。

- 验收滤波器： 过滤接收到的can消息。

- 控制逻辑：根据来自spi的控制命令，配置寄存器，设置mcp2515的工作模式，中断使能等等。

- can协议引擎: 处理所有CAN总线上的报文接收和发送。


## 2. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

MCP2515轮询模式回环测试例程 (can_spi_polled_loopback_mode_example.c)

- 配置MCP2515：reset MCP2515芯片, 配置接收过滤器、波特率等等。
- 进入回环模式，自发自收，在回环模式下进行数据传输（数据不会经过CAN协议引擎）。
- 数据发送: 通过SPI将CAN消息装载到mcp2515发送缓冲区，启动发送。
- 数据接收：判断mcp2515接收缓冲区状态，其中是否存在数据，若存在数据，则读取数据，并判断与发送数据是否一致。


CAN中断模式回环测试例程 (can_spi_intr_loopback_mode_example.c)

- 配置MCP2515：reset MCP2515芯片, 配置接收过滤器、波特率等等。
- 进入回环模式，自发自收，在回环模式下进行数据传输（数据不会经过CAN协议引擎）。
- 数据发送: 通过SPI将CAN消息装载到mcp2515发送缓冲区，启动发送。
- 接收缓冲区中有数据，触发接收中断，进入中断处理函数，读取数据，并判断与发送数据是否一致。



## 3. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程 `</font><br />`

本例程需要以下硬件

- E2000Q Demo
- MCP2515芯片
- 串口线和串口上位机
- 杜邦线

### 3.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

- 使用杜邦线连接SPI接口和MCP2515，如下图所示：

![can_connect](./fig/connect.png)


### 3.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

使能例程所需的配置

- Letter Shell组件，依赖 USE_LETTER_SHELL
- GPIO组件，依赖CONFIG_USE_GPIO
- SPI组件，依赖CONFIG_USE_SPI
- IOMUX组件，依赖CONFIG_USE_IOMUX

对应的配置项是，

- Use FIOMUX
- Use SPI
- Use GPIO
- Use Letter Shell
- 本例子已经提供好具体的编译指令，以下进行介绍：

  1. make all 将目录下的工程进行编译
  2. make clean  将目录下的工程进行清理
  3. make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
  4. make list_kconfig 当前工程支持哪些配置文件
  5. make load_kconfig LOAD_CONFIG_NAME=`<kconfig configuration files>`  将预设配置加载至工程中
  6. make menuconfig   配置目录下的参数变量
  7. make backup_kconfig 将目录下的sdkconfig 备份到./configs下
- 具体使用方法为：

  - 在当前目录下
  - 执行以上指令

### 3.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令 `</font><br />`

- 在host侧完成配置

> 配置成E2000Q，对于其它平台，使用对应的默认配置，如E2000q 32位:

```
$ make load_kconfig LOAD_CONFIG_NAME=e2000q_aarch64_demo_can_spi
```

- 在host侧完成构建

```
$ make image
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

### 3.4 输出与实验现象

> `<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

#### 2.4.1 mcp2515中断模式回环测试例程

```
$ can_spi intr
```
![Alt text](./fig/intr.png)


#### 2.4.2 MCP2515轮询模式回环测试例程

```
$ can_spi polled
```

![Alt text](./fig/poll.png)


## 3. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`
