# 基于TLFS的内存池测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

内存池 (Memory Pool)是一种内存分配方式，是为了减少频繁使用 malloc/free new/delete 等系统调用而造成的性能损耗而设计的，具有效率高、内存碎片少和防止内存泄漏等特性。内存池根据实际需要，在初始状态获取一大块内存（堆区或者静态内存），然后划分成若干内存页，进行管理，将内存页中的块传递给申请者使用。

本例程中使用用TLSF内存分配器管理，测试基于内存池的内存管理操作，支持的操作包括分配一段内存，分配一段数组内存清零，分配一段指定对齐方式的内存，内存释放，以及观察内存池当前的使用情况等。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000/4和D2000/E2000Q/D平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000/4或D2000/E2000Q/D开发板

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    9. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    10. make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
    11. make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
    12. make menuconfig   配置目录下的参数变量
    13. make build_all    编译目录下的项目工程
    14. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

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

- 烧录镜像并进入开发板shell界面
- 
```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载代码 */
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 输入以下命令，模拟各种典型的内存分配和释放操作，进行内存分配测试，观察
```
$  memorypool test
```

![test](./fig/test.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.4 首次合入
v0.1.6 增加memory tag trace支持

