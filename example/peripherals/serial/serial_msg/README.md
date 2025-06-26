# Serial 测试

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作`</font><br />`

本例程示范了串口MSG控制器在各种配置下的接收发送测试

### 1.1 uart轮询模式测试例程 (serial_msg_example_poll.c)

- 初始化Uart2,完成基本配置,配置串口为收发轮询模式，不开启中断。
- Uart2 依靠轮询的方式将数据从Tx 口发送 ，并从Rx口接收数据 ，比对发送数据和接收数据是否相同
- 关闭轮询，去初始化Uart2

### 1.2 uart中断模式测试例程 (serial_msg_example_intr.c)

- 初始化Uart2,基本配置并开启所有中断,配置串口为收发中断模式。
- Uart2 依靠中断从Tx 口发送数据 ，并从Rx口接收数据 ，比对发送数据和接收数据是否相同
- 关闭中断，去初始化Uart2

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程`</font><br />`

本例程需要以下硬件：

- PD2408 TEST_A开发板
- 串口线和串口上位机

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

本例程需要配置如下硬件：

- PD2408 TEST_A开发板 J38排针连接串口线

![接线图](fig/hardware_connection.png)

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`
> 使能例程所需的配置

- Letter Shell组件，依赖 USE_LETTER_SHELL
- SPI组件，依赖CONFIG_USE_SERIAL_V2,CONFIG_USE_MSG
- IO复用，依赖CONFIG_ENABLE_IOPAD

对应的配置项是，
- USE SERIAL_V2
- Use Msg
- Enable iopad

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make list_kconfig 当前工程支持哪些配置文件
    5. make load_kconfig LOAD_CONFIG_NAME=<kconfig configuration files>  将预设配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令`</font><br />`

- 在host侧完成配置

>配置成pd2408 test a board，可使用对应的默认配置

```
$ make load_kconfig LOAD_CONFIG_NAME=pd2408_aarch64_test_a_serial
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
tftpboot 0x80100000 baremetal.bin
bootelf -p 0x80100000
```

### 2.4 输出与实验现象

> `<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

- 串口轮询模式测试

使用下面的命令进行测试：

```
uart msgp
```

上位机会接收到串口发来的840个字节数据，并打印出来，同时我们发送接收到的840个字节数据给串口下位机，经过测试，数据一致，则完成测试。

![poll——test](fig/poll_test.png)

- 串口中断模式测试

使用下面的命令进行测试：

```
uart msgi
```

上位机会接收到串口发来的10000个字节数据，并打印出来，同时我们发送接收到的10000个字节数据给串口下位机，经过测试，数据一致，则完成测试。

![intr——test](fig/intr_test.png)

## 3. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案`</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`
