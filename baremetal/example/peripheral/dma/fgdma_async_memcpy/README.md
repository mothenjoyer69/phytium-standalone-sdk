# GDMA Async Memcpy测试

## 1. 例程介绍

>介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作

- 本例程利用 GDMA 实现内存到内存的异步拷贝

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

- 本例程在E2000Q Demo 板测试通过，不需要进行额外连线

![E2000Q_DEMO board](./figs/board.jpg)



### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

选择E2000(32位/64位)，设置默认配置

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- FGDMA 驱动，依赖 CONFIG_USE_DMA 和 CONFIG_ENABLE_FGDMA

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make build_all    编译目录下的项目工程

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

#### 2.3.1 构建过程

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

- 初始化 GDMA 控制器

```
gdma init
```

- 利用单通道（channel-0），单缓冲区拷贝 64 字节数据

```
gdma memcpy 0 64 'gdma-do-memcpy-in-chan-0-64-bytes'
```

![](./figs/memcpy.png)

- 利用单通道（channel-0），多缓冲区拷贝 128 字节数据，每一个缓冲区传输 32 字节数据

```
gdma 2dmemcpy 0 128 'gdma-do-memcpy-in-chan-0-128-bytes' 32
```

![](./figs/memcpy_2d.png)


- 利用多通道（channel-0 和 channel-1），多缓冲区拷贝 256 字节数据，每个通道传输 128 字节，每个缓冲区传输 32 字节

```
gdma 4dmemcpy 0 2 256 'gdma-do-memcpy-in-chan-[0:1]-256-bytes' 32
```


- 自动完成测试，拷贝 1M 字节

```
gdma auto
```

![](./figs/auto.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.2.0 首次合入
v0.3.1 支持 E2000 Q Demo 板


