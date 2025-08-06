# ACPI 设备测试

## 1. 例程介绍

> 介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

ACPI（Advanced Configuration and Power Interface，高级配置与电源接口）是一种开放的硬件和操作系统之间的接口规范, 本例程示范了部分 ACPI 功能，包括
- 在 ACPI DSDT 表中查找指定设备节点
- 通过 acpidump 显示 ACPI 表的详细信息
- 通过 ACPI 表的配置信息完成裸跑看门狗驱动的初始化和运行

- 此例程已在 PD2308 Demo 板上完成测试，必须参考[UEFI裸机引导启动方法](../../../../doc/reference/usr/use_in_uefi.md)使用 UEFI 固件启动，引导启动裸机镜像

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
$ make load_kconfig LOAD_CONFIG_NAME=pd2308_aarch64_demo_acpi
```

- 在host侧完成构建

```
$ make image
```

- host侧设置重启host侧tftp服务器

```
sudo service tftpd-hpa restart
```

- UEFI 环境开发板使用例程介绍中说明的方法引导启动

### 2.4 输出与实验现象

> 描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）

#### 2.4.1 PD2308

- 引导启动裸机镜像后，输入下面命令可以运行 LibBSD/ACPI 框架支持的看门狗（watchdog）例程，watchdog 驱动注册在 LibBSD 驱动框架中，设备初始化信息通过 ACPI 表获取

> 主要演示 LibBSD 驱动框架支持 ACPI 设备驱动的方法，具体现象和功能和例程 wdt/wdt_intr_example.c 一致

```
acpi run_acpi_wdt_example
```

![acpi_wdt](./figs/acpi_wdt.png)

- 输入下面的命令运行移植的 FreeBSD [acpidump 命令](https://man.freebsd.org/cgi/man.cgi?acpidump(8))，显示 ACPI 表的详细信息

> 主要演示 LibBSD 中获取详细 ACPI 信息的方法

```
acpi bsd_acpi_dump_example
```

![acpi_dump](./figs/acpi_dump.png)

- 输入下面命令遍历通过 ACPICA 框架接口寻找 acpi_table_display_example.c dev_hid[] 数组中提供的设备类型，并打印 ACPI 表中提供的设备信息

> 主要演示不通过 LibBSD 接口，而是通过 ACPICA 底层接口访问 ACPI 表的方法

```
acpi walk_through_device_example
```

![acpica_walk_through](./figs/acpica_walk_through.png)

## 3. 如何解决问题

> 主要记录使用例程中可能会遇到的问题，给出相应的解决方案 

## 4. 修改历史记录

> 记录例程的重大修改记录，标明修改发生的版本号 