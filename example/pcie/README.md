# PCIe测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本司D2000、FT2000/4 4 内置两个 PCIE 单元（PCI-E Unit，PEU），分别为 PEU0 和 PEU1。PCIE 接口支持 PCIE 3.0 规范,E2000 的 PCIe 控制器支持 PCIe3.0 规范，兼容 PCIe2.0 及 PCIe1.0

本测试基于PCIe控制器与PCIe转sata接口卡，验证了其初始化、枚举、获取配置空间以及通过配置空间配置相关设备的能力

本测试在 D2000 TEST 板与 E2000DS TESTB 板测试通过

### 1.1 枚举测试例程 (pcie_probe_example.c)
- E2000 的 PCIe 控制器支持 PCIe3.0 规范，兼容 PCIe2.0 及 PCIe1.0，支持如下特性： 
  1. 实现了 x4 模式、x2 模式、x1 模式： 
  2. 控制器支持 EP 和 RC 模式切换； 
  3. 控制器 c0 实现了 2 个 DMA engine； 
  4. 支持 SRIOV 功能； 
  5. 支持单个控制器的关断和掉电，PSU 下的 PCIe c1 控制器不支持掉电；
- 本例程测试PCIe是否能够识别并枚举出挂载设备

### 1.2 配置空间读取测试例程 (pcie_config_read_example.c)
- PCI设备具有独立的配置空间，我们可以读取配置空间获得设备的信息，也可以通过配置空间来配置设备，通过pci设备的id和配置空间的偏移地址， 软件可以来访问具体的寄存器
- 本例程测试PCIe是否能够正确读取给定设备的配置空间

### 1.3 配置空间写入测试例程 (pcie_config_write_example.c)
- 本例程会修改配置空间中某一个地址的内容（符合PCIe配置空间修改规则），由此测试PCIe是否通过配置空间配置设备

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- E2000D/Q Demo 板
- 串口线和串口上位机
- PCIe转data接口卡

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

以 TEST 板为例，在PCIe接口上插入PCIe转sata接口卡

![board_hardware_configuration](./figs/board_hardware_configuration.jpg)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell 组件，依赖 USE_LETTER_SHELL
- PCIe 组件，作为转接接口，依赖USE_PCIE

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

[参考 SDK 使用说明](https://gitee.com/phytium_embedded/phytium-standalone-sdk/blob/release/doc/reference/usr/usage.md)

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 枚举测试例程 (pcie_probe_example.c)
```
pcie probe_example
```
![pcie_probe_example_result](./figs/pcie_probe_example_result.png)

#### 2.4.2 配置空间读取测试例程 (pcie_config_read_example.c)
```
pcie config_read_example
```
![pcie_config_read_example_result](./figs/pcie_config_read_example_result.png)

#### 2.4.3 配置空间写入测试例程 (pcie_config_write_example.c)
```
pcie config_write_example
```
![pcie_config_write_example_result](./figs/pcie_config_write_example_result.png)

## 3 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />
- 对于不用开发板的不同PCIe接口，识别读取到的EP设备BDF信息可能不同

## 4 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />



