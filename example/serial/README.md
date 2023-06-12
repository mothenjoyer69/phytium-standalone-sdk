# Serial 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了基于loopback模式对 串口0 2驱动的轮询与中断接收发送模式进行测试

uart中断模式回环测试例程 (serial_intr_example.c)
- 初始化Uart0,基本配置并开启所有中断,配置串口为回环模式。
- Uart0 依靠中断从Tx 口发送数据 ，并从Rx口接收数据 ，比对发送数据和接收数据是否相同
- 关闭中断，去初始化Uart0
- 初始化Uart2,基本配置并开启所有中断,配置串口为回环模式。
- Uart2 依靠中断从Tx 口发送数据 ，并从Rx口接收数据 ，比对发送数据和接收数据是否相同
- 关闭中断，去初始化Uart2

uart轮询模式回环测试例程 (serial_poll_example.c)
- 初始化Uart0,基本配置并开启所有中断,配置串口为回环模式。
- Uart0 依靠轮询从Tx 口发送数据 ，并从Rx口接收数据 ，比对发送数据和接收数据是否相同
- 关闭中断，去初始化Uart0
- 初始化Uart2,基本配置并开启所有中断,配置串口为回环模式。
- Uart2 依靠轮询从Tx 口发送数据 ，并从Rx口接收数据 ，比对发送数据和接收数据是否相同
- 关闭中断，去初始化Uart2

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- E2000D/Q Demo 板
- 串口线和串口上位机

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />
![board](./fig/board.png)
![uart_connect](./fig/uart_connect.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />
使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- GIC组件，依赖CONFIG_ENABLE_GICV3

对应的配置项是，
- Use Letter Shell
- Use Generic Interrupt Controller v3

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    9. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    10. make menuconfig   配置目录下的参数变量
    11. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

[参考 SDK 使用说明](https://gitee.com/phytium_embedded/phytium-standalone-sdk/blob/release/doc/reference/usr/usage.md)

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 UART中断模式测试例程
```
uart intr
```
![serial_intr](./fig/serial_intr.png)
#### 2.4.2 UART轮询模式测试例程
```
uart poll
```
![serial_poll](./fig/serial_poll.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />



