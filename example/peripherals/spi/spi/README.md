# SPI 测试例程

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

注：参考例程在E2000D/Q Demo开发板上实现，该开发板引出了SPI-2引脚，若开发板没有引出SPI接口，可以采用SPI测试模式进行测试，不需要进行连线操作。通过修改宏定义 EN_TEST 进行模式切换(TRUE: 测试模式，无需接线； FALSE:需要连接spi tx和rx引脚)。

spim 轮询模式回环测试例程 (spim_polled_loopback_mode_example.c)
- 初始化spi基本配置，配置单次收发数据宽度为1字节(8bit)
- 配置传输数据长度为32，开始回环数据收发
- 对比收发数据是否相同
- 去初始化spi

spim 中断模式回环测试例程 (spim_intr_loopback_mode_example.c)
- 初始化spi基本配置，配置单次收发数据宽度为2字节(16bit)
- 配置传输数据长度为32，开始回环数据收发
- 对比收发数据是否相同
- 去初始化spi


spim flash读取id测试例程 (spim_flash_example.c)
- 使用spi对flash发送读取id的指令
- 使用spi接收flash返回的信号

spim中断触发测试（spim_intr_trigger_test.c）
- tx_fifo为空时，触发发送FIFO空中断。
- 接收fifo为空时，尝试读取rx_fifo中数据，触发接收下溢中断。
- rx_fifo中的数据等于接收阈值（RX_THRESHOLD）+1时，触发接收满中断。
- 当rx_fifo中的有效数据等于接收队列深度时，再往rx_fifo中填数据，将触发接收上溢中断。
- 当tx_fifo中的有效数据等于发送队列深度时，，继续往tx_fifo中写数据，，将触发发送上溢中断。



## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，
- E2000D/Q Demo，FT2000/4，D2000
- 串口线和串口上位机

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />
- 本例程在 E2000 Q Demo 板上完成测试，测试使用 SPI-2，对于轮询模式回环测试例程与中断模式回环测试例程，测试前需要按照下图连接SPI-2的RX脚和TX脚
- CPU_IO(J30),SPI-2的RX对应5号引脚，TX对应9号引脚
![spi2_pin_connect](./fig/spi2_pin_connect.jpg)        ![e2000_demo_spi2_pin](./fig/e2000_demo_spi2_pin.png)

- 对于 flash读取id测试例程，需要外接flash，VCC接P1V8或P3V3，建议从P1V8开始尝试，使用用例测试后，flash没有反应再连接P3V3，J30引脚组内侧第3号到第6号引脚分别为：SPI2_RXD、SPI2_CSN0、SPI2_TXD、SPI2_SCLK
![e2000demo_flash](./fig/e2000demo_flash.jpg)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />
使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- SPI组件，依赖CONFIG_USE_SATA

对应的配置项是，
- Use FSPIM
- Use FDDMA (仅E2000D/Q)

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

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置

>配置成E2000D，对于其它平台，使用对应的默认配置，如E2000d 32位:
```
$ make load_kconfig LOAD_CONFIG_NAME=pe2202_aarch32_demo_spi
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

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 spim 轮询模式回环测试例程
```
$ spim poll
```

![Alt text](./fig/spim_poll.png)

#### 2.4.2 spim 中断模式回环测试例程
```
$ spim intr
```
![Alt text](./fig/spim_intr.png)

#### 2.4.3 spim flash读取id测试例程
```
$ spim flash
```
![spim_intr](./fig/flash_example.png)


#### 2.4.4 spim 压力测试测试例程
```
$ spim pressure_test
```
![Alt text](./fig/pressure_test.png)



#### 2.4.5 spim 中断触发测试例程

```
$ spim intr_trigger_test
```

![Alt text](./fig/intr_trigger.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />
 

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />



