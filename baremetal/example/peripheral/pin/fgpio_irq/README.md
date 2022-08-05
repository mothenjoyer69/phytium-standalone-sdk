
# GPIO 电平设置和中断触发测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

GPIO(General-purpose input/output)，即通用型之输入输出，其引脚可以供使用者通过程序控制其输入、输出，常用于产生时钟，作为片选信号和模拟低速通信协议等场景。

FT2000/4和D2000提供两个 GPIO 模块，每个 GPIO 模块有 16 位接口，每8位一组，分别是A组和B组，GPIO可以控制外部IO的输入输出方向，作为输出时，内部寄存器的数据输出到片外，作为输入时，片外的数据被锁存在内部寄存器

本例程分为两个部分，第一部分是测试 GPIO 的基本功能，包括电平输出和电平输入，通过信号分析仪测量 GPIO 引脚的输出电平，通过改变输入电平测试 GPIO 电平输入功能；第二部分是通过一个 GPIO 引脚产生的信号触发另一个 GPIO 引脚的中断，中断触发的条件包括上升、下降沿和高低电平

以下事项需要注意

- 板上的 GPIO 引脚往往被设置了复用功能，使用前需要通过软件编程手册查阅复用设置
- E2000 的 GPIO 0 ~ 2 每个引脚都可以单独上报中断，有独立的中断号，GPIO 3 ~ 5 各个引脚的中断合并上报

## 2. E2000 上如何使用例程

### 2.1 硬件配置方法

本例程需要用到
- E2000 B测试板
- 杜邦线若干和面包板
- 信号分析器
- 目前支持E2000d 型号芯片

### 2.2 SDK配置方法

本例程需要的配置包括，
- FGPIO组件，用于控制 GPIO 引脚，依赖 USE_GPIO 和 ENABLE_FGPIO
- SHELL组件, 依赖 USE_LETTER_SHELL

- 本例子已经提供好如下的编译指令：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的 elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量

### 2.4 输出与实验现象

#### 2.4.1 初始化 GPIO，设置引脚输入输出方向

- 初始化 GPIO 2 和 GPIO 3
```
gpio init 2
gpio init 3
```

- 将 GPIO-3-A-4 和 GPIO-3-A-5 直连，前者作为输出，后者作为输入

- 其中 3-a-4 ,3代表 gpio3，a 代表gpio 中的a组 ，3 对应pin 的值

```
gpio pin-init 3-a-4 out
gpio pin-init 3-a-5 in
```

- 将 GPIO 2-A-12 和 GPIO 2-A-13 直连，前者作为输出，后者作为输入

```
gpio pin-init 2-a-4 out
gpio pin-init 2-a-5 in
```

![gpio init](./figs/e2000_gpio_init.png)

### 2.4.2 设置 GPIO 的输出电平

- 在E2000上，改变 GPIO-3-A-4 的输出电平，获取 GPIO-3-A-5 的输入电平

- pin-set 命令为pin 输出电平设置 ，hi 为高电平，lo 为电平

- pin-get 命令为pin 读取当前电平，如果输出 in high Success 则表示为高电平 ，如果输出 in low Success 则表示为低电平 

```
gpio pin-set 3-a-4 hi
gpio pin-get 3-a-5
gpio pin-set 3-a-4 lo
gpio pin-get 3-a-5
```

```
gpio pin-set 2-a-12 hi
gpio pin-get 2-a-13
gpio pin-set 2-a-12 lo
gpio pin-get 2-a-13
```

![gpio inout](./figs/e2000_gpio_inout.png)

### 2.4.3 触发 GPIO 输入中断

- 在E2000上，通过 GPIO-3-A-4 调制波形，可以触发 GPIO-3-A-5 的四种中断，分别是 0 = 下降沿中断，1 = 上升沿中断，2 = 低电平中断，3 = 高电平中断

- gpio irq-trigger  后接的第一个变量为 输出pin ，第二个变量为输入pin 

```
gpio irq-trigger 3-a-4 3-a-5 0
gpio irq-trigger 3-a-4 3-a-5 1
gpio irq-trigger 3-a-4 3-a-5 2
gpio irq-trigger 3-a-4 3-a-5 3
```

- 在E2000上，GPIO 0 ~ 2 每个引脚都可以单独上报中断，先初始化 GPIO 2-A-12 和 GPIO 2-A-13，作为

```
gpio irq-trigger 2-a-12 2-a-13 0
gpio irq-trigger 2-a-12 2-a-13 1
gpio irq-trigger 2-a-12 2-a-13 2
gpio irq-trigger 2-a-12 2-a-13 3
```

## 2. D2000 / FT2000/4 上如何使用例程 (暂时不支持)


><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程需要用到
- Phytium开发板（E2000/FT2000-4/D2000）
- 杜邦线若干和面包板
- 信号分析器

![connect](./figs/pin_connect.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- FGPIO组件，用于控制 GPIO 引脚，依赖 USE_GPIO 和 ENABLE_FGPIO
- SHELL组件, 依赖 USE_LETTER_SHELL

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 本例子已经提供好如下的编译指令：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的 elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 以下是实验涉及的所有命令

![cmd](./figs/gpio_cmd.png)

#### 2.4.1 初始化 GPIO，设置引脚复用

- 初始化 GPIO 0 和 GPIO 1
```
gpio init 0
gpio init 1
```

![init](./figs/init_gpio.png)

- 初始化引脚 GPIO-1-A-5，即 GPIO 1 模块 A 组 Port 的 5 号引脚，设置引脚方向为输出

```
gpio pin-init 1-a-5 out
```

![connect](./figs/gpio_dir_out.png)


### 2.4.2 设置 GPIO 的输出电平

- 控制 GPIO-1-A-5 的输出电平，通过信号分析器测量

![analyz_sig](./figs/analyz_sig.png)

```
gpio pin-set 1-a-5 hi
gpio pin-set 1-a-5 lo
```

- 通过改变输出电平，得到波形
![sig_gen](./figs/sig_gen.png)

![sig_cap](./figs/sig_cap.png)



## 2.4.3 获取 GPIO 的输入电平


- 将 GPIO-1-A-5 和 GPIO-0-A-0 直连，前者作为输出，后者作为输入

![connect](./figs/pin_connect.png)

```
gpio pin-init 1-a-5 out
gpio pin-init 0-a-0 in
```

- 改变 GPIO-1-A-5 的输出电平，获取 GPIO-0-A-0 的输入电平

```
gpio pin-set 1-a-5 hi
gpio pin-get 0-a-0
gpio pin-set 1-a-5 lo
gpio pin-get 0-a-0
```

![connect](./figs/gpio_inout.png)

## 2.4.4 触发 GPIO 中断

- 初始化 GPIO 0 和 GPIO 1
```
gpio init 0
gpio init 1
```

- 通过 GPIO-1-A-5 调制波形，可以触发 GPIO-0-A-0 的四种中断，分别是 0 = 下降沿中断，1 = 上升沿中断，2 = 低电平中断，3 = 高电平中断

```
gpio irq-trigger 1-a-5 0-a-0 0
gpio irq-trigger 1-a-5 0-a-0 1
gpio irq-trigger 1-a-5 0-a-0 2
gpio irq-trigger 1-a-5 0-a-0 3
```

![trig_irq](./figs/trig_irq.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.16 首次合入
v0.2.0  支持E2000


