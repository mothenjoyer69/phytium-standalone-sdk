# FDT (设备树) 功能测试

## 1. 例程介绍

> 介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

设备树 (Device Tree)的作用就是描述一个硬件平台的硬件资源，一般描述那些不能动态探测到的设备，本例程示范了使用设备树部分功能，包括
- 在设备树中查找指定的设备节点
- 通过 ofwdump 打印设备树的详细信息
- 通过设备树的配置信息完成裸跑看门狗驱动的初始化和运行

- 此例程已在 PD2308 Demo 板上完成测试

## 2. 如何使用例程

> 描述开发平台准备，使用例程配置，构建和下载镜像的过程

本例程需要以下硬件，

- 准备 PD2308 DEMO 其中一块开发板

### 2.1 硬件配置方法

> 哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）

### 2.2 SDK配置方法

> 依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）

使能例程所需的配置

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

> 描述构建、烧录下载镜像的过程，列出相关的命令 

- 在host侧完成配置

> 配置成 PD2308，对于其它平台，使用对应的默认配置，如:

```
$ make load_kconfig LOAD_CONFIG_NAME=pd2308_aarch64_demo_fdt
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

> 描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）

#### 2.4.1 PD2308

- 运行下面的命令，运行 LibBSD/FDT 框架支持的看门狗（watchdog）例程，watchdog 驱动注册在 LibBSD 驱动框架中，设备初始化信息通过设备树获取

> 主要演示 LibBSD 驱动框架支持 FDT 设备驱动的方法，具体现象和功能和例程 wdt/wdt_intr_example.c 一致

```
fdt run_fdt_wdt_example
```

![fdt_wdt](./figs/fdt_wdt.png)

- 运行下面的命令运行移植的 FreeBSD [ofwdump 命令]()，显示设备树的详细信息

> 主要演示 LibBSD 中获取详细设备树的方法

```
fdt bsd_ofwdump_example
```

![ofwdump](./figs/ofwdump.png)

- 输入下面命令在设备树中寻找 watchdog 设备的配置信息

> 主要演示不通过 LibBSD 接口，而是通过 LibFDT 底层接口访问设备树的方法

```
fdt dump_fdt_wdt_info_example
```

![fdtdump](./figs/fdtdump.png)

## 3. 如何解决问题

> 主要记录使用例程中可能会遇到的问题，给出相应的解决方案 

## 4. 修改历史记录

> 记录例程的重大修改记录，标明修改发生的版本号 