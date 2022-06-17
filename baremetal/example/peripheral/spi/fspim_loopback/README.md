
# SPI 环回测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程实现了 SPI 主设备控制器的两种环回测试
> 测试一. 利用 SPI 主设备控制器的测试模式，内部连接 Tx FIFO 和 Rx FIFO，实现环回测试

> 测试二. 利用 SPI 主设备控制器的正常模式，短接 SPI 的 MOSI 和 MSIO引脚，实现环回测试

- 第一种测试方式常用于开发板没有引出 SPI 接口的场景，可以快速简单验证 SPI 主控制器驱动的初始化和收发功能，在 FT2000/4 的 SPI0 和 SPI1 控制器完成测试
- 第二种测试方法使用与开发板引出 SPI 接口的场景，可以用于验证 SPI 驱动功能，观测 SPI 信号，在 FT2000/4 的 SPI0 控制器完成测试

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在 FT2000/4 上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

#### 2.1.1 硬件需求

- FT2000/4 开发板
- 杜邦线若干

![mosi_miso](./figs/mosi_miso.png)
> SI 是 SPI-DEBUG 接口第一排从左数第一个引脚

> SO 是 SPI-DEBUG 接口第二排从右数第二个引脚

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 选择 FT2000/4 32位或者64位平台
```
make load_ft2004_aarch32
make load_ft2004_aarch64
```

- 例程依赖下列配置
```
USE_LETTER_SHELL, 使能 Letter Shell 组件
USE_SPI USE_FSPIM, 使能 FSPIM 驱动组件 
USE_GPIO ENABLE_FGPIO, 使能 FGPIO 驱动组件
```

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

```
make load_ft2004_aarch32
make clean boot
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 以下是例程支持的所有命令

![spim_cmd](./figs/spim_cmd.png)

#### 2.4.1 完成测试一，测试模式的内部回环

- 按照测试一进行初始化spi
```
spim init 1
```

![spim_test1](./figs/spim_test1_init.png)

- 在轮询模式下，按字节传输，第一次传送默认的32个字节，第二次传输64个字节
```
spim loopback 0 
spim loopback 0 64
```
![spim_test1](./figs/spim_test1_poll_byte.png)

- 在轮询模式下，利用FIFO传输，第一次传送默认的32个字节，第二次传输64个字节
```
spim loopback 1 
spim loopback 1 64
```

![spim_test1](./figs/spim_test1_poll_fifo.png)

- 在中断模式下，利用FIFO传输，第一次传送默认的32个字节，第二次传输64个字节
```
spim loopback 2 
spim loopback 2 64
```

![spim_test1](./figs/spim_test1_intr_fifo.png)
![details](./figs/details.png)


- 完成去初始化
```
spim deinit
```

![spim_deinit](./figs/spim_deinit.png)

#### 2.4.2 初始化为测试二，短接 MOSI 和 MISO

- 用杜邦线短接 MOSI 和 MISO 引脚
- 按照测试二进行初始化spi
```
spim init 2
```

![spim_test2](./figs/spim_test2_init.png)

- 在轮询模式下，按字节传输，第一次传送默认的32个字节，第二次传输64个字节
```
spim loopback 0 
spim loopback 0 64
```
![spim_test2](./figs/spim_test1_poll_byte.png)

- 在轮询模式下，利用FIFO传输，第一次传送默认的32个字节，第二次传输64个字节
```
spim loopback 1 
spim loopback 1 64
```
![spim_test2](./figs/spim_test2_poll_fifo.png)


- 在中断模式下，利用FIFO传输，第一次传送默认的32个字节，第二次传输64个字节
```
spim loopback 2 
spim loopback 2 64
```
![spim_test2](./figs/spim_test2_intr_fifo.png)

- 完成去初始化
```
spim deinit
```

![spim_deinit](./figs/spim_deinit.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.17 首次合入


