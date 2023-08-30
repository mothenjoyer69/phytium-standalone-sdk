# PCIE 测试

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

本例程基于fpcie_ecam 与 fpciec 两个驱动模块进行设计，主要为了验证Phytium 系列芯片中pcie 中rc 与 ep 相关特性，具体测试特性如下：

1. 基于 Pci Function Configuration Register Space 的枚举功能 ，主要展示Pci 设备 ---- rc_enumerate_example.c
2. 基于Pcie 控制器 中rc、ep 通信的特性 ---- fpciec_rc_example.c 、fpciec_ep_example.c

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程 `</font><br />`
>
> - 具体的配置方案可以参考文档 doc/reference/usr/how_to_use.md

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

1. 准备两块E2000Q demo 板（全特性验证） 或 单块E2000D/E2000Q单板 （PCIE配置空间枚举特性验证）
2. 将串口连接好电脑，波特率设为 115200-8-1-N

### NOTE

    1. 其中rc_enumerate_example.c 可以由单板完成。fpciec_rc_example.c 、fpciec_ep_example.c 需要使用两块E2000Q demo 版实现，如果是其他两块不同类型的开发板，有可能出现部分测试提示失败，请使用者接口编程手册了解控制器具体特性，导致的测试失败。
    2. 由于我方SDK 并不支持通过软件直接将PCIE 控制器转换为EP 或者RC，如果开发者需要测试特定控制器模式的情况，请与我方支持人员进行沟通

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

- 在项目的根目录下 ,本例子已经提供好具体的编译指令，以下进行介绍:

  1. make load_e2000q_aarch32 将ep、rc 配置切换为e2000q demo 板下的配置,并支持aarch32 的执行状态
  2. make load_e2000q_aarch64 将ep、rc 配置切换为e2000q demo 板下的配置,并支持aarch64 的执行状态
  3. make clean               清除所有ep、rc 的编译过程对象
  4. make all                 编译ep、rc 子目录下的测试代码，生成执行镜像
- 在rc、ep 子目录下，开发者可以进一步进行功能的配置
  具体参考 doc/reference/usr/how_to_use.md 文档

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令 `</font><br />`

[参考 SDK 使用说明](https://gitee.com/phytium_embedded/phytium-standalone-sdk/blob/release/doc/reference/usr/usage.md)

### 2.4 例程介绍

- 本例程，分为ep 与 rc 的测试项目，具体如下表所示

| 测试例程名称         | 测试详情                                                        | 支持板卡              | 是否需要外接板卡                                                      |
| -------------------- | --------------------------------------------------------------- | --------------------- | --------------------------------------------------------------------- |
| rc_enumerate_example | 枚举bus 0 上所有设备                                            | E2000Q/E2000D demo 板 | 需要接PCI 设备卡或者使用<br />E2000 demo 板工作在<br />endpoint模式下 |
| fpciec_ep_example    | 基于工作在EP模式的PCIE 控制器上<br />测试EP模式下的多种应用场景 | E2000Q demo 板       | E2000Q demo 板工作在RC模式下                                          |
| fpciec_rc_example    | 基于工作在RC模式的PCIE 控制器上<br />测试RC模式下的多种应用场景 | E2000Q demo 板       | E2000Q demo 板工作在EP模式下                                          |

- fpciec_ep_example 例程中测试的函数实例含义如下表所示：

| 测试名称      | 测试内容                                                                                          | 支持开发板      | 例程使用的控制器 |
| ------------- | ------------------------------------------------------------------------------------------------- | --------------- | ---------------- |
| FPcieEpTest1  | EP 确认RC采用PIO 的方式<br />操作bar4 地址空间中的数据<br />是否生效                              | E2000Q demo 板 | PEU.C0           |
| FPcieEpTest4  | EP 确认RC采用IO的方式<br />操作EP map 的地址空间中的<br />数据是否生效                            | E2000Q demo 板 | PEU.C0           |
| FPcieEpTest6  | EP 通过DMA 读取的方式，<br />确认RC采用IO的方式操作EP map <br />的地址空间中的数据是否生效        | E2000Q demo 板 | PEU.C0           |
| FPcieEpTest7  | EP 确认RC 通过DMA的方式写入<br />bar4 空间中的数据是否生效                                        | E2000Q demo 板 | PEU.C0           |
| FPcieRcTest9  | EP 确认RC 通过DMA 中断的方式写入<br />bar4 空间中的数据是否生效                                   | E2000Q demo 板 | PEU.C0           |
| FPcieEpTest12 | EP 通过DMA 中断的读取方式，确认<br />确认RC采用IO的方式操作EP map<br />的地址空间中的数据是否生效 | E2000Q demo 板 | PEU.C0           |

- fpciec_rc_example 例程中测试的函数实例含义如下表所示：

| 测试名称      | 测试内容                                                                                    | 支持开发板      | 例程使用的控制器 |
| ------------- | ------------------------------------------------------------------------------------------- | --------------- | ---------------- |
| FPcieRcTest2  | RC 确认EP采用PIO 的方式<br />操作bar4 地址空间中的数据<br />是否生效                        | E2000Q demo 板 | PEU.C0           |
| FPcieRcTest3  | RC 确认EP采用IO的方式<br />操作EP map 的地址空间中的<br />数据是否生效                     | E2000Q demo 板  | PEU.C0           |
| FPcieRcTest5  | RC 确认EP采用DMA的方式操作EP map<br />的地址空间中的数据是否生效                            | E2000Q demo 板  | PEU.C0           |
| FPcieRcTest8  | RC 通过DMA读取bar4 中的数据<br />确认EP 通过io的方式写入<br />bar4 空间中的数据是否生效     | E2000Q demo 板  | PEU.C0           |
| FPcieRcTest10 | RC 通过DMA中断读取bar4 中的数据<br />确认EP 通过io的方式写入<br />bar4 空间中的数据是否生效 | E2000Q demo 板  | PEU.C0           |
| FPcieRcTest11 | RC 确认 EP通过DMA 中断方式写入<br />map 的地址空间中的数据是否生效                          | E2000Q demo 板  | PEU.C0           |

### 2.5 输出与实验现象

`<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

### 2.5.1 枚举测试（rc_enumerate_example.c）

- 将需要要测试的PCIE 设备插入至PCIE slot 中
- 编译rc 目录下的镜像实例

输入 "pcie enum_test"  得到以下结果

![1691465092833](image/README/1691465092833.png)

### 2.5.2 RC EP 特性测试（fpciec_ep_example.c 、fpciec_ep_example.c）

当使用此例程时，需要使用PCIE 外置电缆将将两块开发板连接起来，具体连接方式如下图所示：

![1692092671392](image/README/1692092671392.png)


- 在当前根目录下，根据 2.2 SDK配置方法 中选择需要测试的配置，然后进行编译
- 将编译之后的结果，分别烧录至EP 与 RC 的开发版中
- 在 EP 开发板进行程序之后，输入以下内容

“pcie ep_test"

- 在 RC 开发板进行程序之后，输入以下内容

“pcie rc_test"

- ep 的实验结果如下所示：

![1691465332588](image/README/1691465332588.png)

rc 的实验结果如下所示：

![1691465364285](image/README/1691465364285.png)

## 3. 如何解决问题 (Q&A)

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`

- 2023-08-08 ：v0.1.0 初始化项目
