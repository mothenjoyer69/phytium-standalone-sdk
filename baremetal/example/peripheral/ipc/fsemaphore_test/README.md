# 硬件信号量(Semaphore)加锁解锁测试

## 1. 例程介绍

>介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

硬件信号量（Semaphore）是E2000提供的一个二值信号量模块，支持 32 个硬件信号量。每个信号量包括 UNLOCK 和 LOCKED 两个状态

本例程演示了硬件信号量的加解锁测试，由两个角色参与，竞争获取两把锁

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- E2000 Q Demo 开发板

![](./figs/board.jpg)

选择E2000(32位/64位)，设置默认配置

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000q_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000q_aarch32  将预设32bit e2000d 下的配置加载至工程中
    8. make menuconfig   配置目录下的参数变量
    9. make build_all    编译目录下的项目工程

- 其它平台(E2000D/E2000S)也可以加载 D/S 的配置
    make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    make load_e2000s_aarch64  将预设64bit e2000s 下的配置加载至工程中
    make load_e2000s_aarch32  将预设32bit e2000s 下的配置加载至工程中

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

- 测试硬件信号量不需要连接引脚

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程支持的硬件平台包括

- E2000

对应的配置项是，

- CONFIG_TARGET_E2000Q


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 选择目标平台和例程需要的配置
```
make load_e2000q_aarch64
```

- 进行编译
```
make
```

- 将编译出的镜像放置到tftp目录下
```
make boot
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

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 输入下列命令，开始硬件信号量的自动测试

```
sema run
```

- 测试开始，创建了两把锁，一把叫apple，另一把叫pine，首先一个id位1234的角色获取了锁apple，一个id为abcd的角色获取了锁pine，当角色abcd试图获取锁apple时，会失败，接着角色1234释放锁apple，角色abcd再次试图获取锁成功

![](./figs/run.png)


- 输入下列命令，自定义硬件信号量的测试

```
sema init 0
sema create-locker apple
sema create-locker pine
sema take-locker apple 0x1234
sema take-locker pine 0xabcd
sema dump
sema take-locker pine 0x1234
sema give-locker pine 0xabcd
sema take-locker pine 0x1234
sema reset
sema deinit
```

![](./figs/step.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2022-5-30: v0.1.18 首次合入
- 2022-11-2: v0.4.0  支持 E2000 Q Demo板

