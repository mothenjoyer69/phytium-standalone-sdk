# LIBMETAL 测试

!!!学习使用例程前，请先阅读《多元异构系统部署 V1.1》[《多元异构系统部署》](../../README.md)，熟悉AMP的基本概念和使用方法。!!!

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

1. 基于 开源libmetal项目

[libmetal网址](https://github.com/OpenAMP/libmetal)

2. 应用于本裸机sdk，多核共用内存的一种方式，了解更多可以参阅doc文档

[libmetal_doc手册](../../../../../doc/reference/cpu/libmetal.md)

1. 提供无锁内存共享 、内存原子操作、ipi 内存共享 、ipi中断通信时间、共享内存操作时间、吞吐量等6个示例（具体操作流程可在例程代码顶部说明获得）（ipi_waking_up_demo仅仅作为主核唤醒从核同步使用）

## 2. 如何使用例程

> `<font size="1">`描述开发平台准备，使用例程配置，构建和下载镜像的过程 `</font><br />`
>
> - 本例程采用多元异构系统部署的方式，具体使用说明参阅例程[多元异构系统部署](../../README.md)
> - 配置文件[amp_config](./amp_config.json)
> - 组合操作命令可以查阅[makefile](./makefile)

### 2.1 硬件配置方法

> `<font size="1">`哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）`</font><br />`

1. 准备D2000 TEST，FT2000/4 DSK，E2000D/Q DEMO，PD2308 DEMO，PD2408 TEST_A/TEST_B，PhytiumPi其中一块开发板
2. 将串口连接好电脑，波特率设为 115200-8-1-N

### 2.2 SDK配置方法

> `<font size="1">`依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）`</font><br />`

- 本例子已经提供好具体的编译指令，以下进行介绍:

  1. make menuconfig_apu      配置./apu_running 目录下的配置变量
  2. make menuconfig_rpu      配置./rpu_running 目录下的配置变量
  3. make backup_kconfig      如果对上述的项目配置修改后需要分别重新保存到默认配置目录中
  4. make clean               清理./下的编译结果
  5. make amp_make AMP_CONFIG=config[num] 将当前目录下的amp_config.json定义的配置项编译打包,config[num]为配置项的名称
- 具体使用方法为：
  6. 为了方便快速配置测试，本项目配置文件列举了10个默认配置项目，会同时加载apu、rpu的默认配置，然后使用make amp_make AMP_CONFIG=config[num] 命令进行对应soc的对应aarch编译
  - 在SDK\example\system\amp\libmetal_test\apu_running 目录下
  - make + 以上指令

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令 `</font><br />`

- 以E2000D为例：

通过amp_config.json我们可以看到config2，config3分别代表apu、rpu目录下的aarch64、aarch32配置项，输入：

```
make amp_make AMP_CONFIG=config2
```

然后进行编译,在目标目录下/mnt/d/tftpboot/生成 baremetal.elf 文件，如果您没有此路径，可自行使用packed_image.elf即可

#### boot 构建配置

在SDK\example\system\amp\libmetal_test目录下，当出现不同核心镜像配置项目冲突时可以更改

#### APU 构建配置

- 在SDK\example\system\amp\libmetal_test目录下，注意 Destination CPU communication id 与 RPU的镜像启动core id 也就是amp_config.json中配置匹配
- 如"path1":["./rpu_running",1,0,"pe2202_aarch64_demo_rpu.config"] RPU目录编译出的镜像被配置放在 core1 启动，Destination CPU communication id设置为1

```
make menuconfig_apu
```

![core0配置](../fig/core0配置.png)

- Share memory address set : 用于项目中共享内存
- Communication interruption number between multiple cores : 主核与从核使用的ipi中断号
- Priority of internuclear commucation interruption : ipi中断优先级
- Destination CPU communication id : ipi 通信 目标核id

#### RPU 构建配置

- 在SDK\example\system\amp\libmetal_test目录下，注意 Destination CPU communication id 与 APU的镜像启动core id 也就是amp_config.json中配置匹配
- 如"path0":["./apu_running",0,0,"pe2202_aarch64_demo_apu.config"] APU目录编译出的镜像被配置放在 core0 启动，Destination CPU communication id设置为0

```
make menuconfig_rpu
```

![core1配置](../fig/core1配置.png)

- Share memory address set : 用于项目中共享内存
- Communication interruption number between multiple cores : 主核与从核使用的ipi中断号
- Priority of internuclear commucation interruption : ipi中断优先级
- Destination CPU communication id : ipi 通信 目标核id

### 2.4 输出与实验现象

> `<font size="1">`描述输入输出情况，列出存在哪些输入，对应的输出是什么（建议附录相关现象图片）`</font><br />`

#### 操作步骤

1. 按照SDK根目录操作指引搭建好 tftp 环境，简单测试可直接跳到第5点完成配置
2. 分别在 ./apu_running ./rpu_running 目录下修改好需要的配置,如需要编译的cpu 位数、芯片型号，移植需要添加外设或者第三方库，都可在./apu_running ./rpu_running 目录下执行`make menuconfig`添加后`make backup_kconfig`，保存好配置到configs，方便脚本调用
3. 使用 `make amp_make AMP_CONFIG=config<num>`来调用对应的 amp_config.json 配置项 config[num]的内容,amp_config.json文件的编写可参考查阅具体例程
4. 执行 `make amp_make AMP_CONFIG=config2` 对两个目录的E2000D aarch64位工程进行编译，打包成组合镜像

```
    setenv ipaddr 192.168.4.20              
    setenv serverip 192.168.4.50            
    setenv gatewayip 192.168.4.1            
    tftpboot f0000000 baremetal.elf
    bootelf -p f0000000                     
```

![镜像](../fig/代码载入.png)

8. 程序内交互命令：

```
    libmetalapu                           /* 执行例子  */
```

![测试](../fig/运行图.png)

## 3. 如何解决问题 (Q&A)

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

## 4. 修改历史记录

> `<font size="1">`记录例程的重大修改记录，标明修改发生的版本号 `</font><br />`

- 2021-09-06 ：v0.1.0 初始化项目
- 2021-10-13 : v0.1.1 增加config 配置中heap 大小
- 2021-11-26 : 修改预加载方式
- 2023-03-22 ：新增E2000支持，修改部分bug，新增例程测试
- 2023-06-07 ：支持新框架启动运行
- 2023-08-07 : 更新新编译框架、新增默认配置项、一键配置soc
- 2024-03-19 ：使用多元异构系统部署框架构建
