# LIBMETAL 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

1. 基于 开源libmetal项目 

[libmetal](https://github.com/OpenAMP/libmetal)

2. 应用于本裸机sdk，多核共用内存的一种方式，了解更多可以参阅doc文档 

[libmetal_doc](../../../../../doc/reference/cpu/libmetal.md)

3. 提供无锁内存共享 、内存原子操作、ipi 内存共享 、ipi中断通信时间、共享内存操作时间、吞吐量等6个示例（具体操作流程可在例程代码顶部说明获得）（ipi_waking_up_demo仅仅作为主核唤醒从核同步使用）


## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />


### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

1. 准备一块ft2000/4 、d2000 或者 E2000开发板
2. 将串口连接好电脑，波特率设为 115200-8-1-N

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 本例子已经提供好具体的编译指令，以下进行介绍:
    1. make menuconfig_core0   配置./core0 目录下的配置变量
    2. make menuconfig_core1   配置./core1 目录下的配置变量
    3. make all                编译./core0 ./core1 下的项目工程
    4. make clean              清理./core0 ./core1 下的编译结果
    5. make boot               将 ./core0 ./core1 下的目标elf 复制到目标路径下
    6. make core0 将./core0 目录下的工程进行编译
    7. make core1 将./core1 目录下的工程进行编译
    8. make clean_core0  将./core0 目录下的工程进行清理
    9. make clean_core1  将./core1 目录下的工程进行清理
    10. make boot_core0   将./core0 目录下的编译后的elf 复制到目标地址
    11. make boot_core1   将./core1 目录下的编译后的elf 复制到目标地址

- (以下加载预设默认配置后，执行 ` make clean boot ` 即可编译复制elf到目标路径下)

    12. make config_libmetal_d2000_aarch64 将预设64bit d2000 下的配置分别加载至 ./core0 ./core1
    13. make config_libmetal_d2000_aarch32 将预设32bit d2000 下的配置分别加载至 ./core0 ./core1
    14. make config_libmetal_ft2004_aarch64 将预设64bit ft2004 下的配置分别加载至 ./core0 ./core1
    15. make config_libmetal_ft2004_aarch32 将预设32bit ft2004 下的配置分别加载至 ./core0 ./core1
    16. make config_libmetal_ft2004_aarch64_core0  将预设64bit ft2004 下的配置加载至./core0工程中
    17. make config_libmetal_ft2004_aarch64_core1  将预设64bit ft2004 下的配置加载至./core1工程中
    18. make config_libmetal_ft2004_aarch32_core0  将预设32bit ft2004 下的配置加载至./core0工程中
    19. make config_libmetal_ft2004_aarch32_core1  将预设32bit ft2004 下的配置加载至./core1工程中
    20. make config_libmetal_e2000d_aarch64_core0  将预设64bit e2000d 下的配置加载至./core0工程中
    21. make config_libmetal_e2000d_aarch64_core1  将预设64bit e2000d 下的配置加载至./core1工程中
    22. make config_libmetal_e2000d_aarch32_core0  将预设32bit e2000d 下的配置加载至./core0工程中
    23. make config_libmetal_e2000d_aarch32_core1  将预设32bit e2000d 下的配置加载至./core1工程中
    24. make config_libmetal_e2000q_aarch64_core0  将预设64bit e2000q 下的配置加载至./core0工程中
    25. make config_libmetal_e2000q_aarch64_core1  将预设64bit e2000q 下的配置加载至./core1工程中
    26. make config_libmetal_e2000q_aarch32_core0  将预设32bit e2000q 下的配置加载至./core0工程中
    27. make config_libmetal_e2000q_aarch32_core1  将预设32bit e2000q 下的配置加载至./core1工程中
    
- 具体使用方法为：
    - 在baremetal/example/libmetal_test/ 下
    - make + 以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />
#### core0 构建配置

![core0配置](./fig/core0配置.png)
![core0配置2](./fig/core0配置2.png)



#### core1 构建配置
![core1配置](./fig/core1配置.png)
![core1配置2](./fig/core1配置2.png)



- Share memory address set : 用于项目中共享内存
- Communication interruption number between multiple cores : 主核与从核使用的ipi中断号
- Priority of internuclear commucation interruption : ipi中断优先级
- Destination CPU communication mask : ipi 通信 目标掩码
- Wake up the function address from the core : 主核唤醒从核地址


### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输入，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 操作步骤
1. 在Ubuntu环境下搭建好tftp 环境
2. 分别在./core0 ./core1 目录下修改好需要放置的路径 
3. 在./ 目录下 执行make clean
4. 根据需要编译的cpu 位数 执行 make config_libmetal_d2000_aarcxx
5. 执行make all 对所有工程进行编译
6. 执行make boot 将目标elf 放置到设置路径下
7. 以下是调试命令窗口中载入代码的命令
```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 libmetal_core0.elf  /* 通过tftp通信,将例程中core0 elf 拷贝至内存中 */
    tftpboot f1000000 libmetal_core1.elf  /* 通过tftp通信,将例程中core1 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载core0 代码 */
```

```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50
setenv gatewayip 192.168.4.1  
tftpboot f0000000 libmetal_core0.elf
tftpboot f1000000 libmetal_core1.elf
bootelf -p f0000000
```

![](./fig/代码载入.png)

8. 程序内交互命令：

```
    loadelf -p f1000000                   /* 加载core1代码 */

    libmetalapu                           /* 执行例子  */
```

![](./fig/运行图.png)

9. 运行结果如下：

- shmem_demod() running

![](./fig/结果图.png)

- atomic_shmem_demod() running

![](./fig/结果图1.png)

- ipi_shmem_demod() running

![](./fig/结果图2.png)

- ipi_latency_demod() running

![](./fig/结果图3.png)

- shmem_latency_demod() running

![](./fig/结果图4.png)

- shmem_throughput_demod() running （APU 端）

![](./fig/结果图5.png)

- shmem_throughput_demod() running （RPU 端）

![](./fig/结果图6.png)


## 3. 如何解决问题 (Q&A)

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-09-06 ：v0.1.0 初始化项目
- 2021-10-13 : v0.1.1 增加config 配置中heap 大小
- 2021-11-26 : 修改预加载方式
- 2023-03-22 ：新增E2000支持，修改部分bug，新增例程测试
