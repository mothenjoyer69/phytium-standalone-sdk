<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-01 18:12:33
 * @LastEditTime: 2021-07-01 19:40:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# Phytium-Standalone-SDK

## 介绍
本项目发布了Phytium系列CPU的BSP源码，Baremetal参考例程及其构建编译工具

## Ubuntu 20.04 x86_64环境下使用Standalone SDK

### 1. 配置SDK

#### 下载SDK源代码

- 通过Gitee拉取源代码
```
$ git clone https://gitee.com/zhugengyu/phytium-mangosteen-sdk.git ./ft_sdk
$ cd ./ft_sdk
```

#### 选择在线方式安装SDK

- 选择在线方式安装Standalone SDK在~/ft_sdk
```
$ ./export.sh -online

```
![download cc](https://images.gitee.com/uploads/images/2021/0701/190528_d93eb2f0_8736513.png "download cc.png")

#### 选择离线方式安装SDK

- 在ARM官网下载[AARCH32](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10-2020q4/gcc-arm-none-eabi-10-2020-q4-major-x86_64-linux.tar.bz)和[AARCH64](https://developer.arm.com/-/media/Files/downloads/gnu-a/10.2-2020.11/binrel/gcc-arm-10.2-2020.11-x86_64-aarch64-none-elf.tar.xz)编译器
- 将下载的编译器安装包放置在'~/ft_sdk/tools'路径下
- 安装SDK开发环境，没有打印错误信息表示安装成功
```
$ ./export.sh
Please type in 'source ./export.sh'
Phytium Embedded SDK Setup Done!!
Install AARCH32 Compiler at  /home/ubuntu/ft_sdk/tools/gcc-arm-none-eabi-10-2020-q4-major
Install AARCH64 Compiler at  /home/ubuntu/ft_sdk/tools/gcc-arm-10.2-2020.11-x86_64-aarch64-none-elf
SDK Path is set as /home/ubuntu/ft_sdk/standalone-sdk-master
```

- **通过离线/在线方式完成安装后，关闭当前窗口或者运行以下命令，立即生效SDK环境变量**
```
$ source ~/.profile
```

## 2. 快速使用例程

### 使用FT2000-4开发板，快速体验SDK
>ft_sdk/baremetal/example/aarch32/hello_world
- 编译FT2000-4例程hello_world

![compiling ft2004](https://images.gitee.com/uploads/images/2021/0701/192403_054be566_8736513.png "compiling ft2004.png")

- 通过TFTP服务器下载到开发板上

![load-bin](https://images.gitee.com/uploads/images/2021/0701/192709_af8b1f88_8736513.png "load-bin.PNG")

- 跳转启动例程

![boot os](https://images.gitee.com/uploads/images/2021/0701/192737_3bb24c8d_8736513.png "boot-os.PNG")

### 没有开发板，可以通过模拟器体验一下SDK
>ft_sdk/baremetal/example/aarch32/qemu_debug
- 编译例程qemu_debug
```
$ make
```

![make qemu example](https://images.gitee.com/uploads/images/2021/0701/191952_9eaf3c22_8736513.png "make qemu example.png")

- 运行例程qemu_debug
```
$ make run
```

![run qemu](https://images.gitee.com/uploads/images/2021/0701/192204_eb73c296_8736513.png "run qemu.png")


