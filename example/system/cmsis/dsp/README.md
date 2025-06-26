# CMSIS DSP 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />
[CMSIS DSP 软件库](https://github.com/ARM-software/CMSIS-DSP/tree/main)，这是一套用于基于 Cortex-A 和 Cortex-M 处理器的设备的常见信号处理函数。该库分为多个函数，每个函数涵盖一个特定类别。该库提供了针对不同核心优化的计算内核，并且在支持Neon扩展时，大多数函数都使用向量化的版本。CMSIS DSP库该库通常具有用于操作8位整数、16位整数、32位整数和32位浮点值的单独函数。
- 基本数学运算函数：BasicMathFunctions
- 快速数学运算函数：FastMathFunctions
- 复杂数学运算函数：ComplexMathFunctions
- 滤波器函数：FilteringFunctions
- 矩阵函数：MatrixFunctions
- 数学变换型函数：TransformFunctions
- 马达控制函数：ControllerFunctions
- 统计型函数：StatisticsFunctions
- 支持型函数：SupportFunctions
- 支持向量机函数 (SVM)：SVMFunctions
- 贝叶斯分类器函数：BayesFunctions
- 四元数数学函数：QuaternionMathFunctions
- 插值函数：InterpolationFunctions
- 距离函数：DistanceFunctions
- 窗口函数：WindowFunctions

- 该例程中分别对贝叶斯函数、矩阵计算、卷积计算、点积计算、傅里叶变换、FIR滤波、图形均衡器、线性插值、线性方程、信号处理系统、马达控制、向量机、浮点数输入数组的方差计算等功能进行了测试，并返回测试结果。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- 准备D2000 TEST，FT2000/4 DSK，E2000D/Q DEMO，PD2308 DEMO，PD2408 TEST_A/TEST_B，PhytiumPi，PS2316其中一块开发板
- 串口线和串口上位机

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

使能例程所需的配置

- Letter Shell组件，依赖 USE_LETTER_SHELL
- CMSIS-DSP组件，依赖CONFIG_USE_CMSIS_DSP

对应的配置项是，

- Use CMSIS DSP

- 本例子已经提供好具体的编译指令，以下进行介绍：

  1. make all 将目录下的工程进行编译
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
$ make load_kconfig LOAD_CONFIG_NAME=pe2202_aarch32_demo_cmsis_dsp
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

#### 2.4.1 CMSIS_DSP 测试例程

```
$ cmsis_dsp test
```
![cmsis_dsp_test](./fig/cmsis_dsp_test.png)

## 3. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`


