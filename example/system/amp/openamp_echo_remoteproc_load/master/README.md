# OpenAMP echo remoteproc load example

!!!学习使用例程前，请先阅读《多元异构系统部署 V1.1》[《多元异构系统部署》](../../README.md)，熟悉AMP的基本概念和使用方法。!!!

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

- 本例程演示了如何使用openamp库生命周期管理，由openamp主核动态加载多个从核镜像文件,并且可以发生命令控制从核关闭后重新启动。也演示了如何在远程处理器上运行OpenAMP echo示例。

- 关于openamp的介绍，请参考openamp官方文档以及openamp例程的readme文件介绍。

### 例程目录结构

- master介绍：作为交互管理的核心，主要进行shell命令的解析交互，也承担一部分的任务反馈功能，主要是进行core的加载、关闭、状态查询、通信控制等。
- slave[num]介绍：作为openamp从核例程，主要进行消息交互收发、任务处理等。
- 核心的分配以及架构参考amp_config.json文件
- common目录下为公共配置文件，方便主核和从核共用，也方便了解使用的资源以及修改配置。
- 创建流程以及参考文档

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程 `</font><br />`

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

1. 准备D2000 TEST，FT2000/4 DSK，E2000D/Q DEMO，PD2308 DEMO，PD2408 TEST_A/TEST_B，PhytiumPi其中一块开发板
2. 将串口连接好电脑，波特率设为 115200-8-1-N

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

> 注：单个例程编译指令参考外设例程文档介绍

- 本例子已经提供好具体的编译指令，以下进行介绍(快速测试，使用默认部署请看2.4)：

  1. make amp_make AMP_CONFIG=config[num] 将当前目录下的amp_config.json定义的配置项编译打包,config[num]为配置项的名称
- 具体使用方法为：
  2. 为了方便快速配置测试，本项目配置文件列举了8个默认配置项目，会同时加载apu、rpu的默认配置，然后使用make amp_make AMP_CONFIG=config[num] 命令进行对应soc的对应aarch编译

- 具体使用方法为：

  - 在 /example/system/amp/openamp_echo_remoteproc_load/master 下
  - 执行以上指令

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令 `</font><br />`

- 编译指令：` make amp_make AMP_CONFIG=config[num] `
- 其中参考`amp_config.json` 文件，根据config[num]为配置项的名称，选择的自己soc对应的配置项名称。

#### 保存配置项

- 因为多核采用的是脚本自动寻找 `amp_config.json` 文件描述的工程目录，加载配置好的配置项（在目标路径的 configs 目录下），进行编译。所以，需要先保存修改好的配置项到默认配置目录中，输入：` make backupkconfig `，可以同时将两个修改好的配置项保存到默认配置目录中，修改一个也可以执行此命令。

- 可以单个进入子工程目录中，先单个调试完工程后再组合编译（遇到启动问题，推荐此构建方式排查调试多核启动问题）（注意：aarch32模式单个调试启动需要打开CONFIG_USE_AARCH64_L1_TO_AARCH32）。

> aarch32需要注意的点

![USE_AARCH64_L1_TO_AARCH32](./fig/OpenAMPConfig0.png)

- 单工程中使用`make backupconfig`保存调试好的AARCH32配置到默认配置，别忘了在工程中关闭CONFIG_USE_AARCH64_L1_TO_AARCH32，否则会导致启动失败。
- 注意：多元异构系统部署启动中，各个子工程都不需要打开（可以看工程的configs目录下凡是aarch32的配置都没打开），否则会导致启动失败，因为bootstrap启动阶段已经做了此转换操作。

#### 编译

- 输入 `make clean` 清理 `./` 下的编译结果
- 编译指令：` make amp_make AMP_CONFIG=config[num] `
- 其中，config[num]为配置项的名称，如上述步骤中选择的配置项名称。

### 2.4 输出与实验现象

> `<font size="1">`描述输入输出情况，列出存在哪些输入，对应的输出是什么（建议附录相关现象图片）`</font><br />`

#### aarch64 裸跑程序测试 （裸机间）

以PHYTIUMPI为例

- 1. 在编译环境下，切换至 phytium-standalone-sdk/example/system/amp/openamp_echo_remoteproc_load/master 目录

- 1.1 输入` make clean ` 清理 `./` 下的编译结果
- 1.2 输入` make amp_make AMP_CONFIG=config0 ` 编译config0配置项代码，并且生成对应的elf 文件

- 2. 使用串口连接PHYTIUMPI开发板 ，并且打开串口终端工具

- 2.1 复位开发板之后，将PHYTIUMPI开发板的网络与tftp 服务器在同一局域网中
- 2.2  在板子串口终端工具下输入以下命令

```
   setenv ipaddr 192.168.4.20
   setenv serverip 192.168.4.50
   setenv gatewayip 192.168.4.1
   tftpboot f0000000 baremetal.elf
   bootelf -p f0000000       
```

- 2.3 会显示如下内容

![PHYTIUMPI_aarch64_openamp_startup](./fig/PHYTIUMPI_aarch64_openamp_startup.png)

- 2.4 输入 'openamp' 运行openamp 命令程序示例,结果显示为:

![20240618200650](./fig/20240618200650.png)

- 运行`openamp start0`可以启动核心0，`openamp exit0`可以关闭核心0

![20240618201641](./fig/20240618201641.png)

- 其中 "Test Results:Error count =" 表示通信过程中出现错误的次数

![20240618201754](./fig/20240618201754.png)

#### aarch32 裸跑程序测试 （裸机间）

以PHYTIUMPI为例

- 1. 在编译环境下，切换至 phytium-standalone-sdk/example/system/amp/openamp_echo_remoteproc_load/master 目录

- 1.1 输入` make clean ` 清理 `./` 下的编译结果
- 1.2 输入` make amp_make AMP_CONFIG=config1 ` 编译config0配置项代码，并且生成对应的elf 文件

- 2. 使用串口连接PHYTIUMPI开发板 ，并且打开串口终端工具

- 2.1 复位开发板之后，将PHYTIUMPI开发板的网络与tftp 服务器在同一局域网中
- 2.2  在板子串口终端工具下输入以下命令

```
   setenv ipaddr 192.168.4.20
   setenv serverip 192.168.4.50
   setenv gatewayip 192.168.4.1
   tftpboot f0000000 baremetal.elf
   bootelf -p f0000000       
```

- 2.3 会显示如下内容

![PHYTIUMPI_aarch32_openamp_startup](./fig/PHYTIUMPI_aarch32_openamp_startup.png)

- 2.4 输入 'openamp' 运行openamp 命令程序示例,结果显示为:

![20240618202610](./fig/20240618202610.png)

- 运行`openamp start0`可以启动核心0，`openamp exit0`可以关闭核心0

![20240618202726](./fig/20240618202726.png)

- 其中 "Test Results:Error count =" 表示通信过程中出现错误的次数

![20240618202758](./fig/20240618202758.png)

## 3. 如何解决问题 (Q&A)

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`

- 2024-06-18 ：v0.1.0 初始化项目
