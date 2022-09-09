# timer_tacho

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程示范了baremetal环境中的timer_tacho功能使用。

- 本例程目前支持的demo包括使用timer和tacho两种。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在E2000上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- E2000D

对应的配置项是，

- CONFIG_TARGET_E2000D

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

#### 2.2.1 选择目标平台

- 以 E2000D C板为例


#### 2.2.2 选择特定配置

使能以下配置

- CONFIG_USE_TIMER，使能TIMER驱动组件
- CONFIG_USE_LETTER_SHELL，选择串口shell测试

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make build_all    编译目录下的项目工程
    8. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令,进行相关操作


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置

>配置成e2000s，对于其它平台，使用对应的默认配置，如e2000d `make load_e2000d_aarch32`
```
$ make load_e2000d_aarch32 
```

- 在host侧完成配置，选择使用Timer_Tacho模块。

```
$ make menuconfig
```
![Timer_Tacho配置](./fig/timer_tacho.png "timer_tacho.png")

- 在host侧完成构建

```
$ make clean boot
```

#### 2.3.2 下载过程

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

#### 2.4.1 timer定时器功能

- 初始化timer0控制器，e2000s上有38个Timer_Tacho控制器，以Timer0 单次计时模式为例
- 命令详细说明请输入 ` timer `

```
$ timer init 0 0 2000000
```

![timer0单次模式初始化](./fig/timer_once_init.png "timer_once_init.png")

- timer控制器开启计时

```
$ timer start
```

![timer0开启单次计时](./fig/timer_once_start.png "timer_once_start.png")

- timer0控制器初始化为循环计时模式

```
$ timer init 0 1 1000000
```

![timer0循环模式初始化](./fig/timer_cyc_init.png "timer_cyc_init.png")

- timer0控制器开启计时

```
$ timer start
```

![timer0开启循环计时](./fig/timer_cyc_start.png "timer_cyc_start.png")

- timer0控制器关闭以及去初始化

```
$ timer deinit
```

- timer 运行测试所有定时器

```
$ timer auto
```

![timer开启计时](./fig/timer_deinit.png "timer_deinit.png")

由于一直在循环计数，命令书写的过程出现偏移。

#### 2.4.2 tacho功能

可以使用方波发生器产生，我们使用的1KHz方波，接入pwm12_in

![tacho硬件](./fig/tacho_hdw.png "tacho_hdw.png")

- 获取风扇转速
- 中断的触发

```
$ tacho probe 12 1
$ tacho getrpm
```

- 获取转速

![tacho转速](./fig/tacho.png "tacho.png")

- 当pwm波形频率太高，高于或者低于设定的单位时间采样计数值时，触发中断。低速我们可以拔掉输入线，也可以触发中断。

![tacho中断](./fig/tacho_under.png "tacho_under.png")

- capture功能,脉冲计数，当达到设定值后，会触发中断，此例程中我们并未开放cmd操作设定值，可以在 ' #define CAPTURE_MAX 0x7f ' 进行更改，最高0x7f

```
$ tacho deinit
$ tacho probe 12 0
```

![cap中断](./fig/capture.png "capture.png")

- tacho 一键运行tacho和capture（读取会刷新计数值）

```
$ tacho auto
```

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br/>

- Q: 开启循环计数后关闭问题

- A: 由于交互工具发送接收在同一界面，所以造成书写的命令被掩盖，但是不影响执行效果。

- Q: tacho计数器值问题，以及超速低速中断问题

- A: 寄存器0x280**004的结果是前期设置采样周期内（测试配置20ms），采集到的上升沿或者下降沿（可配置）的个数，此处为采集到的pwm上升沿个数与设置的值做比对，具体可查阅tacho_example.c文件的实现。

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- v0.1.1  初次合入timer_tacho
- v0.1.2  解决初始化错误，支持多个tacho计数
- v0.1.3  解决一些错误，新增一键运行测试例程