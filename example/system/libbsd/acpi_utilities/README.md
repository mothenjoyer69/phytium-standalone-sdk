# ACPI 功能测试

## 1. 例程介绍

> 介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

ACPI（Advanced Configuration and Power Interface，高级配置与电源接口）是一种开放的硬件和操作系统之间的接口规范, 本例程示范了部分 ACPI 功能，包括
- 通过 ACPI CPPC 驱动调节和获取 CPU 核心运行频率
- 通过 ACPI TZ 驱动获取 CPU 实时温度

- 此例程已在 PD2308 Demo 板上完成测试，必须参考[UEFI裸机引导启动方法](../../../../doc/reference/usr/use_in_uefi.md)使用 UEFI 固件启动、引导启动裸机镜像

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

- 引导启动裸机镜像后，可以看到 LibBSD ACPI 系统启动信息，包括驱动模块的加载，ACPI 表信息，以及自动初始化 ACPI 表描述设备的驱动，这部分代码移植自 FreeBSD, 还有 CPU 信息识别、CPU 调频信息和温度信息，这部分代码移植自 NetBSD

![acpi_boot1](./figs/acpi_boot1.png)

![acpi_boot2](./figs/acpi_boot2.png)

- 输入下面命令可以修改 CPU0 的主频，然后获取实时主频

> CPU 调频存在阶梯，不是范围内的所有频率都可调，不过固件会选择一个最接近的支持频率运行 CPU

```
acpi cpu_freqency_get_example
acpi cpu_freqency_set_example 625
acpi cpu_freqency_get_example
acpi cpu_freqency_set_example 1000
acpi cpu_freqency_get_example
acpi cpu_freqency_set_example 2500
acpi cpu_freqency_get_example
```

![acpi_cpu_freq](./figs/acpi_cpu_freq.png)

- 输入下面命令，获取当前 CPU 温度

```
acpi cpu_tempature_example
```

![acpi_cpu_temp](./figs/acpi_cpu_temp.png)

## 3. 如何解决问题

> 主要记录使用例程中可能会遇到的问题，给出相应的解决方案 

## 4. 修改历史记录

> 记录例程的重大修改记录，标明修改发生的版本号 