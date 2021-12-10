<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-08-27 10:37:27
 * @LastEditTime: 2021-10-19 14:10:07
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# Cunit

## 1. 例程介绍

> <font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

CUnit 是一个通过 C 语言编写的用于编写、管理和执行单元测试用例的C语言单元测试框架。它提供了一个简单的单元测试框架，并且为常用的数据类型提供了丰富的断言语句支持。
CUnit是平台无关的框架与各种用户接口的组合。核心框架为管理测试注册表，套件和测试用例提供了基本支持。用户接口便于与框架交互以运行测试和查看结果。

## 2. 如何使用例程

> <font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

在 Third-Party Configuration 中选择 Use Cunit、Use FATFS、Use Ymodem、Use Letter Shell
在 PC console config 中配置合适的串口和波特率，以适用于Ymodem的文件传输

### 2.1 硬件配置方法

> <font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些 IO 口相关等（建议附录开发板照片，展示哪些 IO 口被引出）</font><br />

- FT2000/4
- D2000

### 2.2 SDK 配置方法

> <font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 依赖本 SDK 提供的交叉编译链

- 使能以下配置

- CONFIG_USE_CUNIT, 使用 CUNIT 单元测试框架
- CONFIG_USE_FATFS, 使用 FATFS 文件系统模块
- CONFIG_USE_YMODEM, 使用 YMODEM 协议上传文件
- CONFIG_USE_LETTER_SHELL，选择串口shell测试

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make menuconfig   配置目录下的参数变量
    9. make build_all    编译目录下的项目工程
    10. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

> <font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- host 侧设置重启 host 侧 tftp 服务器

```
sudo service tftpd-hpa restart
```

- 选择目标平台
```
make load_ft2004_aarch32
```

- 选择例程需要的配置
```
make menuconfig
```

- 进行编译
```
make
```

- 将编译出的镜像放置到tftp目录下
```
make boot
```

- 开发板侧使用 bootelf 命令跳转

```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50
setenv gatewayip 192.168.4.1
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

> <font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

1. 查看cunit命令列表

    ![cu cmd](./fig/cu.png)

2. 初始化cunit, 添加测试例程, 生成XML测试报告文件

    ![cu add xml](./fig/cu_add_xml.png)

3. 查看生成的文件名称，使用ymodem协议上传文件到PC端

    ![cu ls ymodem](./fig/cu_ls_ymodem.png)

4. pc端使用ymodem接收工具，完成文件接收，例程中生成了flist.xml和fresult.xml两个测试报告文件

5. 使用IE浏览器打开的测试报告文件，注意：在查看结果之前，需要把CUnit-List.dtd, CUnit-List.xsl, CUnit-Run.dtd, CUnit-Run.xsl(见./xml_config文件夹)拷贝到xml目录下，然后用浏览器打开两个结果的xml文件就可以了。

    ![cu_ie_fresult](./fig/cu_ie_fresult.png)
    ![cu_ie_flist](./fig/cu_ie_flist.png)

## 3. 如何解决问题

> <font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

> <font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- v0.0.1，2021/12/06 首次合入
