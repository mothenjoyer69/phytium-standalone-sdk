# uart 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

1. 基于 串口驱动

2. 基于loopback模式对 串口0 2 3 驱动的轮询与中断接收发送模式进行测试

3. 基于loopback模式对 MIO串口 0 ~ 15 驱动的轮询与中断接收发送模式进行测试,MIO仅仅支持E2000系列

4. uart_fifo测试是在E2000 demo板上进行，深度为32byte，其他开发板，请使用对应的mio复用串口来进行实验

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

1. 准备一块ft2000/4 或者d2000 开发板 或者 E2000开发板
2. 将串口连接好电脑，波特率设为 115200-8-1-N

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
    9. make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
    10. make load_e2000d_aarch64  将预设64bit e2000s 下的配置加载至工程中
    11. make load_e2000d_aarch32  将预设32bit e2000s 下的配置加载至工程中
    12. make menuconfig   配置目录下的参数变量
    13. make build_all    编译目录下的项目工程
    14. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令进行操作，进行不同设置和编译，具体示例在下面章节


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

#### 编译操作步骤

- 在host侧完成配置
>配置成FT2004，对于其它平台，使用对应的默认配置，如D2000 `make load_d2000_aarch32`
```
$ make load_ft2004_aarch32 
```

- 在host侧完成构建
```
$ make clean boot
```

#### 开发板载入步骤
```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载代码 */
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输入，对应的输出是什么（建议附录相关现象图片）</font><br />

- 输入uart后运行结果如下：

![](./figs/Experimental-results.png)

详细用法
- uart init 可以选择那个串口驱动进行初始化配置测试，并且用它进行实验
- - [num] 填入串口号，目前串口一为交互串口，支持测试串口0、串口2、串口3
- - [baudrate] 填入串口驱动的目标波特率
- - [data_bits] Number of data bits  位域长度
- - [parity] Select UART parity to be initialized 校验方式选择
- - [stopbits]Number of stop bits  停止域的位数

```
uart init 0 115200 8 0 1
```

![](./figs/uart-init.png)

```
uart test
```
![](./figs/uart-test.png)

```
uart poll
```
![](./figs/uart-poll.png)

```
uart intr
```
![](./figs/uart-intr.png)

```
uart deinit 0
```
![](./figs/uart-deinit.png)

- E2000支持MIO0~15复用三线的uart

![](./figs/mio_15.png)

- 我们可以使用如下命令进行初始化测试，以mio15为例,初始化完成后可以进行 ` uart poll ` ` uart intr ` ` uart test `。

```
uart initmio 15 115200 8 0 1
```

![](./figs/uart_mio_init.png)

- 正常模式下的输入输出测试

```
uart normal
```

![](./figs/mio_normal.png)

- 测试接收fifo深度，以及触发中断的fifo阈值条件,使用串口回环模式 发送数据到触发接收中断的阈值后跳出，打印接收到的数据和中断次数（UART_FIFO: Intr times:1.）

```
uart fiforx 1
```
```
uart fiforx 2
```
```
uart fiforx 3
```

![](./figs/mio_fiforx.png)

- 测试发送fifo深度，以及触发中断的fifo阈值条件，首先向发送fifo中填充数据到阈值以上（填充过程没开流控情况下，fifo会自动发送字节数据，所以填充值尽量高于fifo阈值2个字节），等待数据慢慢发送，观看中断触发（UART_FIFO: Intr times:1.）
 
```
uart fifotx 1
```
```
uart fifotx 2
```

- 当未达到触发条件，' uart fifotx 3 ' 未触发中断

```
uart fifotx 3
```

![](./figs/mio_fifotx.png)

- send_num:18 发送18字节（修改发送宏定义 INTR_TX_BUFFER_SIZE 的值），' uart fifotx 3 ' 触发了中断

![](./figs/mio_fifotx1.png)

- 去初始化

```
uart deinitmio 15
```
![](./figs/uart_mio_deinit.png)


## 3. 如何解决问题 (Q&A)

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. api 指南
[pl011](../../../../../doc/reference/driver/fpl011.md)

## 5. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-10-16 : v0.1.1 增加中断与轮询两种实现
- 2022-04-06 : v0.1.16 将静态配置修改串口参数，改为可以动态配置，增加灵活度