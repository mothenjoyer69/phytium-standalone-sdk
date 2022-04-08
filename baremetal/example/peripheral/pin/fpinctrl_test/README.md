
# 芯片引脚控制测试 (FT2000/4、D2000)

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

芯片引脚控制 (IO Ctrl)用于引脚功能配置和引脚延迟配置，开发板上常存在某些 IO 之间存在共用同一物理引脚情况，即引脚复用。本测试通过完成芯片引脚功能和上下拉设置，测试FIOCTRL驱动

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在D2000平台测试通过，可以参考以下方法配置本例程所需要的硬件和软件环境
- D2000 开发板

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- SHELL组件, 依赖 USE_LETTER_SHELL

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 本例子已经提供好如下的编译指令：

- 1. make 将目录下的工程进行编译
- 2. make clean  将目录下的工程进行清理
- 3. make boot   将目录下的工程进行编译，并将生成的 elf 复制到目标地址
- 4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
- 5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
- 6. make menuconfig   配置目录下的参数变量

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 以下是实验涉及的所有命令

![cmd](./figs/cmd.png)


- 完成初始化

```
pinctrl init
```

![init](./figs/init.png)

- 打印所有支持设置的引脚

```
pinctrl ls
```

![ls](./figs/list.png)

- 设置1号引脚的复用功能为function 2
```
pinctrl get-func 1
pinctrl set-func 1 2
pinctrl get-func 1
```

![func](./figs/func.png)

- 设置2号引脚为上拉
```
pinctrl get-pull 2
pinctrl set-pull 2 2
pinctrl get-pull 2
```

![pull](./figs/pull.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.16 首次合入

