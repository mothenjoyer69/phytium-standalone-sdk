# 基于GPIO的延时接口测试

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

本例程基于GPIO，观测下列延时接口的精确度。

- u32 fsleep_seconds(u32 seconds); /* 按秒延迟 */
- u32 fsleep_millisec(u32 mseconds); /* 按毫秒延迟 */
- u32 fsleep_microsec(u32 useconds); /* 按微秒延迟 */


测试原理：操作GPIO寄存器更改GPIO输出引脚的电平。

- 将GPIO输出引脚的电平设置为高/低电平。使用延时接口延时一段时间后，立刻把GPIO输出引脚电平设为低/高电平。

- 通过逻辑分析仪/示波器观测因系统延时带来的高/低电平时间。

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程 `</font><br />`

本例程需要以下硬件，

- 准备E2000D/Q DEMO，PD2408 TEST_A/TEST_B，PhytiumPi其中一块开发板
- 串口线和串口上位机
- 逻辑分析仪或示波器（建议使用示波器更加准确）

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

#### 2.1.1 E2000D/Q Demo板

将GPIO4_12引脚连接到逻辑分析仪，逻辑分析仪接地。

![Alt text](./fig/e2000d.jpg)


#### 2.1.2 PhytiumPi

将GPIO4-13引脚接到逻辑分析仪。逻辑分析仪接地。

![Alt text](./fig/phytiumpi.png)

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`



使能例程所需的配置

- FGPIO组件，用于控制 GPIO 引脚，依赖 USE_GPIO 和 ENABLE_FGPIO

- SHELL组件, 依赖 USE_LETTER_SHELL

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
$ make load_kconfig LOAD_CONFIG_NAME=pe2202_aarch32_demo_delay_test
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

> `<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

下面三个延时接口的测试结果：

fsleep_seconds(1)：

``````
 delay_test seconds
``````


![Alt text](./fig/result1.jpg)


fsleep_millisec(1)：

``````
 delay_test msec
``````

![Alt text](./fig/result2.jpg)

fsleep_microsec(1)：

``````
 delay_test usec
``````


![Alt text](./fig/result3.jpg)

[注：] GPIO翻转需要耗费240ns左右，见下图。因此在测量fsleep_microsec(1)耗时为1us+0.24us。（由于示波器量程问题，s和ms级别的测量无法体现）。

GPIO翻转耗时：
``````
delay_test gpio_reverse
``````

![Alt text](./fig/result4.jpg)


## 3. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`
