# Hello World

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程作为入门例程，主要用来验证程序能够正常烧入开发板

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- FT2000/4或D2000或E2000系列开发板(E2000Q|E2000D|E2000S)

- 一台可以连接以太网口的主机

-  以太网线

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

```
make clean

make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
make load_ft2004_aarch64 将预设64bit ft2004 下的配置加载至工程中
make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
make load_e2000s_aarch32  将预设32bit e2000s 下的配置加载至工程中
make load_e2000s_aarch64  将预设64bit e2000s 下的配置加载至工程中

make menuconfig

make boot
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

![hello](./fig/hello.png)
## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />



