# UART FREEMODBUS 测试

## 1. 例程介绍

>介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

- 本例程实现了freemodbus 从机通信，上位机是电脑的MThings监控软件，使用USB转RS232线与下位机进行通信，波特率38400。
- 从机模式，我们需要支持能发送modbus主机包的串口软件配合，分别对输入寄存器、离散输入进行读操作，对保持寄存器，线圈状态进行读写操作。
- D2000以及FT2004可以参考使用系统tick定时器的例程进行适配，本例程中未做相应的实验说明。
- 主机模式，暂未适配。

![help](./figs/data_pic.png)

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板（E2000系列demo开发板）

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />


本例程支持的硬件平台包括

- E2000 demo板测试 UART2 使用

![hardware](./figs/hw.png "hw.png")

E2000D对应的配置项是：

- CONFIG_TARGET_E2000D

E2000Q对应的配置项是：

- CONFIG_TARGET_E2000Q

使能例程所需的配置

- Letter Shell组件，依赖 USE_LETTER_SHELL
- SERIAL驱动，依赖 CONFIG_USE_SERIAL
- E2000可以使用timer驱动，依赖 CONFIG_USE_PER_TIMER
- E2000DQ、D2000或者FT2004 都可以使用 CONFIG_USE_SYS_TICK
- 调用freemodbus，依赖 CONFIG_USE_FREEMODBUS

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
    5. make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
    6. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    7. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    8. make menuconfig   配置目录下的参数变量
    9. make build_all    编译目录下的项目工程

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

- 选择目标平台和例程需要的配置,如对Q芯片demo板进行64位配置加载

```
make load_e2000q_aarch64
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

- 连接好串口与电脑上位机（本例程需要串口上位机或者modbus串口软件、以及RS232串口线）
- 测试 modbus 数据包的传输

- 一键测试例程（默认使用RTU，ASCII可以自行更改代码fmodbus_example.c 中初始化函数 eMBInit 的第一个参数）

```
$ modbus auto
```

![modbus_init](./figs/modbus_init.png)

- 使用MThings发送数据包（不熟悉包的结构或者不方便组合CRC校验码时）

![freemodbus_MThings](./figs/freemodbus_MThings.png)

- 由上图我们可以看到，只有保持寄存器和线圈状态是RW（可读可写），更改指令列的数值，蓝色方框，再双机红色方框的写，我们可以向E2000的存储区域写入数据，再双击数值列的红色方框，我们就可以读取出刚刚写入的数值。
- 橙色方框为具体发送数据包内容，如果没有上位机软件，也可以使用串口上位机进行数据的发送接收实验，发送的内容为橙色方框COM6-发送的内容，可以避免自行CRC校验段的出错导致丢包。

![serial-com](./figs/serial-com.png)

- 注意红色方框中的内容，38400波特率的使用和16进制发送的选项。

- 在从机串口命令端，我们可以看到，从主机发送过来的数据，已经我们发送出去的数据，并且触发对于功能的回调函数的调用。

![info](./figs/freemodbus_info.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2022-11-24 ：v0.1.0 首次合入
