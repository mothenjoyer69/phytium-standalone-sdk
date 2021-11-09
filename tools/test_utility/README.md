<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-28 15:23:35
 * @LastEditTime: 2021-11-09 10:02:29
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

>本文档用于说明版本发布前test_utility的使用，以及新增模块需要添加的test_utility支持
>按照文档的步骤可以保证
```
1. 所有例程在各支持平台和执行模式下编译通过
2. 例程中的功能可以进行集中测试
```

# 核心方法简述

## test_utility 会做下列工作
- test_utility 会扫描所有的例程，加载例程中各平台的默认配置
- test_utility 会编译例程中的`build_all`编译目标，生成多个镜像
- test_utility 会将编译生成的多个镜像复制到 test_utility 下的output目录

## 开发者需要做的工作

- 在例程测试基本功能通过后，为所有支持的平台准备一份配置文件，放置在指定位置
- 在例程makefile新增`build_all`编译目标，编译`build_all.mk`中的一个或多个目标
- 将例程的目录添加到 test_utility 的 makefile 中
- 将测试中用到的脚本和命令备注在本文最后一章“目前支持的测试例程”中，方便后续测试
- 使用镜像完成集中测试工作

# 新增例程

## 新增支持平台的配置文件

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

## 新增一个编译目标`build_all`用于全平台编译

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

## 使用`make eg_setup_ft2004`等命令快速生成例程的配置

- 加载ft2004平台的默认配置
- 添加例程的特有配置
- 编译aarch32和aarch64镜像
- 如果编译成功，将config文件移动到./configs文件夹下备份

## 在test_utiltiy中加入例程

- 在test_utiltiy的makefile中将例程的目录加入
- 如下图所示，加入`baremetal/example/fi2c_slave`的目录，用相对路径和绝对路径都可以

![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/164654_13c440c3_8736513.png "屏幕截图.png")

# 使用test_utility

## 清理掉全平台编译结果

- cd 到 `tools/test_utility` 目录
```
make clean_all
```
![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/165104_1c881912_8736513.png "屏幕截图.png")

## 编译所有例程的全平台镜像
```
make build_all
```
![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/165128_1ddcc60d_8736513.png "屏幕截图.png")

## 编译生成全平台镜像

- 编译完成后，获得所有平台的镜像，编译过程中发生错误，编译会立即停止，如下图所示

![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/170644_ea04db92_8736513.png "屏幕截图.png")

- 编译错误后立即停止，方便排查问题

![输入图片说明](https://images.gitee.com/uploads/images/2021/1028/170924_875f3fc8_8736513.png "屏幕截图.png")

## 下载镜像完成测试

- 下载镜像到开发板，结合各例程的README开展测试
```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

# 目前支持的测试例程

- 设置ip
```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
```

- 跳转启动
```
bootelf -p 0x90100000
```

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


# 生成例程的默认配置

```
make config_ft2004_aarch32
make setup
make -j && cp ./sdkconfig ./configs/ft2004_aarch32_eg_configs -f
```