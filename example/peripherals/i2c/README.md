# i2c 传输测试

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

本例程包含ds1339芯片的RTC功能测试，以及I2C主从（Master-Slave）通信测试。

RTC功能测试，仅支持E2000Q/D的Demo板，使用MIO模拟I2C功能，包括使用时间设置函数设置RTC初始时间，读取RTC时间的操作。

I2C主从（Master-Slave）通信测试，支持firefly和pd2308 demo板，主机侧负责发起I2C数据读写，此例程中master端仅采用poll模式去读写操作，从机侧模拟eeprom，负责响应I2C数据读写，采用中断响应方式，从机侧实现了一个虚拟的EEPROM缓冲区，模拟主机侧写入和读取数据的过程。firefly板卡的I2C主机和从机均由MIO模拟I2C实现。而使用PD2308板卡时主从机由I2C控制器实现。

在驱动中，支持三种传输模式，频率可编程调节：标准模式(100Kb/s)；快速模式(400Kb/s)；高速模式(1Mb/s)；用户使用时可根据需要自行更改speed_rate，例程默认使用标准模式。

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程 `</font><br />`

### 2.1本例程需要用到

- E2000Q/D的Demo板
- firefly开发板（PHYTIUMPI系列）
- PD2308 Demo板

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

本例程支持的硬件平台包括

- E2000 demo板测试 ds1339_rtc.c #define DS_1339_MIO FMIO9_ID 方可使用

![hardware](./fig/hw_i2c_demo.jpg "hw_demo.png")

- firefly开发板进行主从机测试，J1接线图， 请按照下图,将PIN_3与PIN_8引脚相连，PIN_5与PIN_10引脚相连

![firefly](fig/hw_i2c_pi.png "hw_i2c_pi.png")

如需使用其他控制器测试，可参考下表进行连接，修改 `i2c_master_slave_example.c`，`MASTER_MIO`和 `SLAVE_MIO`即可

| **引脚** | **控制器与通道** |
| :------------: | :--------------------- |
|    J1 PIN_3    | MIO1  I2C_SDA          |
|    J1 PIN_5    | MIO1  I2C_SCL          |
|    J1 PIN_8    | MIO2  I2C_SDA          |
|   J1 PIN_10   | MIO2  I2C_SCL          |
|   J1 PIN_27   | MIO8  I2C_SDA          |
|   J1 PIN_28   | MIO8  I2C_SCL          |
|   J1 PIN_16   | MIO10 I2C_SDA          |
|   J1 PIN_11   | MIO10 I2C_SCL          |
|    J2 PIN_4    | MIO0  I2C_SDA          |
|    J2 PIN_2    | MIO0  I2C_SCL          |

E2000D对应的配置项是：

- CONFIG_TARGET_E2000D

E2000Q对应的配置项是：

- CONFIG_TARGET_E2000Q

PHYTIUMPI对应的配置项是：

- CONFIG_TARGET_PHYTIUMPI

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

本例程需要，

- 使能FI2C
- 使能Letter Shell
- 使能FMIO

对应的配置项是，

- Use FI2C
- Use FMIO
- Use Letter Shell
- 本例子已经提供好具体的编译指令，以下进行介绍：

  1. make 将目录下的工程进行编译
  2. make clean  将目录下的工程进行清理
  3. make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
  4. make list_kconfig 当前工程支持哪些配置文件
  5. make load_kconfig LOAD_CONFIG_NAME=`<kconfig configuration files>`  将预设配置加载至工程中
  6. make menuconfig   配置目录下的参数变量
  7. make backup_kconfig 将目录下的sdkconfig 备份到./configs下
- 具体使用方法为：

  - 在当前目录下
  - 执行以上指令

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令 `</font><br />`

- 在host侧完成配置

> 配置成E2000D，对于其它平台，使用对应的默认配置，如E2000d 32位:

```
$ make load_kconfig LOAD_CONFIG_NAME=e2000d_aarch32_demo_i2c
```

- 在host侧完成构建

```
$ make clean image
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

> `<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

| 命令            | 适用板卡                    |
| --------------- | --------------------------- |
| i2c rtc_example | E2000Q ，E2000D             |
| i2c ms_example  | phytiumpi(firefly) ，PD2308 |

注：请仔细查看例程中所定义的板卡型号，命令与板卡请确认适配。例如：在firefly板卡中无rtc，则使用i2c rtc_example时，可能出现卡死或运行不正确的现象。

- 使用E2000 demo板测试时，使用命令：

```
i2c rtc_example
```

![一键运行](./fig/rtc_auto.png "rtc_auto.png")

- 当使用firefly开发板时，可以使用mio——i2c主从模式

```
i2c ms_example
```

![一键运行](./fig/ms_example.png "ms_example.png")

i2c 速率设置为1M时，实测读写速率：![1M](fig/speed_rate_1M.png)
i2c 速率设置为400k时，实测读写速率：![400k](fig/speed_rate_400k.png)
i2c 速率设置为100k时，实测读写速率：![100k](fig/speed_rate_100k.png)

注：在使用i2c 例程中，因外部元器件或测量工具影响，可能导致读写速率存在一定偏差

## 3. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`

v0.1.0  初次合入i2cexample
v0.1.1  io复用接口变更
v0.1.2  增加对firefly开发板的支持，新编译框架的支持
v0.1.3  增加对PD2308 demo板的支持
v0.1.4  增加对高速模式1M传输速率的支持
