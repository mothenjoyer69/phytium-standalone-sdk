<!--
 * @Author: happy_zzg 532583058@.qq.com
 * @Date: 2022-09-30 16:54:07
 * @LastEditors: happy_zzg 532583058@.qq.com
 * @LastEditTime: 2022-10-19 10:29:30
 * @FilePath: \phytium-standalone-spwm2209\baremetal\example\peripheral\pin\fgpio_sw_pwm\README.md
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
-->
# 基于GPIO的软件PWM实验

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

脉宽调制(PWM)是指用微处理器的数字输出来对模拟电路进行控制，是一种对模拟信号电平进行数字编码的方法。只要带宽足够，任何模拟值都可以使用PWM进行编码。

在FT2000-4/D2000/E2000开发板上，可以通过对GPIO编程来实现PWM, PWM信号可以用来表示模拟信号，实现对LED、电机、风扇等的控制

本例程主要演示利用GPIO输出两路互补 PWM 信号的过程，用两路GPIO，控制输出信号的占空比从 2% 到 98%，再从 98% 到 2% 变化，通过信号分析器或者示波器可以观察实验现象

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

以下事项需要注意

- 板上的 GPIO 引脚往往被设置了复用功能，使用前需要通过软件编程手册查阅复用设置
- E2000 的 GPIO 0 ~ 2 每个引脚都可以单独上报中断，有独立的中断号，GPIO 3 ~ 5 各个引脚的中断合并上报
- 您可以参考下图中红框部分的插线位置，分别是SGPIO的SLOAD与SOUT引脚

本例程在E2000平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境:
- E2000 DS 开发板
- Logic 信号分析器
- 杜邦线若干

![connection](./fig/connect.jpg)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- FGPIO组件，用于控制 GPIO 引脚，依赖 USE_GPIO 和 ENABLE_FGPIO
- SHELL组件, 依赖 USE_LETTER_SHELL

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 本例子已经提供好如下的编译指令：
    1. make  将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的 elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit E2000 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit E2000 下的配置加载至工程中
    6. make menuconfig  配置目录下的参数变量

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 初始化 SW-PWM

- 选择 GPIO-3-A-8, GPIO-3-A-9 作为 PWM 输出引脚
```
sw_pwm output_init 3 a 8 3 a 9
```
![init](./fig/output_init.png)

- 检测 GPIO-3-A-8, GPIO-3-A-9 的输出电平，通过信号分析器测量

#### 2.4.2 输出不同配置的 PWM 波形

- 输出频率为200 Hz的PWM波形20个，一路PWM占空比为30%，另一类PWM占空比为70%
```
sw_pwm make 30 200 5
```
![pwm_para](./fig/make_para.png)
![pwm_200hz](./fig/E2000_PWM.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.16 首次合入



