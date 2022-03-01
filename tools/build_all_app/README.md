# 批量构建工具

## 1. 工具介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本工具用于测试所有例程在支持平台和执行模式下可以通过编译，同时为集成测试实现便捷的镜像构建过程

本工具会执行以下操作
- 扫描所有的例程，加载例程中各平台的默认配置
- 编译例程中的`build_all`编译目标，生成多个镜像
- 将编译生成的多个镜像复制到的output目录

在使用工具前需要
- 在例程中新增支持平台的配置文件
- 在例程中新增一个编译目标`build_all`用于全平台编译
- 在例程中使用`make eg_setup_ft2004`等命令快速生成例程的配置
- 将例程目录添加在`SUBDIRS`变量下

使用工具时
- 用`make build_all`编译所有例程
- 用`make boot_all`将编译的镜像移动到tftp目录下
- 使用`make flash monitor`加载镜像启动，完成测试


## 2. 如何使用工具

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

需要以下硬件
- FT2000/4或者D2000开发板

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

SDK的配置由各个测试例程完成，测试前需要完成以下工作
- 在例程测试基本功能通过后，为所有支持的平台准备一份配置文件，放置在指定位置
- 在例程makefile新增`build_all`编译目标，编译`build_all.mk`中的一个或多个目标
- 将例程的目录添加到 build_all_app 的 makefile 中
- 将测试中用到的脚本和命令备注在本文最后一章“目前支持的测试例程”中，方便后续测试
- 使用镜像完成集中测试工作

### 2.3 新增测试例程方法

#### 2.3.1 新增支持平台的配置文件

- 对于新增例程，需要添加例程支持平台的配置文件，给test_utility统一编译使用

- 以`baremetal/example/fi2c_slave`例程为例，支持的平台包括FT2000/4和D2000，因此需要新增以下四个配置文件，放置在例程的configs目录下，同时命名为，

```
ft2004_aarch32_eg_configs
ft2004_aarch64_eg_configs
d2000_aarch32_eg_configs
d2000_aarch64_eg_configs
```
>configs文件夹和配置文件名不能改

- 注意配置中的`CONFIG_TARGET_NAME`要按照 `例程文件名 + 平台 + baremetal + 执行模式`来命名，否则脚本无法识别
> 如`baremetal/example/fi2c_slave`例程， ft2000/4的aarch32镜像需要命名为 fi2c_slave_d2000_baremetal_a32

![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/163930_359dfe9d_8736513.png "屏幕截图.png")

#### 2.3.2 新增一个编译目标`build_all`用于全平台编译

- 在例程的makefile文件中，新增`build_all`目标，将`build_all.mk`中支持的平台加入
- 以`baremetal/example/fi2c_slave`例程为例，支持的平台包括FT2000/4和D2000，因此将以下四个编译目标

> 按照实际情况设置编译目标，如果平台不支持，不要添加

```
# 编译所有支持的平台
.PHONY: build_all
build_all:
	make build_ft2004_aarch32
	make build_ft2004_aarch64
	make build_d2000_aarch32
	make build_d2000_aarch64
```

#### 2.3.3 使用`make eg_setup_ft2004`等命令快速生成例程的配置

- 加载ft2004平台的默认配置
- 添加例程的特有配置
- 编译aarch32和aarch64镜像
- 如果编译成功，将config文件移动到./configs文件夹下备份

#### 2.3.4 在build_all_app中加入例程

- 在build_all_app的makefile中将例程的目录加入
- 如下图所示，加入`baremetal/example/fi2c_slave`的目录，用相对路径和绝对路径都可以

![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/164654_13c440c3_8736513.png "屏幕截图.png")

### 2.4 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />


#### 2.4.1 make build_all

清理掉全平台编译结果

- cd 到 `tools/build_all_app` 目录
```
make clean_all
```
![clean](./fig/clean.png)

编译所有例程的全平台镜像
```
make build_all
```
![build](./fig/build.png)

#### 2.4.2 make boot_all

- 编译过程中发生错误，编译会立即停止，方便排查问题，如下图所示

![error](./fig/error.png)

- 编译完成后，获得所有平台的镜像

![lself](./fig/lself.png)

#### 2.4.3 下载镜像完成测试

- 下载镜像到开发板，结合各例程的README开展测试
```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.5 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

## fi2c_slave

- ft2004
```
tftpboot 0x90100000 fi2c_eeprom_ft2004_aarch32.elf
tftpboot 0x90100000 fi2c_eeprom_ft2004_aarch64.elf
```

- d2000
```
tftpboot 0x90100000 fi2c_slave_d2000_baremetal_a32.elf
tftpboot 0x90100000 fi2c_slave_d2000_baremetal_a64.elf
```

## fi2c_eeprom

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fi2c_eeprom
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fi2c_eeprom
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fi2c_eeprom
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fi2c_eeprom
```

## fspim_nor_flash

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fspim_nor_flash
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fspim_nor_flash
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fspim_nor_flash
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fspim_nor_flash
```

## fgmac_link

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fgmac_link
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fgmac_link
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fgmac_link
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fgmac_link
```

## fgmac_lwip_echo

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fgmac_lwip_echo
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fgmac_lwip_echo
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fgmac_lwip_echo
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fgmac_lwip_echo
```

## fgmac_lwip_tftp

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fgmac_lwip_tftp
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fgmac_lwip_tftp
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fgmac_lwip_tftp
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fgmac_lwip_tftp
```

## cache_bench
- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_cache_bench
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_cache_bench
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_cache_bench
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_cache_bench
```

## coremark_bench
- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_coremark_bench
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_coremark_bench
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_coremark_bench
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_coremark_bench
```

## memperf_bench
- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_memperf_bench
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_memperf_bench
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_memperf_bench
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_memperf_bench
```

## fsdmmc_probe

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fsdmmc_probe
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fsdmmc_probe
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fsdmmc_probe
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fsdmmc_probe
```

## sdmmc_cmds

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_sdmmc_cmds
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_sdmmc_cmds
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_sdmmc_cmds
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_sdmmc_cmds
```

## sdmmc_fatfs

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_sdmmc_fatfs
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_sdmmc_fatfs
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_sdmmc_fatfs
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_sdmmc_fatfs
```

## memory_pool

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_memory_pool_test
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_memory_pool_test
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_memory_pool_test
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_memory_pool_test
```

## pcie

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fpcie_probe
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fpcie_probe
```

- d2000
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_fpcie_probe
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_fpcie_probe
```

## rtc

- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_rtc_tick
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_rtc_tick
```

- d2004
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_rtc_tick
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_rtc_tick
```

## pl011

```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fpl011_test
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fpl011_test
```

## wdt
- ft2004
```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_wdt_test
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_wdt_test
```

- d2004
```
make flash monitor USER_BOOT_IMAGE=d2000_aarch32_wdt_test
make flash monitor USER_BOOT_IMAGE=d2000_aarch64_wdt_test
```

## xhci

```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fxhci_host_pcie
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fxhci_host_pcie
```

## usbdisk

```
make flash monitor USER_BOOT_IMAGE=ft2004_aarch32_fusb_fatfs
make flash monitor USER_BOOT_IMAGE=ft2004_aarch64_fusb_fatfs
```

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />


